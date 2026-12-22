#include "EcowittIoTModule.h"
#include "EcowittBridgeModule.h"
#include "EcowittKnxQueue.h"
#include <string.h>
#include <stdio.h>

EcowittIoTModule openknxEcowittIoTModule;

const std::string EcowittIoTModule::name()
{
    return "EcowittIoT";
}

const std::string EcowittIoTModule::version()
{
    return "1.0.0";
}

// --- ETS-Speicherzugriffe (ECO85) ---
uint32_t EcowittIoTModule::getGlobalBaseOffset() const
{
    return ECO85_ParamBlockOffset;
}

uint32_t EcowittIoTModule::getGwBaseOffset(uint8_t gwIdx) const
{
    // 8 globale Bytes + gwIdx * 839 Bytes (39 Header + 16 * 50 Devices)
    return ECO85_ParamBlockOffset + 8 + (static_cast<uint32_t>(gwIdx) * ECOIOT_BYTES_PER_GW);
}

uint8_t EcowittIoTModule::getConfiguredNumGateways() const
{
    uint8_t n = knx.paramByte(getGlobalBaseOffset() + 0);
    return (n > ECOIOT_MAX_GATEWAYS) ? ECOIOT_MAX_GATEWAYS : n;
}

uint16_t EcowittIoTModule::getPollIntervalSec() const
{
    uint16_t v = knx.paramWord(getGlobalBaseOffset() + 1);
    return (v < 5) ? 30 : v;
}

uint16_t EcowittIoTModule::getFastPollIntervalSec() const
{
    uint16_t v = knx.paramWord(getGlobalBaseOffset() + 3);
    return (v < 2) ? 5 : v;
}

uint16_t EcowittIoTModule::getHttpTimeoutMs() const
{
    uint16_t v = knx.paramWord(getGlobalBaseOffset() + 5);
    return (v < 500) ? 2500 : v;
}

uint8_t EcowittIoTModule::getBattThreshold() const
{
    uint8_t v = knx.paramByte(getGlobalBaseOffset() + 7);
    return (v < 1 || v > 5) ? 1 : v;
}

const EcoIotGwConfig* EcowittIoTModule::getGwConfig(uint8_t gwIdx) const
{
    return reinterpret_cast<const EcoIotGwConfig*>(knx.paramData(getGwBaseOffset(gwIdx)));
}

const EcoIotDeviceConfig* EcowittIoTModule::getDevConfig(uint8_t gwIdx, uint8_t devIdx) const
{
    uint32_t off = getGwBaseOffset(gwIdx) + ECOIOT_GW_HEADER_BYTES + (static_cast<uint32_t>(devIdx) * ECOIOT_DEV_STRIDE_BYTES);
    return reinterpret_cast<const EcoIotDeviceConfig*>(knx.paramData(off));
}

uint16_t EcowittIoTModule::getGwKoNum(uint8_t gwIdx, uint8_t relKo) const
{
    return ECO85_KoOffset + (static_cast<uint16_t>(gwIdx) * ECOIOT_KO_SINGLE_OFFSET) + relKo;
}

uint16_t EcowittIoTModule::getDevKoNum(uint8_t gwIdx, uint8_t devIdx, uint8_t subKo) const
{
    uint16_t rel = ECOIOT_BASE_KOS_PER_GW + (static_cast<uint16_t>(devIdx) * ECOIOT_KOS_PER_DEV) + subKo;
    return getGwKoNum(gwIdx, rel);
}

IPAddress EcowittIoTModule::resolveGatewayIp(uint8_t gwIdx) const
{
    if (!_configured || gwIdx >= _activeGateways)
        return IPAddress(0, 0, 0, 0);

    const EcoIotGwConfig* cfg = getGwConfig(gwIdx);
    if (cfg->ipSource == ECO_IOT_GW_BRIDGE && gwIdx < 4)
    {
        return openknxEcowittBridgeModule.getGatewayIp(gwIdx);
    }
    if (cfg->ipSource == ECO_IOT_GW_STATIC)
    {
        IPAddress ip;
        if (cfg->staticIp[0] != '\0' && ip.fromString(cfg->staticIp))
            return ip;
        return IPAddress(0, 0, 0, 0);
    }
    return IPAddress(0, 0, 0, 0);
}

void EcowittIoTModule::updateGwIpKo(uint8_t gwIdx)
{
    IPAddress ip = resolveGatewayIp(gwIdx);
    char ipBuf[16] = {0};
    if (ip[0] != 0)
        snprintf(ipBuf, sizeof(ipBuf), "%u.%u.%u.%u", ip[0], ip[1], ip[2], ip[3]);
    else
        strncpy(ipBuf, "0.0.0.0", sizeof(ipBuf) - 1);

    // Nur KO-Speicher aktualisieren (TransmitFlag=Disabled -> kein Bus-Spam, nur auf ETS-Leseanfrage)
    GroupObject& ko = knx.getGroupObject(getGwKoNum(gwIdx, 4));
    ko.valueNoSend(ipBuf, DPT_String_8859_1);
}

void EcowittIoTModule::setup(bool configured)
{
    _configured = configured;
    if (!configured)
        return;

    _activeGateways = getConfiguredNumGateways();
    if (_activeGateways == 0)
        return;

    _gateways = new EcoIotGwRuntime[_activeGateways]();
    for (uint8_t gw = 0; gw < _activeGateways; gw++)
    {
        updateGwIpKo(gw);
        for (uint8_t d = 0; d < ECOIOT_DEVS_PER_GW; d++)
        {
            initDeviceParamKos(gw, d);
        }

    }
    startWorker();
}

bool EcowittIoTModule::anyTimerActive() const
{
    if (!_gateways)
        return false;
    for (uint8_t gw = 0; gw < _activeGateways; gw++)
    {
        for (uint8_t d = 0; d < ECOIOT_DEVS_PER_GW; d++)
        {
            if (_gateways[gw].devices[d].timerActive)
                return true;
        }
    }
    return false;
}

void EcowittIoTModule::loop(bool configured)
{
    if (!configured || !_gateways || _activeGateways == 0)
        return;

    uint32_t nowMs = millis();
    uint32_t normalIntMs = static_cast<uint32_t>(getPollIntervalSec()) * 1000UL;
    uint32_t fastIntMs   = static_cast<uint32_t>(getFastPollIntervalSec()) * 1000UL;

    for (uint8_t gw = 0; gw < _activeGateways; gw++)
    {
        const EcoIotGwConfig* gCfg = getGwConfig(gw);
        if (gCfg->ipSource == ECO_IOT_GW_DISABLED)
            continue;

        updateGwIpKo(gw);
        IPAddress ip = resolveGatewayIp(gw);
        if (ip[0] == 0)
            continue;

        // Prüfen, ob an diesem Gateway ein Timer aktiv ist
        bool gwHasTimer = false;
        bool gwHasAnyDev = false;
        for (uint8_t d = 0; d < ECOIOT_DEVS_PER_GW; d++)
        {
            const EcoIotDeviceConfig* dCfg = getDevConfig(gw, d);
            if (dCfg->model != ECO_IOT_NONE && dCfg->deviceId != 0)
            {
                gwHasAnyDev = true;
                if (_gateways[gw].devices[d].timerActive)
                    gwHasTimer = true;
            }
        }
        if (!gwHasAnyDev)
            continue;

        // Adaptives Backoff bei Offline-Gateways (max. 60 s statt Dauer-Timeout)
        uint32_t intervalMs = gwHasTimer ? fastIntMs : normalIntMs;
        if (_gateways[gw].failCount >= 3 && intervalMs < 60000UL)
            intervalMs = 60000UL;

        if (_gateways[gw].lastPollMs == 0 || (nowMs - _gateways[gw].lastPollMs) >= intervalMs)
        {
            _gateways[gw].lastPollMs = nowMs;
            enqueueGatewayPoll(gw, false);
        }
    }
}

void EcowittIoTModule::processInputKo(GroupObject& ko)
{
    if (!_configured || !_gateways || _activeGateways == 0)
        return;

    uint16_t asap = ko.asap();
    uint16_t endKo = ECOIOT_KO_SINGLE_OFFSET + (static_cast<uint16_t>(_activeGateways) * ECOIOT_KO_SINGLE_OFFSET);
    if (asap < ECOIOT_KO_SINGLE_OFFSET || asap >= endKo)
        return;

    uint16_t relToModule = asap - ECO85_KoOffset;
    uint8_t gwIdx = relToModule / ECOIOT_KO_SINGLE_OFFSET;
    uint16_t relGwKo = relToModule % ECOIOT_KO_SINGLE_OFFSET;

    if (gwIdx >= _activeGateways)
        return;

    // Gateway-Basis-KOs (2 = Alle Ventile Not-Aus, 3 = Sofort-Abfrage)
    if (relGwKo == 2)
    {
        if ((bool)ko.value(DPT_Switch))
            enqueueGatewayStopAll(gwIdx);
        return;
    }
    if (relGwKo == 3)
    {
        if ((bool)ko.value(DPT_Trigger))
            enqueueGatewayPoll(gwIdx, false);
        return;
    }

    if (relGwKo < ECOIOT_BASE_KOS_PER_GW)
        return;

    uint16_t devRel = relGwKo - ECOIOT_BASE_KOS_PER_GW;
    uint8_t devIdx = devRel / ECOIOT_KOS_PER_DEV;
    uint8_t subKo  = devRel % ECOIOT_KOS_PER_DEV;

    if (devIdx >= ECOIOT_DEVS_PER_GW)
        return;

    const EcoIotDeviceConfig* dCfg = getDevConfig(gwIdx, devIdx);
    if (dCfg->model == ECO_IOT_NONE || dCfg->deviceId == 0)
        return;

    EcoIotDeviceState& dSt = _gateways[gwIdx].devices[devIdx];

    switch (subKo)
    {
        case 0: // Schalten Ein/Aus (DPST-1-1)
        {
            bool turnOn = (bool)ko.value(DPT_Switch);
            if (turnOn)
                enqueueDeviceStart(gwIdx, devIdx);
            else
                enqueueDeviceStop(gwIdx, devIdx);
            break;
        }
        case 2: // Öffnungsgrad Soll 0..100% (DPST-5-1, WFC02)
        {
            if (dCfg->model == ECO_IOT_WFC02)
            {
                uint8_t pct = (uint8_t)ko.value(DPT_Scaling);
                if (pct > 100) pct = 100;
                dSt.targetPct = pct;
                if (pct == 0)
                    enqueueDeviceStop(gwIdx, devIdx);
                else
                    enqueueDeviceStart(gwIdx, devIdx);
            }
            break;
        }
        case 4: // Vorgabe Laufzeit in Sekunden (DPST-7-5)
        {
            uint16_t sec = (uint16_t)ko.value(DPT_TimePeriodSec);
            dSt.busTimeSec = sec;
            if (sec > 0)
                dSt.busLit = 0; // Zeitvorgabe hat Vorrang vor älterer Mengenvorgabe
            if (dCfg->busActMode == 2 && sec > 0)
                enqueueDeviceStart(gwIdx, devIdx);
            break;
        }
        case 5: // Vorgabe Wassermenge in Litern (DPST-7-1, WFC01/WFC02)
        {
            if (dCfg->model == ECO_IOT_WFC01 || dCfg->model == ECO_IOT_WFC02)
            {
                uint16_t lit = (uint16_t)ko.value(DPT_Value_2_Ucount);
                dSt.busLit = lit;
                if (lit > 0)
                    dSt.busTimeSec = 0;
                if (dCfg->busActMode == 2 && lit > 0)
                    enqueueDeviceStart(gwIdx, devIdx);
            }
            break;
        }
        case 14: // Min-Grenzwert Vorgabe (+14)
            dSt.ovrMinVal = (dCfg->model == ECO_IOT_AC1100) ? (float)ko.value(DPT_Value_Power) : (float)ko.value(DPT_Value_Volume_Flow);
            dSt.hasMinOvr = true;
            break;
        case 15: // Max-Grenzwert Vorgabe (+15)
            dSt.ovrMaxVal = (dCfg->model == ECO_IOT_AC1100) ? (float)ko.value(DPT_Value_Power) : (float)ko.value(DPT_Value_Volume_Flow);
            dSt.hasMaxOvr = true;
            break;
        case 16: // Gradienten-Schwelle Vorgabe (+16)
            dSt.ovrRateVal = (dCfg->model == ECO_IOT_AC1100) ? (float)ko.value(DPT_Value_Power) : (float)ko.value(DPT_Value_Volume_Flow);
            dSt.hasRateOvr = true;
            break;
        case 17: // Gradienten-Zeitfenster Vorgabe (+17, DPST-7-1)
            dSt.ovrRWinMin = (uint16_t)ko.value(DPT_Value_2_Ucount);
            dSt.hasRWinOvr = true;
            break;
        default:
            break;
    }
}

// ==============================================================================
// EcowittIoTModule.cpp - Teil 2a: Command-Builder, Core-0-Worker & HTTP-Calls
// ==============================================================================

void EcowittIoTModule::enqueueDeviceStart(uint8_t gwIdx, uint8_t devIdx)
{
    if (!_cmdQueue)
        return;

    const EcoIotDeviceConfig* dCfg = getDevConfig(gwIdx, devIdx);
    const EcoIotDeviceState&  dSt  = _gateways[gwIdx].devices[devIdx];

    IotCommandJob job{};
    job.type     = IOT_CMD_QUICK_RUN;
    job.gwIdx    = gwIdx;
    job.devIdx   = devIdx;
    job.deviceId = dCfg->deviceId;
    job.model    = dCfg->model;
    job.valPer   = (dCfg->model == ECO_IOT_WFC02) ? dSt.targetPct : 100;

    // 1. Bus-Vorgaben haben Vorrang vor ETS-Standard-Begrenzung
    if (dSt.busTimeSec > 0)
    {
        job.alwaysOn = 0;
        job.valType  = 1;
        job.val      = dSt.busTimeSec;
    }
    else if (dSt.busLit > 0 && (dCfg->model == ECO_IOT_WFC01 || dCfg->model == ECO_IOT_WFC02))
    {
        job.alwaysOn = 0;
        job.valType  = 2;
        job.val      = dSt.busLit;
    }
    // 2. ETS-Standard-Begrenzung anwenden
    else if (dCfg->limitMode == ECO_IOT_LIM_TIME && dCfg->limitSec > 0)
    {
        job.alwaysOn = 0;
        job.valType  = 1;
        job.val      = dCfg->limitSec;
    }
    else if (dCfg->limitMode == ECO_IOT_LIM_VOLUME && dCfg->limitLit > 0 &&
             (dCfg->model == ECO_IOT_WFC01 || dCfg->model == ECO_IOT_WFC02))
    {
        job.alwaysOn = 0;
        job.valType  = 2;
        job.val      = dCfg->limitLit;
    }
    // 3. Dauerhaft Ein
    else
    {
        job.alwaysOn = 1;
        job.valType  = 0;
        job.val      = 0;
    }

    xQueueSend(_cmdQueue, &job, 0);
}

void EcowittIoTModule::enqueueDeviceStop(uint8_t gwIdx, uint8_t devIdx)
{
    if (!_cmdQueue)
        return;

    const EcoIotDeviceConfig* dCfg = getDevConfig(gwIdx, devIdx);
    IotCommandJob job{};
    job.type     = IOT_CMD_QUICK_STOP;
    job.gwIdx    = gwIdx;
    job.devIdx   = devIdx;
    job.deviceId = dCfg->deviceId;
    job.model    = dCfg->model;

    xQueueSend(_cmdQueue, &job, 0);
}

void EcowittIoTModule::enqueueGatewayStopAll(uint8_t gwIdx)
{
    for (uint8_t d = 0; d < ECOIOT_DEVS_PER_GW; d++)
    {
        const EcoIotDeviceConfig* dCfg = getDevConfig(gwIdx, d);
        if ((dCfg->model == ECO_IOT_WFC01 || dCfg->model == ECO_IOT_WFC02) && dCfg->deviceId != 0)
        {
            enqueueDeviceStop(gwIdx, d);
        }
    }
}

void EcowittIoTModule::enqueueGatewayPoll(uint8_t gwIdx, bool isScan)
{
    if (!_cmdQueue)
        return;

    IotCommandJob job{};
    job.type  = isScan ? IOT_CMD_SCAN_GW : IOT_CMD_POLL_GW;
    job.gwIdx = gwIdx;
    xQueueSend(_cmdQueue, &job, 0);
}

void EcowittIoTModule::startWorker()
{
    if (_workerTask)
        return;

    _cmdQueue = xQueueCreate(48, sizeof(IotCommandJob));
    xTaskCreatePinnedToCore(
        workerTask,
        "EcoIotWorker",
        6144,
        this,
        1,
        &_workerTask,
        0); // Core 0: entkoppelt von KNX TP-UART & Main-Loop auf Core 1
}

void EcowittIoTModule::workerTask(void* param)
{
    auto* self = static_cast<EcowittIoTModule*>(param);
    constexpr size_t IO_BUF_SIZE = 4096;
    char* ioBuf = new char[IO_BUF_SIZE];
    IotCommandJob job{};

    for (;;)
    {
        if (xQueueReceive(self->_cmdQueue, &job, pdMS_TO_TICKS(100)) == pdTRUE)
        {
            self->executeCommandJob(job, ioBuf, IO_BUF_SIZE);
        }
    }
}

void EcowittIoTModule::executeCommandJob(const IotCommandJob& job, char* buf, size_t bufSize)
{
    IPAddress ip = resolveGatewayIp(job.gwIdx);
    if (ip[0] == 0)
        return;

    if (job.type == IOT_CMD_SCAN_GW)
    {
        scanGatewayDevices(job.gwIdx, buf, bufSize);
        return;
    }
    if (job.type == IOT_CMD_POLL_GW)
    {
        pollGatewayDevices(job.gwIdx, buf, bufSize);
        return;
    }

    // quick_run oder quick_stop per POST /parse_quick_cmd_iot
    char url[64];
    snprintf(url, sizeof(url), "http://%u.%u.%u.%u/parse_quick_cmd_iot", ip[0], ip[1], ip[2], ip[3]);

    if (job.type == IOT_CMD_QUICK_RUN)
    {
        if (job.model == ECO_IOT_WFC02)
        {
            snprintf(buf, bufSize,
                     "{\"command\":[{\"cmd\":\"quick_run\",\"id\":%lu,\"model\":%u,\"always_on\":%u,\"val_type\":%u,\"val\":%lu,\"val_per\":%u}]}",
                     (unsigned long)job.deviceId, job.model, job.alwaysOn, job.valType, (unsigned long)job.val, job.valPer);
        }
        else
        {
            snprintf(buf, bufSize,
                     "{\"command\":[{\"cmd\":\"quick_run\",\"id\":%lu,\"model\":%u,\"always_on\":%u,\"val_type\":%u,\"val\":%lu}]}",
                     (unsigned long)job.deviceId, job.model, job.alwaysOn, job.valType, (unsigned long)job.val);
        }
    }
    else
    {
        snprintf(buf, bufSize,
                 "{\"command\":[{\"cmd\":\"quick_stop\",\"id\":%lu,\"model\":%u}]}",
                 (unsigned long)job.deviceId, job.model);
    }

    WiFiClient client;
    HTTPClient http;
    http.setConnectTimeout(getHttpTimeoutMs());
    http.setTimeout(getHttpTimeoutMs());

    if (http.begin(client, url))
    {
        http.addHeader("Content-Type", "application/json");
        int code = http.POST(reinterpret_cast<uint8_t*>(buf), strlen(buf));
        http.end();

        if (code == 200)
        {
            _gateways[job.gwIdx].online = true;
            _gateways[job.gwIdx].failCount = 0;

            // Optimistische Status-Rückmeldung + Timer-Flag sofort setzen
            EcoIotDeviceState& dSt = _gateways[job.gwIdx].devices[job.devIdx];
            dSt.isOn = (job.type == IOT_CMD_QUICK_RUN);
            dSt.timerActive = (job.type == IOT_CMD_QUICK_RUN && job.alwaysOn == 0);
            if (job.model == ECO_IOT_WFC02)
                dSt.valvePct = dSt.isOn ? job.valPer : 0;

            syncDeviceKnx(job.gwIdx, job.devIdx, millis(), false);

            // Nach 1.2s Verifikations-Poll planen, um echte Restzeit/Durchfluss vom Gerät zu holen
            vTaskDelay(pdMS_TO_TICKS(1200));
            pollGatewayDevices(job.gwIdx, buf, bufSize);
        }
        else
        {
            if (_gateways[job.gwIdx].failCount < 255)
                _gateways[job.gwIdx].failCount++;
            if (_gateways[job.gwIdx].failCount >= 3)
                _gateways[job.gwIdx].online = false;
            syncGatewayAlarmKnx(job.gwIdx);
        }
    }
}

// ==============================================================================
// EcowittIoTModule.cpp - Teil 2b: Batch-Polling, JSON-Parser, KNX-Sync & Konsole
// ==============================================================================

static bool jsonExtractNumber(const char* start, const char* end, const char* key, double& outVal)
{
    char pattern[40];
    snprintf(pattern, sizeof(pattern), "\"%s\":", key);
    size_t patLen = strlen(pattern);

    const char* p = start;
    while (p + patLen < end)
    {
        if (memcmp(p, pattern, patLen) == 0)
        {
            p += patLen;
            while (p < end && (*p == ' ' || *p == '"')) p++;
            char* endPtr = nullptr;
            double v = strtod(p, &endPtr);
            if (endPtr > p)
            {
                outVal = v;
                return true;
            }
            return false;
        }
        p++;
    }
    return false;
}

static bool jsonExtractString(const char* start, const char* end, const char* key, char* outStr, size_t maxLen)
{
    char pattern[40];
    snprintf(pattern, sizeof(pattern), "\"%s\":", key);
    size_t patLen = strlen(pattern);

    const char* p = start;
    while (p + patLen < end)
    {
        if (memcmp(p, pattern, patLen) == 0)
        {
            p += patLen;
            while (p < end && *p == ' ') p++;
            if (p < end && *p == '"')
            {
                p++;
                size_t i = 0;
                while (p < end && *p != '"' && i + 1 < maxLen)
                {
                    outStr[i++] = *p++;
                }
                outStr[i] = '\0';
                return true;
            }
            return false;
        }
        p++;
    }
    return false;
}

void EcowittIoTModule::pollGatewayDevices(uint8_t gwIdx, char* buf, size_t bufSize)
{
    IPAddress ip = resolveGatewayIp(gwIdx);
    if (ip[0] == 0)
        return;

    // Aktive Geräte dieses Gateways sammeln und in 4er-Batches abfragen
    uint8_t activeList[ECOIOT_DEVS_PER_GW];
    uint8_t activeCount = 0;
    for (uint8_t d = 0; d < ECOIOT_DEVS_PER_GW; d++)
    {
        const EcoIotDeviceConfig* dCfg = getDevConfig(gwIdx, d);
        if (dCfg->model != ECO_IOT_NONE && dCfg->deviceId != 0)
            activeList[activeCount++] = d;
    }
    if (activeCount == 0)
        return;

    char url[64];
    snprintf(url, sizeof(url), "http://%u.%u.%u.%u/parse_quick_cmd_iot", ip[0], ip[1], ip[2], ip[3]);

    bool anyHttpSuccess = false;
    uint32_t nowMs = millis();

    for (uint8_t base = 0; base < activeCount; base += 4)
    {
        size_t pos = snprintf(buf, bufSize, "{\"command\":[");
        uint8_t end = (base + 4 < activeCount) ? (base + 4) : activeCount;
        for (uint8_t i = base; i < end; i++)
        {
            const EcoIotDeviceConfig* dCfg = getDevConfig(gwIdx, activeList[i]);
            pos += snprintf(buf + pos, bufSize - pos, "%s{\"cmd\":\"read_device\",\"id\":%lu,\"model\":%u}",
                            (i > base) ? "," : "", (unsigned long)dCfg->deviceId, dCfg->model);
        }
        snprintf(buf + pos, bufSize - pos, "]}");

        WiFiClient client;
        HTTPClient http;
        http.setConnectTimeout(getHttpTimeoutMs());
        http.setTimeout(getHttpTimeoutMs());

        if (http.begin(client, url))
        {
            http.addHeader("Content-Type", "application/json");
            int code = http.POST(reinterpret_cast<uint8_t*>(buf), strlen(buf));
            if (code == 200)
            {
                anyHttpSuccess = true;
                String resp = http.getString();
                const char* rStart = resp.c_str();
                const char* rEnd   = rStart + resp.length();

                // Jedes JSON-Objekt {...} im command-Array parsen
                const char* objOpen = strchr(rStart, '{');
                if (objOpen) objOpen = strchr(objOpen + 1, '{'); // Äußeres { überspringen
                while (objOpen && objOpen < rEnd)
                {
                    const char* objClose = strchr(objOpen, '}');
                    if (!objClose) break;
                    parseDeviceResponseObject(gwIdx, objOpen, objClose + 1, nowMs);
                    objOpen = strchr(objClose + 1, '{');
                }
            }
            http.end();
        }
    }

    if (anyHttpSuccess)
    {
        _gateways[gwIdx].online = true;
        _gateways[gwIdx].failCount = 0;
    }
    else
    {
        if (_gateways[gwIdx].failCount < 255)
            _gateways[gwIdx].failCount++;
        if (_gateways[gwIdx].failCount >= 3)
            _gateways[gwIdx].online = false;
    }

    // Sammel-Batterie-, Klartext- & Offline-Status des Gateways prüfen
    const EcoIotGwConfig* gwCfg = getGwConfig(gwIdx);
    bool gwBattLow = false;
    uint8_t battThr = getBattThreshold();

    for (uint8_t d = 0; d < ECOIOT_DEVS_PER_GW; d++)
    {
        const EcoIotDeviceConfig* dCfg = getDevConfig(gwIdx, d);
        if ((dCfg->model == ECO_IOT_WFC01 || dCfg->model == ECO_IOT_WFC02) && dCfg->deviceId != 0)
        {
            EcoIotDeviceState& dSt = _gateways[gwIdx].devices[d];
            if (dSt.hasData)
            {
                bool isLow = (dSt.battery <= battThr);
                if (isLow)
                {
                    gwBattLow = true;
                    // Wenn Batterie neu unter Schwelle fällt -> 14-Byte-Klartext senden (Rel-KO 5)
                    if (!dSt.battLow && gwCfg != nullptr && gwCfg->battTxtEn)
                    {
                        char txt14[15] = {};
                        const char* modelStr = (dCfg->model == ECO_IOT_WFC02) ? "WFC02" : "WFC01";
                        snprintf(txt14, sizeof(txt14), "D%02u:%s", d + 1, modelStr);
                        uint16_t txtKo = ECOIOT_KO_OFFSET + (gwIdx * ECOIOT_KO_SINGLE_OFFSET) + 5;
                        EcowittKnxQueue::enqueueString14(txtKo, txt14, ECO_PRIO_NORMAL);
                    }
                }
                dSt.battLow = isLow;
            }
        }
    }
    _gateways[gwIdx].battLow = gwBattLow;
    syncGatewayAlarmKnx(gwIdx);
}

void EcowittIoTModule::parseDeviceResponseObject(uint8_t gwIdx, const char* objStart, const char* objEnd, uint32_t nowMs)
{
    double idVal = 0;
    if (!jsonExtractNumber(objStart, objEnd, "id", idVal) || idVal <= 0)
        return;

    uint32_t devId = static_cast<uint32_t>(idVal);
    int foundIdx = -1;
    for (uint8_t d = 0; d < ECOIOT_DEVS_PER_GW; d++)
    {
        const EcoIotDeviceConfig* dCfg = getDevConfig(gwIdx, d);
        if (dCfg->model != ECO_IOT_NONE && dCfg->deviceId == devId)
        {
            foundIdx = d;
            break;
        }
    }
    if (foundIdx < 0)
        return;

    const EcoIotDeviceConfig* dCfg = getDevConfig(gwIdx, foundIdx);
    EcoIotDeviceState& dSt = _gateways[gwIdx].devices[foundIdx];

    // Guardrail: Status-Feld muss vorhanden sein, sonst war das Sub-GHz-Gerät beschäftigt
    double statusVal = 0;
    const char* statusKey = (dCfg->model == ECO_IOT_AC1100) ? "ac_status" : "water_status";
    if (!jsonExtractNumber(objStart, objEnd, statusKey, statusVal))
        return;

    dSt.hasData = true;
    dSt.isOn = (statusVal >= 0.5);

    double tmp = 0;
    if (jsonExtractNumber(objStart, objEnd, "rfnet_state", tmp))
        dSt.rfOnline = (tmp >= 0.5);
    if (jsonExtractNumber(objStart, objEnd, "battery", tmp))
        dSt.battery = static_cast<uint8_t>(tmp);
    if (jsonExtractNumber(objStart, objEnd, "warning", tmp))
        dSt.warning = static_cast<uint8_t>(tmp);

    // Timer & Restlaufzeit / Restmenge berechnen
    double alwaysOn = 1, valType = 0, targetVal = 0, runTime = 0;
    jsonExtractNumber(objStart, objEnd, "always_on", alwaysOn);
    jsonExtractNumber(objStart, objEnd, "val_type", valType);
    jsonExtractNumber(objStart, objEnd, "val", targetVal);
    jsonExtractNumber(objStart, objEnd, "run_time", runTime);

    dSt.timerActive = (dSt.isOn && alwaysOn < 0.5 && valType > 0.5);
    if (dSt.isOn && alwaysOn < 0.5 && static_cast<uint8_t>(valType) == 1 && targetVal > runTime)
        dSt.remTimeSec = static_cast<uint32_t>(targetVal - runTime);
    else
        dSt.remTimeSec = 0;

    if (dCfg->model == ECO_IOT_AC1100)
    {
        if (jsonExtractNumber(objStart, objEnd, "realtime_power", tmp))
            dSt.pwrOrFlow = static_cast<float>(tmp);
        if (jsonExtractNumber(objStart, objEnd, "elect_total", tmp) && tmp > 0)
            dSt.totalConsump = static_cast<uint32_t>(tmp);
        if (jsonExtractNumber(objStart, objEnd, "ac_voltage", tmp))
            dSt.voltOrTemp = static_cast<float>(tmp);
        if (jsonExtractNumber(objStart, objEnd, "ac_current", tmp))
            dSt.currentA = static_cast<float>(tmp); // mA direkt passend zu DPST-9-21

        dSt.alarmActive = (!dSt.rfOnline || dSt.warning != 0);
    }
    else
    {
        if (dCfg->model == ECO_IOT_WFC02 && jsonExtractNumber(objStart, objEnd, "val_per", tmp))
            dSt.valvePct = static_cast<uint8_t>(tmp);
        if (jsonExtractNumber(objStart, objEnd, "flow_velocity", tmp))
            dSt.pwrOrFlow = static_cast<float>(tmp);
        if (jsonExtractNumber(objStart, objEnd, "water_total", tmp) && tmp > 0)
            dSt.totalConsump = static_cast<uint32_t>(tmp);
        if (jsonExtractNumber(objStart, objEnd, "water_temp", tmp))
            dSt.voltOrTemp = (dCfg->tempUnit == 1) ? static_cast<float>((tmp - 32.0) * 5.0 / 9.0) : static_cast<float>(tmp);

        double happenWater = 0;
        jsonExtractNumber(objStart, objEnd, "happen_water", happenWater);
        if (dSt.isOn && alwaysOn < 0.5 && static_cast<uint8_t>(valType) == 2 && targetVal > happenWater)
            dSt.remLit = static_cast<uint16_t>(targetVal - happenWater);
        else
            dSt.remLit = 0;

        bool battLow = (dSt.battery <= getBattThreshold());
        dSt.alarmActive = (!dSt.rfOnline || dSt.warning != 0 || battLow);
    }

    syncDeviceKnx(gwIdx, foundIdx, nowMs, false);
}

void EcowittIoTModule::syncDeviceKnx(uint8_t gwIdx, uint8_t devIdx, uint32_t nowMs, bool forceMeas)
{
    const EcoIotDeviceConfig* dCfg = getDevConfig(gwIdx, devIdx);
    EcoIotDeviceState& dSt = _gateways[gwIdx].devices[devIdx];

    // 1. High-Priority: Schaltstatus (+1) & Alarm (+11 bei WFC01/02)
    if (!dSt.hasSentIsOn || dSt.isOn != dSt.lastSentIsOn)
    {
        EcowittKnxQueue::enqueueBool(getDevKoNum(gwIdx, devIdx, 1), dSt.isOn, ECO_PRIO_HIGH);
        dSt.lastSentIsOn = dSt.isOn;
        dSt.hasSentIsOn  = true;
    }

    if (dCfg->model == ECO_IOT_WFC02 && dSt.valvePct != dSt.lastSentPct)
    {
        EcowittKnxQueue::enqueueFloat(getDevKoNum(gwIdx, devIdx, 3), ECO_DPT_5, static_cast<float>(dSt.valvePct), ECO_PRIO_HIGH);
        dSt.lastSentPct = dSt.valvePct;
    }

    if (dCfg->model != ECO_IOT_AC1100 && (!dSt.hasSentAlarm || dSt.alarmActive != dSt.lastSentAlarm))
    {
        EcowittKnxQueue::enqueueBool(getDevKoNum(gwIdx, devIdx, 11), dSt.alarmActive, ECO_PRIO_HIGH);
        dSt.lastSentAlarm = dSt.alarmActive;
        dSt.hasSentAlarm  = true;
    }

    // Min/Max-Alarm (+12) auf pwrOrFlow (Leistung W bzw. Durchfluss L/min)
    if (dCfg->almMode != 0)
    {
        float effMin = dSt.hasMinOvr ? dSt.ovrMinVal : dCfg->almMin;
        float effMax = dSt.hasMaxOvr ? dSt.ovrMaxVal : dCfg->almMax;
        bool nextAlm = dSt.minMaxAlarm;
        bool lowTrig  = (dCfg->almMode == 1 || dCfg->almMode == 3) && (dSt.pwrOrFlow < effMin);
        bool highTrig = (dCfg->almMode == 2 || dCfg->almMode == 3) && (dSt.pwrOrFlow > effMax);
        bool lowClr   = (dCfg->almMode == 2) || (dSt.pwrOrFlow >= effMin + dCfg->almHyst);
        bool highClr  = (dCfg->almMode == 1) || (dSt.pwrOrFlow <= effMax - dCfg->almHyst);
        if (lowTrig || highTrig) nextAlm = true;
        else if (lowClr && highClr) nextAlm = false;

        dSt.minMaxAlarm = nextAlm;
        if (!dSt.hasSentMinMax || dSt.minMaxAlarm != dSt.lastSentMinMax)
        {
            EcowittKnxQueue::enqueueBool(getDevKoNum(gwIdx, devIdx, 12), dSt.minMaxAlarm, ECO_PRIO_HIGH);
            dSt.lastSentMinMax = dSt.minMaxAlarm;
            dSt.hasSentMinMax  = true;
        }
    }

    // Gradienten-Alarm (+13)
    if (dCfg->rateMode != 0)
    {
        uint32_t nowSec = nowMs / 1000UL;
        dSt.hist[dSt.histHead] = {nowSec, dSt.pwrOrFlow};
        dSt.histHead = (dSt.histHead + 1) % 8;
        if (dSt.histCount < 8) dSt.histCount++;

        float effThr = dSt.hasRateOvr ? dSt.ovrRateVal : dCfg->rateThr;
        uint32_t winSec = static_cast<uint32_t>(dSt.hasRWinOvr ? dSt.ovrRWinMin : dCfg->rateWinMin) * 60UL;
        bool rateTrig = false;
        for (uint8_t i = 0; i < dSt.histCount; i++)
        {
            if (nowSec - dSt.hist[i].tsSec <= winSec)
            {
                float diff = dSt.pwrOrFlow - dSt.hist[i].val;
                if ((dCfg->rateMode == 1 || dCfg->rateMode == 3) && diff >= effThr) rateTrig = true;
                if ((dCfg->rateMode == 2 || dCfg->rateMode == 3) && -diff >= effThr) rateTrig = true;
            }
        }
        dSt.rateAlarm = rateTrig;
        if (!dSt.hasSentRate || dSt.rateAlarm != dSt.lastSentRate)
        {
            EcowittKnxQueue::enqueueBool(getDevKoNum(gwIdx, devIdx, 13), dSt.rateAlarm, ECO_PRIO_HIGH);
            dSt.lastSentRate = dSt.rateAlarm;
            dSt.hasSentRate  = true;
        }
    }

    // 2. Normal-Priority: Restzeit (+6), Restmenge (+7) & Messwerte (+8..+11) zyklisch
    uint32_t cycMs = static_cast<uint32_t>(dCfg->measCycleSec < 5 ? 60 : dCfg->measCycleSec) * 1000UL;
    if (forceMeas || dSt.timerActive || dSt.lastMeasSentMs == 0 || (nowMs - dSt.lastMeasSentMs) >= cycMs)
    {
        dSt.lastMeasSentMs = nowMs;
        EcowittKnxQueue::enqueueFloat(getDevKoNum(gwIdx, devIdx, 6), ECO_DPT_9, static_cast<float>(dSt.remTimeSec), ECO_PRIO_NORMAL);
        EcowittKnxQueue::enqueueFloat(getDevKoNum(gwIdx, devIdx, 9), ECO_DPT_12, static_cast<float>(dSt.totalConsump), ECO_PRIO_NORMAL);
        if (dCfg->model == ECO_IOT_AC1100)
        {
            EcowittKnxQueue::enqueueFloat(getDevKoNum(gwIdx, devIdx, 8),  ECO_DPT_14, dSt.pwrOrFlow,  ECO_PRIO_NORMAL);
            EcowittKnxQueue::enqueueFloat(getDevKoNum(gwIdx, devIdx, 10), ECO_DPT_9,  dSt.voltOrTemp, ECO_PRIO_NORMAL);
            EcowittKnxQueue::enqueueFloat(getDevKoNum(gwIdx, devIdx, 11), ECO_DPT_9,  dSt.currentA,   ECO_PRIO_NORMAL);
        }
        else
        {
            EcowittKnxQueue::enqueueFloat(getDevKoNum(gwIdx, devIdx, 7),  ECO_DPT_9, static_cast<float>(dSt.remLit), ECO_PRIO_NORMAL);
            EcowittKnxQueue::enqueueFloat(getDevKoNum(gwIdx, devIdx, 8),  ECO_DPT_9, dSt.pwrOrFlow,  ECO_PRIO_NORMAL);
            EcowittKnxQueue::enqueueFloat(getDevKoNum(gwIdx, devIdx, 10), ECO_DPT_9, dSt.voltOrTemp, ECO_PRIO_NORMAL);
        }
    }
}

void EcowittIoTModule::syncGatewayAlarmKnx(uint8_t gwIdx)
{
    if (_gateways == nullptr || gwIdx >= _activeGateways)
        return;

    const EcoIotGwConfig* gwCfg = getGwConfig(gwIdx);
    EcoIotGwRuntime& gwState = _gateways[gwIdx];
    uint16_t gwKoBase = ECOIOT_KO_OFFSET + (gwIdx * ECOIOT_KO_SINGLE_OFFSET);

    // 1. Gateway-Verbindungsstörung (Rel-KO 0: true = gestört/offline, false = online)
    if (!gwState.hasSentOnline || gwState.lastSentOnline != gwState.online)
    {
        EcowittKnxQueue::enqueueBool(gwKoBase + 0, !gwState.online, ECO_PRIO_HIGH);
        gwState.lastSentOnline = gwState.online;
        gwState.hasSentOnline  = true;
    }

    // 2. Sammelalarm Batterie (Rel-KO 4: true = mind. 1 Gerät schwach)
    if (gwCfg != nullptr && gwCfg->battSumEn)
    {
        if (!gwState.hasSentBatt || gwState.lastSentBatt != gwState.battLow)
        {
            EcowittKnxQueue::enqueueBool(gwKoBase + 4, gwState.battLow, ECO_PRIO_HIGH);
            gwState.lastSentBatt = gwState.battLow;
            gwState.hasSentBatt  = true;
        }
    }
}

void EcowittIoTModule::scanGatewayDevices(uint8_t gwIdx, char* buf, size_t bufSize)
{
    IPAddress ip = resolveGatewayIp(gwIdx);
    if (ip[0] == 0)
    {
        logInfoP("IoT Scan GW%u: Keine gueltige IP-Adresse!", gwIdx + 1);
        return;
    }
    char url[64];
    snprintf(url, sizeof(url), "http://%u.%u.%u.%u/get_iot_device_list", ip[0], ip[1], ip[2], ip[3]);
    WiFiClient client;
    HTTPClient http;
    http.setConnectTimeout(getHttpTimeoutMs());
    http.setTimeout(getHttpTimeoutMs());
    if (!http.begin(client, url))
        return;
    int code = http.GET();
    if (code != 200)
    {
        logInfoP("IoT Scan GW%u (%u.%u.%u.%u) fehlgeschlagen: HTTP %d", gwIdx + 1, ip[0], ip[1], ip[2], ip[3], code);
        http.end();
        return;
    }
    String resp = http.getString();
    http.end();
    logInfoP("=== IoT Discovery GW%u (%u.%u.%u.%u) ===", gwIdx + 1, ip[0], ip[1], ip[2], ip[3]);
    const char* rStart = resp.c_str();
    const char* rEnd   = rStart + resp.length();
    const char* objOpen = strchr(rStart, '{');
    if (objOpen) objOpen = strchr(objOpen + 1, '{');
    uint8_t count = 0;
    while (objOpen && objOpen < rEnd)
    {
        const char* objClose = strchr(objOpen, '}');
        if (!objClose) break;
        double id = 0, model = 0, batt = 0, rssi = 0, rf = 0;
        char nick[32] = {0};
        jsonExtractNumber(objOpen, objClose, "id", id);
        jsonExtractNumber(objOpen, objClose, "model", model);
        jsonExtractNumber(objOpen, objClose, "battery", batt);
        jsonExtractNumber(objOpen, objClose, "signal", rssi);
        jsonExtractNumber(objOpen, objClose, "rfnet_state", rf);
        jsonExtractString(objOpen, objClose, "nickname", nick, sizeof(nick));
        const char* mName = (model == 1) ? "WFC01" : (model == 2) ? "AC1100" : (model == 3) ? "WFC02" : "UNBEKANNT";
        logInfoP("  #%u: ID=%lu | Typ=%s (%u) | Name='%s' | Online=%u | Batt=%u | RSSI=%u",
            ++count, (unsigned long)id, mName, (unsigned)model, nick, (unsigned)rf, (unsigned)batt, (unsigned)rssi);
            objOpen = strchr(objClose + 1, '{');
    }
    if (count == 0)
        logInfoP("  Keine IoT-Geraete am Gateway gekoppelt.");
}

// --- OpenKNX Konsolenbefehle ('eco iot ...') ---
void EcowittIoTModule::showInformations()
{
    logInfoP("EcowittIoT: %u aktive Gateways konfiguriert", _activeGateways);
}

void EcowittIoTModule::showHelp()
{
    openknx.console.printHelpLine("eco iot", "Status der IoT-Gateways & aktiven Geraete");
    openknx.console.printHelpLine("eco iot scan <1..8>", "Liest alle gekoppelten WFC01/WFC02/AC1100 + IDs vom Gateway");
    openknx.console.printHelpLine("eco iot poll <1..8>", "Loest sofortige Status-Abfrage fuer ein Gateway aus");
    openknx.console.printHelpLine("eco iot set   <on|off>", "Schaltet Geraet (gw 1..8, dev 1..16) manuell");
}

bool EcowittIoTModule::processCommand(const std::string cmd, bool diagnoseKo)
{
    if (diagnoseKo || cmd.rfind("eco iot", 0) != 0)
        return false;
    if (!_configured || !_gateways || _activeGateways == 0)
    {
        logInfoP("EcowittIoT nicht konfiguriert oder 0 Gateways aktiv.");
        return true;
    }
    if (cmd == "eco iot")
    {
        for (uint8_t gw = 0; gw < _activeGateways; gw++)
        {
            IPAddress ip = resolveGatewayIp(gw);
            logInfoP("GW%u: IP=%u.%u.%u.%u | Online=%s | BattLow=%s",
                gw + 1, ip[0], ip[1], ip[2], ip[3],
                _gateways[gw].online ? "JA" : "NEIN",
                _gateways[gw].battLow ? "JA" : "NEIN");
            for (uint8_t d = 0; d < ECOIOT_DEVS_PER_GW; d++)
            {
                const EcoIotDeviceConfig* dCfg = getDevConfig(gw, d);
                if (dCfg->model == ECO_IOT_NONE || dCfg->deviceId == 0)
                    continue;
                const EcoIotDeviceState& dSt = _gateways[gw].devices[d];
                logInfoP("  D%02u (ID %lu, Typ %u): %s | Rest=%lus/%uL | Val=%.1f | Tot=%lu",
                    d + 1, (unsigned long)dCfg->deviceId, dCfg->model,
                    dSt.isOn ? "EIN" : "AUS", (unsigned long)dSt.remTimeSec, dSt.remLit,
                    dSt.pwrOrFlow, (unsigned long)dSt.totalConsump);
            }
        }
        return true;
    }
    unsigned int gw = 0, dev = 0;
    char action[16] = {0};
    if (sscanf(cmd.c_str(), "eco iot scan %u", &gw) == 1 && gw >= 1 && gw <= _activeGateways)
    {
        enqueueGatewayPoll(gw - 1, true);
        return true;
    }
    if (sscanf(cmd.c_str(), "eco iot poll %u", &gw) == 1 && gw >= 1 && gw <= _activeGateways)
    {
        enqueueGatewayPoll(gw - 1, false);
        return true;
    }
    if (sscanf(cmd.c_str(), "eco iot set %u %u %15s", &gw, &dev, action) == 3 &&
        gw >= 1 && gw <= _activeGateways && dev >= 1 && dev <= ECOIOT_DEVS_PER_GW)
    {
        const EcoIotDeviceConfig* dCfg = getDevConfig(gw - 1, dev - 1);
        if (dCfg->model == ECO_IOT_NONE || dCfg->deviceId == 0)
        {
            logInfoP("Geraet GW%u D%02u ist in der ETS deaktiviert.", gw, dev);
            return true;
        }
        if (strcmp(action, "on") == 0 || strcmp(action, "1") == 0)
        {
            enqueueDeviceStart(gw - 1, dev - 1);
            logInfoP("Start-Befehl fuer GW%u D%02u eingereiht.", gw, dev);
        }
        else
        {
            enqueueDeviceStop(gw - 1, dev - 1);
            logInfoP("Stopp-Befehl fuer GW%u D%02u eingereiht.", gw, dev);
        }
        return true;
    }
    return false;
}

void EcowittIoTModule::initDeviceParamKos(uint8_t gwIdx, uint8_t devIdx)
{
    const EcoIotDeviceConfig* dCfg = getDevConfig(gwIdx, devIdx);
    if (dCfg->model == ECO_IOT_NONE || dCfg->deviceId == 0)
        return;

    const Dpt& measDpt = (dCfg->model == ECO_IOT_AC1100) ? DPT_Value_Power : DPT_Value_Volume_Flow;

    if (dCfg->busMinEn && (dCfg->almMode == 1 || dCfg->almMode == 3))
    {
        knx.getGroupObject(getDevKoNum(gwIdx, devIdx, 14)).valueNoSend(dCfg->almMin, measDpt);
    }
    if (dCfg->busMaxEn && (dCfg->almMode == 2 || dCfg->almMode == 3))
    {
        knx.getGroupObject(getDevKoNum(gwIdx, devIdx, 15)).valueNoSend(dCfg->almMax, measDpt);
    }
    if (dCfg->busRateEn && dCfg->rateMode != 0)
    {
        knx.getGroupObject(getDevKoNum(gwIdx, devIdx, 16)).valueNoSend(dCfg->rateThr, measDpt);
    }
    if (dCfg->busRWinEn && dCfg->rateMode != 0)
    {
        knx.getGroupObject(getDevKoNum(gwIdx, devIdx, 17)).valueNoSend(dCfg->rateWinMin, DPT_Value_2_Ucount);
    }
}

uint8_t EcowittIoTModule::getIoTLedState() const
{
    if (!_configured || !_gateways || _activeGateways == 0)
        return 0;

    uint8_t enabledCnt = 0;
    uint8_t onlineCnt  = 0;
    for (uint8_t gw = 0; gw < _activeGateways; gw++)
    {
        const EcoIotGwConfig* cfg = getGwConfig(gw);
        if (cfg->ipSource == ECO_IOT_GW_DISABLED)
            continue;
        enabledCnt++;
        if (_gateways[gw].online)
            onlineCnt++;
    }
    if (enabledCnt == 0)          return 0; // Keines konfiguriert -> Aus
    if (onlineCnt == enabledCnt)  return 1; // Alle OK -> Grün
    if (onlineCnt == 0)           return 3; // Alle gestört -> Rot
    return 2;                               // Teilweise gestört -> Gelb
}
