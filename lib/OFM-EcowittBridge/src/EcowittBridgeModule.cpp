#include "EcowittBridgeModule.h"
#include "EcowittConverter.h"
#include "EcowittEvaluator.h"
#include "EcowittKnxQueue.h"
#include <NetworkModule.h>
#include <HTTPClient.h>
#include <stdlib.h>
#include <time.h>
#include <new>

EcowittBridgeModule openknxEcowittBridgeModule;

const std::string EcowittBridgeModule::name()
{
    return "EcowittBridge";
}

const std::string EcowittBridgeModule::version()
{
    return "0.3.0";
}

uint32_t EcowittBridgeModule::getPrimaryBaseOffset() const
{
    return getEcoSlots()[0].paramBlockOffset;
}

uint32_t EcowittBridgeModule::getSlotGatewayBaseOffset(uint8_t slotIdx, uint8_t gwIdx) const
{
    const EcoSlotInfo& slot = getEcoSlots()[slotIdx];
    // Primary Slot (slotIdx == 0): +0 NumGw (1B), +1..2 HttpPort (2B)
    // +3..4 StartupDelaySec, +5 RateLimit  -> Gateways ab +6
    // Sekundäre Slots (slotIdx >= 1): Gateways ab +0
    uint32_t headerBytes = (slotIdx == 0) ? 6 : 0;
    return slot.paramBlockOffset + headerBytes + (gwIdx * slot.bytesPerGw);
}

uint16_t EcowittBridgeModule::getHttpPort() const
{
    uint16_t port = knx.paramWord(getPrimaryBaseOffset() + 1);
    return (port > 0) ? port : 8080;
}

uint16_t EcowittBridgeModule::getGatewayWatchdogSec(uint8_t gwIdx) const
{
    return knx.paramWord(getSlotGatewayBaseOffset(0, gwIdx) + 0);
}

bool EcowittBridgeModule::isForwardEnabled(uint8_t gwIdx) const
{
    return knx.paramByte(getSlotGatewayBaseOffset(0, gwIdx) + 2) != 0;
}

const char* EcowittBridgeModule::getForwardUrl(uint8_t gwIdx) const
{
    return reinterpret_cast<const char*>(knx.paramData(getSlotGatewayBaseOffset(0, gwIdx) + 3));
}

uint16_t EcowittBridgeModule::getForwardTimeoutMs(uint8_t gwIdx) const
{
    uint16_t t = knx.paramWord(getSlotGatewayBaseOffset(0, gwIdx) + 67);
    return (t >= 100) ? t : 1500;
}

bool EcowittBridgeModule::isClimatePairEnabled(uint8_t slotIdx, uint8_t gwIdx, uint16_t relEnableOffset) const
{
    return knx.paramByte(getSlotGatewayBaseOffset(slotIdx, gwIdx) + relEnableOffset) != 0;
}

bool EcowittBridgeModule::isLuxEnabled(uint8_t slotIdx, uint8_t gwIdx) const
{
    if (ECO_LUX_ENABLE_OFF == 0)
        return false;
    return knx.paramByte(getSlotGatewayBaseOffset(slotIdx, gwIdx) + ECO_LUX_ENABLE_OFF) != 0;
}

float EcowittBridgeModule::getLuxFactor(uint8_t slotIdx, uint8_t gwIdx) const
{
    if (ECO_LUX_FACTOR_OFF == 0)
        return 122.0f;
    float f = static_cast<float>(knx.paramFloat(getSlotGatewayBaseOffset(slotIdx, gwIdx) + ECO_LUX_FACTOR_OFF, Float_Enc_IEEE754Single));
    return (f > 0.0f) ? f : 122.0f;
}

const EcoSensorConfig* EcowittBridgeModule::getSensorConfig(uint8_t slotIdx, uint8_t gwIdx, const EcoSensorEntry& entry) const
{
    uint32_t gwBase = getSlotGatewayBaseOffset(slotIdx, gwIdx);
    const EcoSensorConfig* ownCfg = reinterpret_cast<const EcoSensorConfig*>(knx.paramData(gwBase + entry.relMemOffset));

    if (entry.groupCfgModeOffset != 0)
    {
        bool groupUsesMaster = (knx.paramByte(gwBase + entry.groupCfgModeOffset) == 1);
        bool itemUsesMaster  = (ownCfg != nullptr && ownCfg->useMaster == 1);
        if (groupUsesMaster || itemUsesMaster)
        {
            return reinterpret_cast<const EcoSensorConfig*>(knx.paramData(gwBase + entry.masterMemOffset));
        }
    }
    return ownCfg;
}

IPAddress EcowittBridgeModule::getGatewayIp(uint8_t gwIdx) const
{
    if (_gateways == nullptr || gwIdx >= _activeGateways)
        return IPAddress(0, 0, 0, 0);
    return _gateways[gwIdx].lastKnownIp;
}

bool EcowittBridgeModule::isGatewayOnline(uint8_t gwIdx) const
{
    if (_gateways == nullptr || gwIdx >= _activeGateways)
        return false;
    return _gateways[gwIdx].everReceived && !_gateways[gwIdx].offlineAlarm;
}

void EcowittBridgeModule::setup(bool configured)
{
    if (!configured)
        return;

    uint16_t startDelaySec = knx.paramWord(getPrimaryBaseOffset() + 3);
    uint8_t  rateLimit     = knx.paramByte(getPrimaryBaseOffset() + 5);
    EcowittKnxQueue::init(static_cast<uint32_t>(startDelaySec) * 1000UL, rateLimit);

    uint8_t numGw = knx.paramByte(getPrimaryBaseOffset());
    _activeGateways = (numGw <= ECO_MAX_GATEWAYS) ? numGw : ECO_MAX_GATEWAYS;

    if (_activeGateways == 0)
    {
        logInfoP("EcowittBridge deaktiviert (0 Gateways konfiguriert)");
        return;
    }

    _gateways = new EcoGatewayState[_activeGateways]();

    // Aktivierte Bus-Vorgabe-KOs (+9..+12) mit ETS-Startwerten vorbefüllen
    for (uint8_t gw = 0; gw < _activeGateways; gw++)
    {
        for (uint16_t i = 0; i < ECO_SENSOR_COUNT; i++)
        {
            const EcoSensorEntry& entry = ECO_SENSORS[i];
            uint8_t grpMode = knx.paramByte(getSlotGatewayBaseOffset(entry.slotIdx, gw) + entry.groupEnableOffset);
            if (grpMode == 0)
                continue;

            const EcoSensorConfig* cfg = getSensorConfig(entry.slotIdx, gw, entry);
            if (cfg != nullptr)
                EcowittEvaluator::initParamKos(gw, entry, *cfg);
        }
    }   

    _httpPort = getHttpPort();
    logInfoP("EcowittBridge initialisiert (%u Gateways, Port %u, %u Slots, %u Sensoren)",
             _activeGateways, _httpPort, ECO_SLOT_COUNT, ECO_SENSOR_COUNT);
}

void EcowittBridgeModule::startForwardWorker()
{
    if (_fwdQueue != nullptr)
        return;

    _fwdQueue = xQueueCreate(4, sizeof(EcoForwardJob));
    if (_fwdQueue == nullptr)
        return;

    if (xTaskCreatePinnedToCore(EcowittBridgeModule::forwardWorkerTask, "eco_fwd", 6144, this, 1, &_fwdTask, 0) != pdPASS)
    {
        vQueueDelete(_fwdQueue);
        _fwdQueue = nullptr;
    }
}

void EcowittBridgeModule::forwardWorkerTask(void* param)
{
    auto* self = static_cast<EcowittBridgeModule*>(param);
    EcoForwardJob job{};

    for (;;)
    {
        if (xQueueReceive(self->_fwdQueue, &job, portMAX_DELAY) == pdTRUE)
        {
            if (job.isWindPoll)
            {
                self->pollGatewayWindLiveData(job.gwIdx);
                continue;
            }
    
            if (job.body != nullptr && job.url[0] != '\0')
            {
                HTTPClient http;
                http.setConnectTimeout(job.timeoutMs);
                http.setTimeout(job.timeoutMs);

                if (http.begin(job.url))
                {
                    http.addHeader("Content-Type", "application/x-www-form-urlencoded");
                    int code = http.POST(reinterpret_cast<uint8_t*>(job.body), job.bodyLen);
                    if (code <= 0)
                    {
                        openknx.logger.logMacroWrapper(33, self->logPrefix().c_str(),
                                                       "GW%u HTTP-Forward fehlgeschlagen (%s): %s",
                                                       job.gwIdx + 1, job.url, http.errorToString(code).c_str());
                    }
                    http.end();
                }
            }
            delete[] job.body;
            job.body = nullptr;
        }
    }
}

void EcowittBridgeModule::startHttpServer()
{
    if (_serverStarted)
        return;

    _server = new WebServer(_httpPort);
    _server->on("/gw1", HTTP_POST, [this]() { this->handleGatewayPost(0); });
    _server->on("/gw2", HTTP_POST, [this]() { this->handleGatewayPost(1); });
    _server->on("/gw3", HTTP_POST, [this]() { this->handleGatewayPost(2); });
    _server->on("/gw4", HTTP_POST, [this]() { this->handleGatewayPost(3); });
    _server->onNotFound([this]() {
        _server->send(404, "text/plain", "EcowittBridge: Use POST /gw1 .. /gw4");
    });

    _server->begin();
    startForwardWorker();
    _serverStarted = true;
    logInfoP("HTTP-Endpunkt gestartet auf Port %u (/gw1 .. /gw4)", _httpPort);
}

void EcowittBridgeModule::loop(bool configured)
{
    if (!configured || _activeGateways == 0 || _gateways == nullptr)
        return;

    if (!_serverStarted && openknxNetwork.established())
        startHttpServer();

    if (_serverStarted && _server != nullptr)
        _server->handleClient();

    uint32_t nowMs = millis();
    static uint32_t lastEvalMs = 0;
    if (nowMs - lastEvalMs < ECO_LOOPDELAY_MS)
    {
        EcowittKnxQueue::loop(nowMs);
        return;
    }
    lastEvalMs = nowMs;

    const EcoSlotInfo& primSlot = getEcoSlots()[0];

    for (uint8_t gw = 0; gw < _activeGateways; gw++)
    {
        EcoGatewayState& gwState = _gateways[gw];

        // 1. Gateway-Watchdog (Slot 0, Rel-KO 1)
        uint16_t wdSec = getGatewayWatchdogSec(gw);
        if (wdSec > 0 && gwState.everReceived && !gwState.offlineAlarm)
        {
            if (nowMs - gwState.lastPacketMs >= static_cast<uint32_t>(wdSec) * 1000UL)
            {
                gwState.offlineAlarm = true;
                uint16_t wdKo = primSlot.koOffset + (gw * primSlot.kosPerGw) + 0;
                //knx.getGroupObject(wdKo).value(true, DPT_Alarm);
                EcowittKnxQueue::enqueueBool(wdKo, true, ECO_PRIO_HIGH);
                logWarningP("Gateway %u Verbindungsstörung (Timeout > %u s)", gw + 1, wdSec);
            }
        }
        // 1b. Physische Geräte-Timeouts (ECO_DEVICES) prüfen
        for (uint16_t dIdx = 0; dIdx < ECO_DEVICE_COUNT; dIdx++)
        {
            const EcoDeviceEntry& dEnt = ECO_DEVICES[dIdx];
            uint32_t devMemOff = getSlotGatewayBaseOffset(dEnt.slotIdx, gw) + dEnt.relMemOffset;
            const EcoDeviceConfig* dCfg = reinterpret_cast<const EcoDeviceConfig*>(knx.paramData(devMemOff));
            EcoDeviceState& dSt = gwState.devices[dIdx];

            if (dCfg->timeoutMin > 0 && dSt.hasSeen && !dSt.timeoutAlarm)
            {
                if (nowMs - dSt.lastSeenMs >= static_cast<uint32_t>(dCfg->timeoutMin) * 60000UL)
                {
                    dSt.timeoutAlarm = true;
                    uint16_t toutKo = EcowittEvaluator::getKoNumber(dEnt.slotIdx, gw, dEnt.koTimeout, 0);
                    EcowittKnxQueue::enqueueBool(toutKo, true, ECO_PRIO_HIGH);
                    dSt.lastSentTimeout = true;
                    dSt.hasSentTimeout  = true;
                    logWarningP("GW%u Geraet '%s' Ausfall-Timeout (> %u Min)", gw + 1, dEnt.name, dCfg->timeoutMin);
                }
            }
        }

        // 1c. Optionales Schnell-Polling für Winddaten (GET /get_livedata_info)
        if (isWindFastPollEnabled(gw) && gwState.lastKnownIp[0] != 0)
        {
            uint32_t pollIntMs = static_cast<uint32_t>(getWindFastPollSec(gw)) * 1000UL;
            if (nowMs - gwState.lastWindPollMs >= pollIntMs)
            {
                gwState.lastWindPollMs = nowMs;
                enqueueWindPoll(gw);
            }
        }

        // 2. Alle Sensoren über alle Slots im Loop prüfen
        for (uint16_t i = 0; i < ECO_SENSOR_COUNT; i++)
        {
            const EcoSensorEntry& entry = ECO_SENSORS[i];
            if (entry.isLuxVirtual && !isLuxEnabled(entry.slotIdx, gw))
                continue;
            if (entry.isVirtual && !entry.isLuxVirtual && !isClimatePairEnabled(entry.slotIdx, gw, entry.climateEnableOffset))
                continue;

            uint8_t grpMode = knx.paramByte(getSlotGatewayBaseOffset(entry.slotIdx, gw) + entry.groupEnableOffset);
            if (grpMode == 0)
                continue;

            const EcoSensorConfig* cfg = getSensorConfig(entry.slotIdx, gw, entry);
            if (cfg != nullptr)
            {
                EcowittEvaluator::processLoop(gw, entry, *cfg, gwState.sensors[i], nowMs, (grpMode == 2));
            }
        }
    }
    EcowittKnxQueue::loop(nowMs);
}

static bool extractPasskey(const String& body, char* outKey, size_t maxLen)
{
    const char* p = strstr(body.c_str(), "PASSKEY=");
    if (p == nullptr)
        return false;
    // Sicherstellen, dass PASSKEY= am Anfang oder direkt nach '&' steht
    if (p != body.c_str() && *(p - 1) != '&')
        return false;

    p += 8; // Länge von "PASSKEY="
    size_t i = 0;
    while (*p != '\0' && *p != '&' && i + 1 < maxLen)
    {
        outKey[i++] = *p++;
    }
    outKey[i] = '\0';
    return (i > 0);
}

void EcowittBridgeModule::handleGatewayPost(uint8_t gwIdx)
{
    if (gwIdx >= _activeGateways || _gateways == nullptr)
    {
        _server->send(403, "text/plain", "Gateway channel disabled in ETS");
        return;
    }

    uint32_t nowMs = millis();
    EcoGatewayState& gwState = _gateways[gwIdx];

    gwState.lastKnownIp  = _server->client().remoteIP();
    gwState.lastPacketMs = nowMs;
    gwState.everReceived = true;

    if (gwState.offlineAlarm)
    {
        gwState.offlineAlarm = false;
        const EcoSlotInfo& primSlot = getEcoSlots()[0];
        uint16_t wdKo = primSlot.koOffset + (gwIdx * primSlot.kosPerGw) + 0;
        //knx.getGroupObject(wdKo).value(false, DPT_Alarm);
        EcowittKnxQueue::enqueueBool(wdKo, false, ECO_PRIO_HIGH);
        logInfoP("Gateway %u wieder online (%s)", gwIdx + 1, gwState.lastKnownIp.toString().c_str());
    }

    constexpr size_t ECO_MAX_PAYLOAD_BYTES = 8192;
    String rawBody;
    if (_server->hasArg("plain"))
    {
        rawBody = _server->arg("plain");
        if (rawBody.length() > ECO_MAX_PAYLOAD_BYTES)
        {
            _server->send(413, "text/plain", "Payload Too Large (max 8192 bytes)");
            return;
        }
    }
    else
    {
        for (int i = 0; i < _server->args(); i++)
        {
            size_t addLen = _server->argName(i).length() + _server->arg(i).length() + (i > 0 ? 2 : 1);
            if (rawBody.length() + addLen > ECO_MAX_PAYLOAD_BYTES)
            {
                _server->send(413, "text/plain", "Payload Too Large (max 8192 bytes)");
                return;
            }
            if (i > 0)
                rawBody += '&';
            rawBody += _server->argName(i);
            rawBody += '=';
            rawBody += _server->arg(i);
        }
    }

    char rxPasskey[40] = {0};
    if (extractPasskey(rawBody, rxPasskey, sizeof(rxPasskey)))
    {
        if (gwState.boundPasskey[0] == '\0')
        {
            // Erster Push auf /gwX -> PASSKEY an diesen Kanal binden
            strncpy(gwState.boundPasskey, rxPasskey, sizeof(gwState.boundPasskey) - 1);
            gwState.boundPasskey[sizeof(gwState.boundPasskey) - 1] = '\0';
            logInfoP("Gateway %u an PASSKEY %.8s... gebunden", gwIdx + 1, gwState.boundPasskey);
        }
        else if (strcmp(gwState.boundPasskey, rxPasskey) != 0)
        {
            // Fremdes Gateway sendet auf denselben Endpunkt -> HTTP 409 Conflict + 60s LED-Blinken
            gwState.conflictUntilMs = nowMs + 60000UL;
            _server->send(409, "text/plain", "Conflict: Endpoint already bound to another gateway PASSKEY");
            logWarningP("Konflikt auf /gw%u: Fremder PASSKEY %.8s... abgewiesen (gebunden an %.8s...)",
                        gwIdx + 1, rxPasskey, gwState.boundPasskey);
            return;
        }
    }

    _server->send(200, "text/plain", "OK");

    if (isForwardEnabled(gwIdx))
        forwardPayload(gwIdx, rawBody);

    parseAndDispatchPayload(gwIdx, rawBody, nowMs);
}

void EcowittBridgeModule::forwardPayload(uint8_t gwIdx, const String& rawBody)
{
    if (_fwdQueue == nullptr)
        return;
    const char* url = getForwardUrl(gwIdx);
    if (url == nullptr || url[0] == '\0')
        return;
    size_t len = rawBody.length();
    if (len == 0)
        return;
    char* bodyCopy = new (std::nothrow) char[len + 1];
    if (bodyCopy == nullptr)
        return;
    memcpy(bodyCopy, rawBody.c_str(), len + 1);
    EcoForwardJob job{};
    job.gwIdx     = gwIdx;
    job.timeoutMs = getForwardTimeoutMs(gwIdx);
    strncpy(job.url, url, sizeof(job.url) - 1);
    job.url[sizeof(job.url) - 1] = '\0';
    job.body    = bodyCopy;
    job.bodyLen = len;
    if (xQueueSend(_fwdQueue, &job, 0) != pdTRUE)
        delete[] bodyCopy;
}

int EcowittBridgeModule::findSensorIndex(const char* key) const
{
    for (uint16_t i = 0; i < ECO_SENSOR_COUNT; i++)
    {
        if (!ECO_SENSORS[i].isVirtual && strcmp(ECO_SENSORS[i].key, key) == 0)
            return static_cast<int>(i);
    }
    return -1;
}

bool EcowittBridgeModule::isEcowittBatteryKey(const char* key)
{
    return (strstr(key, "batt") != nullptr || 
            strcmp(key, "ws90cap_volt") == 0 || 
            strcmp(key, "wqtbatt") == 0 || 
            strcmp(key, "wh85batt") == 0 || 
            strcmp(key, "wh69batt") == 0 || 
            strcmp(key, "wn64batt") == 0);
}

bool EcowittBridgeModule::evaluateBatteryLow(const char* key, float val)
{
    // Balkenstufen 0..5 (WH41/43, WH45/46; 6 = Netzteil)
    if (strncmp(key, "pm25batt", 8) == 0 || 
        strncmp(key, "co2_batt", 8) == 0)
        return (val <= 1.0f);

    // WS90 Superkondensator / Goldcap (kritisch unter 3.2 V)
    if (strncmp(key, "ws90cap_volt", 12) == 0)
        return (val > 0.1f && val <= 3.2f);

    // 2x AA in Reihe (WS80 / WS90 Backup-Batterien)
    if (strncmp(key, "wh90batt", 8) == 0 || 
        strncmp(key, "ws90batt", 8) == 0 || 
        strncmp(key, "wh80batt", 8) == 0 || 
        strncmp(key, "wh85batt", 8) == 0 || 
        strncmp(key, "wh68batt", 8) == 0 || 
        strncmp(key, "wh69batt", 8) == 0 ||
        strncmp(key, "ldsbatt", 7) == 0)
        return (val > 0.1f && val <= 2.4f);

    // 1x AA / AAA in Volt (WH51/52, WN34, WN35, WS68)
    if (strncmp(key, "soilbatt", 8) == 0 ||
        strncmp(key, "tf_batt",  7) == 0 ||
        strncmp(key, "leaf_batt",9) == 0 ||
        strncmp(key, "wh68batt", 8) == 0)
        return (val > 0.1f && val <= 1.2f);

    // Klassische Ecowitt-Flags: 0 = OK, 1 = Batterie schwach
    return (val >= 0.5f);
}

void EcowittBridgeModule::markDeviceSeen(uint8_t gwIdx, uint16_t dIdx, uint32_t nowMs)
{
    if (dIdx >= ECO_DEVICE_COUNT)
        return;
    EcoDeviceState& dSt = _gateways[gwIdx].devices[dIdx];
    dSt.lastSeenMs = nowMs;
    dSt.hasSeen    = true;
    if (dSt.timeoutAlarm)
    {
        dSt.timeoutAlarm = false;
        const EcoDeviceEntry& dEnt = ECO_DEVICES[dIdx];
        uint16_t toutKo = EcowittEvaluator::getKoNumber(dEnt.slotIdx, gwIdx, dEnt.koTimeout, 0);
        EcowittKnxQueue::enqueueBool(toutKo, false, ECO_PRIO_HIGH);
        dSt.lastSentTimeout = false;
        dSt.hasSentTimeout  = true;
    }
}

void EcowittBridgeModule::handleBatteryKey(uint8_t gwIdx, const char* keyStr, float val)
{
    uint32_t nowMs = millis();
    EcoGatewayState& gwState = _gateways[gwIdx];
    bool isLow = false;
    
    // 1. Pruefen, ob der Key zu einem physischen Geraet in ECO_DEVICES gehoert (battKey oder ws90cap_volt)
    for (uint16_t dIdx = 0; dIdx < ECO_DEVICE_COUNT; dIdx++)
    {
        const EcoDeviceEntry& dEnt = ECO_DEVICES[dIdx];
        uint32_t devMemOff = getSlotGatewayBaseOffset(dEnt.slotIdx, gwIdx) + dEnt.relMemOffset;
        const EcoDeviceConfig* dCfg = reinterpret_cast<const EcoDeviceConfig*>(knx.paramData(devMemOff));
        EcoDeviceState& dSt = gwState.devices[dIdx];

        if (dEnt.battKey[0] != '\0' && strcmp(keyStr, dEnt.battKey) == 0)
        {
            dSt.lastSeenMs = nowMs;
            dSt.hasSeen    = true;

            isLow = evaluateBatteryLow(keyStr, val);

            dSt.battLow = isLow;
            if (dCfg->battEn && (!dSt.hasSentBatt || dSt.battLow != dSt.lastSentBatt))
            {
                uint16_t koNum = EcowittEvaluator::getKoNumber(dEnt.slotIdx, gwIdx, dEnt.koBatt, 0);
                EcowittKnxQueue::enqueueBool(koNum, dSt.battLow, ECO_PRIO_HIGH);
                dSt.lastSentBatt = dSt.battLow;
                dSt.hasSentBatt  = true;
            }
            markDeviceSeen(gwIdx, dIdx, nowMs);
        }
        else if (dEnt.hasCapVolt && strcmp(keyStr, "ws90cap_volt") == 0)
        {
            dSt.capVolt = val;
            if (dCfg->capVoltEn && fabsf(dSt.capVolt - dSt.lastSentCap) >= 0.1f)
            {
                uint16_t koNum = EcowittEvaluator::getKoNumber(dEnt.slotIdx, gwIdx, dEnt.koCapVolt, 0);
                EcowittKnxQueue::enqueueFloat(koNum, ECO_DPT_9, dSt.capVolt, ECO_PRIO_NORMAL);
                dSt.lastSentCap = dSt.capVolt;
            }
            markDeviceSeen(gwIdx, dIdx, nowMs);
        }        
    }

    // 2. Liste der schwachen Keys pro Gateway pflegen (für Sammelalarm & 14-Byte-Text)
    int foundPos = -1;
    for (uint8_t k = 0; k < gwState.lowBattCount; k++)
    {
        if (strcmp(gwState.lowBattKeys[k], keyStr) == 0)
        {
            foundPos = static_cast<int>(k);
            break;
        }
    }

    bool newlyAdded = false;
    if (isLow && foundPos < 0 && gwState.lowBattCount < EcoGatewayState::MAX_LOW_BATT_KEYS)
    {
        strncpy(gwState.lowBattKeys[gwState.lowBattCount], keyStr, sizeof(gwState.lowBattKeys[0]) - 1);
        gwState.lowBattKeys[gwState.lowBattCount][sizeof(gwState.lowBattKeys[0]) - 1] = '\0';
        gwState.lowBattCount++;
        newlyAdded = true;
    }
    else if (!isLow && foundPos >= 0)
    {
        for (uint8_t k = static_cast<uint8_t>(foundPos); k + 1 < gwState.lowBattCount; k++)
            strcpy(gwState.lowBattKeys[k], gwState.lowBattKeys[k + 1]);
        gwState.lowBattCount--;
    }

    // 3. Gateway-Sammelalarm (Rel-KO 1) und optionales 14-Byte-Klartext-KO (Rel-KO 2)
    uint32_t gwBase0 = getSlotGatewayBaseOffset(0, gwIdx);
    bool sumEnabled = (knx.paramByte(gwBase0 + 70) != 0);
    bool txtEnabled = (knx.paramByte(gwBase0 + 71) != 0);
    const EcoSlotInfo* slots = getEcoSlots();
    const EcoSlotInfo& primSlot = slots[0];

    bool anyLow = (gwState.lowBattCount > 0);
    if (sumEnabled && (!gwState.gwBattSent || gwState.gwBattLow != anyLow))
    {
        gwState.gwBattLow  = anyLow;
        gwState.gwBattSent = true;
        uint16_t sumKo = primSlot.koOffset + (gwIdx * primSlot.kosPerGw) + 1;
        //knx.getGroupObject(sumKo).value(anyLow, DPT_Alarm);
        EcowittKnxQueue::enqueueBool(sumKo, anyLow, ECO_PRIO_HIGH);
    }

    if (txtEnabled && newlyAdded)
    {
        char txt14[15] = {};
        strncpy(txt14, keyStr, 14); // DPST-16-1 nimmt maximal 14 Zeichen
        uint16_t txtKo = primSlot.koOffset + (gwIdx * primSlot.kosPerGw) + 2;
        //knx.getGroupObject(txtKo).value(txt14, DPT_String_ASCII);
        EcowittKnxQueue::enqueueString14(txtKo, txt14, ECO_PRIO_NORMAL);

    }
}

void EcowittBridgeModule::parseAndDispatchPayload(uint8_t gwIdx, const String& body, uint32_t nowMs)
{
    EcoGatewayState& gwState = _gateways[gwIdx];
    const EcoSlotInfo* slots = getEcoSlots();

    char* cursor = const_cast<char*>(body.c_str());
    while (cursor != nullptr && *cursor != '\0')
    {
        char* amp = strchr(cursor, '&');
        if (amp != nullptr)
            *amp = '\0';

        char* eq = strchr(cursor, '=');
        if (eq != nullptr && eq > cursor)
        {
            *eq = '\0';
            const char* keyStr = cursor;
            const char* valStr = eq + 1;

            // Batterie-Keys direkt auswerten (auch wenn kein Messwert in ECO_SENSORS existiert)
            if (isEcowittBatteryKey(keyStr))
            {
                char* endPtr = nullptr;
                float bVal = strtof(valStr, &endPtr);
                if (endPtr != valStr)
                    handleBatteryKey(gwIdx, keyStr, bVal);

                cursor = (amp != nullptr) ? (amp + 1) : nullptr;
                continue;
            }

            int sIdx = findSensorIndex(keyStr);
            if (sIdx >= 0)
            {

                const EcoSensorEntry& entry = ECO_SENSORS[sIdx];
                if (entry.deviceIdx >= 0 && entry.deviceIdx < ECO_DEVICE_COUNT)
                {
                    markDeviceSeen(gwIdx, static_cast<uint16_t>(entry.deviceIdx), nowMs);                    
                    gwState.devices[entry.deviceIdx].lastSeenMs = nowMs;
                    gwState.devices[entry.deviceIdx].hasSeen    = true;
                }
                for (uint16_t dIdx = 0; dIdx < ECO_DEVICE_COUNT; dIdx++)
                {
                    if (ECO_DEVICES[dIdx].watchKey[0] != '\0' && strcmp(ECO_DEVICES[dIdx].watchKey, keyStr) == 0)
                    {
                        gwState.devices[dIdx].lastSeenMs = nowMs;
                        gwState.devices[dIdx].hasSeen    = true;
                        markDeviceSeen(gwIdx, dIdx, nowMs);
                    }
                }

                uint8_t grpMode = knx.paramByte(getSlotGatewayBaseOffset(entry.slotIdx, gwIdx) + entry.groupEnableOffset);
                if (grpMode != 0)
                {
                    bool muteKnx = (grpMode == 2);
                    const EcoSensorConfig* cfg = getSensorConfig(entry.slotIdx, gwIdx, entry);

                    if (strcmp(entry.key, "lightning_time") == 0)
                    {
                        uint32_t unixTs = strtoul(valStr, nullptr, 10);
                        if (unixTs > 0 && cfg != nullptr && cfg->sendMode != 0)
                        {
                            EcoSensorState& sState = gwState.sensors[sIdx];
                            float tsFloat = static_cast<float>(unixTs);
                            bool isNewBlitz = (!sState.hasValue || sState.lastSentValue != tsFloat);

                            sState.currentValue = tsFloat;
                            sState.lastRxMs     = nowMs;
                            sState.hasValue     = true;

                            if (isNewBlitz)
                            {
                                time_t ts = static_cast<time_t>(unixTs);
                                struct tm timeinfo;
                                localtime_r(&ts, &timeinfo);

                                const EcoSlotInfo& sInfo = slots[entry.slotIdx];
                                uint16_t koNum = sInfo.koOffset + (gwIdx * sInfo.kosPerGw) + entry.relBaseKo;
                                GroupObject& ko = knx.getGroupObject(koNum);

                                if (cfg->sendMode == 4 || muteKnx)
                                    ko.valueNoSend(timeinfo, DPT_DateTime);
                                else
                                    EcowittKnxQueue::enqueueDateTime(koNum, timeinfo, ECO_PRIO_NORMAL);
                                    //ko.value(timeinfo, DPT_DateTime);

                                sState.lastSentValue = tsFloat;
                                sState.lastSentMs    = nowMs;
                                sState.hasSent       = true;
                            }
                        }
                    }
                    else if (cfg != nullptr)
                    {
                        char* endPtr = nullptr;
                        float rawVal = strtof(valStr, &endPtr);
                        if (endPtr != valStr)
                        {
                            float metricVal = EcowittConverter::convertToMetric(entry.key, rawVal);
                            EcowittEvaluator::processValue(gwIdx, entry, *cfg, gwState.sensors[sIdx], metricVal, nowMs, muteKnx);

                            if (strcmp(entry.key, "solarradiation") == 0 && isLuxEnabled(entry.slotIdx, gwIdx))
                            {
                                uint16_t luxIdx = static_cast<uint16_t>(sIdx + 1);
                                if (luxIdx < ECO_SENSOR_COUNT && ECO_SENSORS[luxIdx].isLuxVirtual)
                                {
                                    const EcoSensorEntry& luxEntry = ECO_SENSORS[luxIdx];
                                    const EcoSensorConfig* luxCfg = getSensorConfig(luxEntry.slotIdx, gwIdx, luxEntry);
                                    if (luxCfg != nullptr)
                                    {
                                        float luxVal = EcowittConverter::calcLuxFromSolar(metricVal, getLuxFactor(luxEntry.slotIdx, gwIdx));
                                        EcowittEvaluator::processValue(gwIdx, luxEntry, *luxCfg, gwState.sensors[luxIdx], luxVal, nowMs, muteKnx);
                                    }
                                }
                            }

                            // Virtuelle LDS01-Volumensensoren (lds_vol_ch1..4 = depth_ch * m3_per_m)
                            if (strncmp(entry.key, "depth_ch", 8) == 0)
                            {
                                uint8_t ch = static_cast<uint8_t>(entry.key[8] - '0');
                                if (ch >= 1 && ch <= 4 && ECO_LDS_VOL_PARAMS[ch - 1].enableOff != 0)
                                {
                                    uint32_t ldsGwBase = getSlotGatewayBaseOffset(ECO_LDS_SLOT_IDX, gwIdx);
                                    if (knx.paramBit(ldsGwBase + ECO_LDS_VOL_PARAMS[ch - 1].enableOff, 0))
                                    {
                                        uint16_t volIdx = static_cast<uint16_t>(sIdx + 1);
                                        if (volIdx < ECO_SENSOR_COUNT && strncmp(ECO_SENSORS[volIdx].key, "lds_vol_ch", 10) == 0)
                                        {
                                            float factorM3PerM = knx.paramFloat(ldsGwBase + ECO_LDS_VOL_PARAMS[ch - 1].factorOff, Float_Enc_IEEE754Single);
                                            const EcoSensorEntry& vEntry = ECO_SENSORS[volIdx];
                                            const EcoSensorConfig* vCfg  = getSensorConfig(vEntry.slotIdx, gwIdx, vEntry);
                                            if (factorM3PerM > 0.0f && vCfg != nullptr)
                                            {
                                                float volM3 = metricVal * factorM3PerM;
                                                EcowittEvaluator::processValue(gwIdx, vEntry, *vCfg, gwState.sensors[volIdx], volM3, nowMs, muteKnx);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        cursor = (amp != nullptr) ? (amp + 1) : nullptr;
    }

    // Aktivierte Klimapaare berechnen
    for (uint16_t c = 0; c < ECO_CLIMATE_COUNT; c++)
    {
        const EcoClimatePair& pair = ECO_CLIMATE_PAIRS[c];
        if (!isClimatePairEnabled(pair.slotIdx, gwIdx, pair.enableOffset))
            continue;

        int tIdx = findSensorIndex(pair.tempKey);
        int hIdx = findSensorIndex(pair.humKey);
        if (tIdx >= 0 && hIdx >= 0 && gwState.sensors[tIdx].hasValue && gwState.sensors[hIdx].hasValue)
        {
            float dewC = 0.0f, absHum = 0.0f, vpdHpa = 0.0f;
            EcowittConverter::calcClimateValues(gwState.sensors[tIdx].currentValue,
                                                gwState.sensors[hIdx].currentValue,
                                                dewC, absHum, vpdHpa);

            const float virtVals[3] = {dewC, absHum, vpdHpa};
            for (uint8_t v = 0; v < 3; v++)
            {
                uint16_t vIdx = static_cast<uint16_t>(hIdx + 1 + v);
                if (vIdx < ECO_SENSOR_COUNT && ECO_SENSORS[vIdx].isVirtual && !ECO_SENSORS[vIdx].isLuxVirtual)
                {
                    const EcoSensorEntry& vEntry = ECO_SENSORS[vIdx];
                    uint8_t grpMode = knx.paramByte(getSlotGatewayBaseOffset(vEntry.slotIdx, gwIdx) + vEntry.groupEnableOffset);
                    if (grpMode == 0)
                        continue;

                    const EcoSensorConfig* vCfg = getSensorConfig(vEntry.slotIdx, gwIdx, vEntry);
                    if (vCfg != nullptr)
                    {
                        EcowittEvaluator::processValue(gwIdx, vEntry, *vCfg, gwState.sensors[vIdx], virtVals[v], nowMs, (grpMode == 2));
                    }
                }
            }
        }
    }
}

void EcowittBridgeModule::processInputKo(GroupObject& ko)
{
    if (_activeGateways == 0 || _gateways == nullptr)
        return;
    uint16_t asap = ko.asap();
    const EcoSlotInfo* slots = getEcoSlots();
    for (uint8_t sSlot = 0; sSlot < ECO_SLOT_COUNT; sSlot++)
    {
        const EcoSlotInfo& info = slots[sSlot];
        uint16_t maxKo = info.koOffset + (_activeGateways * info.kosPerGw);
        if (asap < info.koOffset + 1 || asap > maxKo)
            continue;
        uint16_t relGlobal = asap - info.koOffset;
        uint8_t  gwIdx     = (relGlobal - 0) / info.kosPerGw;
        uint16_t gwRelKo   = ((relGlobal - 0) % info.kosPerGw) + 0;
        for (uint16_t i = 0; i < ECO_SENSOR_COUNT; i++)
        {
            const EcoSensorEntry& entry = ECO_SENSORS[i];
            if (entry.slotIdx != sSlot)
                continue;

            uint16_t base = entry.relBaseKo;
            if (gwRelKo >= base && gwRelKo < base + 11)
            {
                uint8_t sensorSub = gwRelKo - base;
                if (sensorSub != 3 && sensorSub != 4 && (sensorSub < 7 || sensorSub > 10))
                    return;

                uint8_t grpMode = knx.paramByte(getSlotGatewayBaseOffset(sSlot, gwIdx) + entry.groupEnableOffset);
                if (grpMode == 0)
                    return;

                const EcoSensorConfig* cfg = getSensorConfig(sSlot, gwIdx, entry);
                if (cfg == nullptr || cfg->funcMode == 0)
                    return;

                bool muteKnx = (grpMode == 2);
                EcoSensorState& sState = _gateways[gwIdx].sensors[i];

                if (sensorSub >= 7 && sensorSub <= 10)
                {
                    EcowittEvaluator::handleParamKo(gwIdx, entry, *cfg, sState, sensorSub, ko, millis(), muteKnx);
                }
                else if (cfg->funcMode == 2 && sensorSub == 3)
                {
                    EcowittEvaluator::handleLockKo(sSlot, gwIdx, entry.relBaseKo + KO_MIN_ALM,
                                                   cfg->sw1, getEffSw1Thr(*cfg, sState),
                                                   cfg->sw1Lock, sState.sw1State,
                                                   sState.currentValue, sState.hasValue,
                                                   (cfg->sw1Lock.lockMode == 2), ko, muteKnx);
                }
                else if (cfg->funcMode == 2 && sensorSub == 4)
                {
                    EcowittEvaluator::handleLockKo(sSlot, gwIdx, entry.relBaseKo + KO_MAX_ALM,
                                                   cfg->sw2, getEffSw2Thr(*cfg, sState),
                                                   cfg->sw2Lock, sState.sw2State,
                                                   sState.currentValue, sState.hasValue,
                                                   (cfg->sw2Lock.lockMode == 2), ko, muteKnx);
                }
                return;
            }
        }
    }
}

bool EcowittBridgeModule::isWindFastPollEnabled(uint8_t gwIdx) const
{
    return knx.paramByte(getSlotGatewayBaseOffset(0, gwIdx) + 104) != 0;
}

uint8_t EcowittBridgeModule::getWindFastPollSec(uint8_t gwIdx) const
{
    uint8_t s = knx.paramByte(getSlotGatewayBaseOffset(0, gwIdx) + 105);
    return (s >= 2 && s <= 15) ? s : 4;
}

void EcowittBridgeModule::enqueueWindPoll(uint8_t gwIdx)
{
    if (_fwdQueue == nullptr)
        return;

    EcoForwardJob job{};
    job.gwIdx      = gwIdx;
    job.isWindPoll = true;
    xQueueSend(_fwdQueue, &job, 0);
}

static bool parseWindItemFromLiveJson(const char* json, const char* idHex, float& outVal, char* outUnit, size_t unitLen)
{
    char idPat[16];
    snprintf(idPat, sizeof(idPat), "\"id\":\"%s\"", idHex);
    const char* pId = strstr(json, idPat);
    if (pId == nullptr)
        return false;

    const char* objStart = pId;
    while (objStart > json && *objStart != '{')
        objStart--;
    const char* objEnd = strchr(pId, '}');
    if (objEnd == nullptr)
        return false;

    const char* pVal = strstr(objStart, "\"val\":");
    if (pVal == nullptr || pVal > objEnd)
        return false;
    pVal += 6;
    while (pVal < objEnd && (*pVal == ' ' || *pVal == '"'))
        pVal++;

    char* endPtr = nullptr;
    float v = strtof(pVal, &endPtr);
    if (endPtr == pVal)
        return false;
    outVal = v;

    outUnit[0] = '\0';
    const char* pUnit = strstr(objStart, "\"unit\":");
    if (pUnit != nullptr && pUnit < objEnd)
    {
        pUnit += 7;
        while (pUnit < objEnd && *pUnit != '"')
            pUnit++;
        if (pUnit < objEnd && *pUnit == '"')
        {
            pUnit++;
            size_t i = 0;
            while (pUnit < objEnd && *pUnit != '"' && i + 1 < unitLen)
                outUnit[i++] = *pUnit++;
            outUnit[i] = '\0';
        }
    }
    return true;
}

static float convertLiveWindToMs(float val, const char* unit)
{
    if (strcmp(unit, "km/h") == 0)  return val / 3.6f;
    if (strcmp(unit, "mph") == 0)   return val * 0.44704f;
    if (strcmp(unit, "knots") == 0) return val * 0.514444f;
    if (strcmp(unit, "ft/s") == 0)  return val * 0.3048f;
    return val; // bereits m/s
}

void EcowittBridgeModule::pollGatewayWindLiveData(uint8_t gwIdx)
{
    if (_gateways == nullptr || gwIdx >= _activeGateways)
        return;

    EcoGatewayState& gwState = _gateways[gwIdx];
    IPAddress ip = gwState.lastKnownIp;
    if (ip[0] == 0)
        return;

    char url[64];
    snprintf(url, sizeof(url), "http://%u.%u.%u.%u/get_livedata_info", ip[0], ip[1], ip[2], ip[3]);

    HTTPClient http;
    http.setConnectTimeout(1000);
    http.setTimeout(1000);

    if (!http.begin(url))
        return;

    int code = http.GET();
    if (code != 200)
    {
        http.end();
        return;
    }

    String payload = http.getString();
    http.end();

    const char* json = payload.c_str();
    uint32_t nowMs = millis();

    // Ecowitt Live-Data IDs: 0x0A=winddir, 0x0B=windspeed, 0x0C=windgust, 0x19=maxdailygust
    struct WindMap { const char* idHex; const char* key; bool isAngle; };
    static constexpr WindMap kWindItems[] = {
        {"0x0A", "winddir",      true},
        {"0x0B", "windspeedmph", false},
        {"0x0C", "windgustmph",  false},
        {"0x19", "maxdailygust", false},
    };

    for (const auto& wm : kWindItems)
    {
        float rawVal = 0.0f;
        char unitStr[16] = {0};
        if (!parseWindItemFromLiveJson(json, wm.idHex, rawVal, unitStr, sizeof(unitStr)))
            continue;

        int sIdx = findSensorIndex(wm.key);
        if (sIdx < 0)
            continue;

        const EcoSensorEntry& entry = ECO_SENSORS[sIdx];
        uint8_t grpMode = knx.paramByte(getSlotGatewayBaseOffset(entry.slotIdx, gwIdx) + entry.groupEnableOffset);
        if (grpMode == 0)
            continue;

        const EcoSensorConfig* cfg = getSensorConfig(entry.slotIdx, gwIdx, entry);
        if (cfg == nullptr)
            continue;

        float metricVal = wm.isAngle ? rawVal : convertLiveWindToMs(rawVal, unitStr);
        EcowittEvaluator::processValue(gwIdx, entry, *cfg, gwState.sensors[sIdx], metricVal, nowMs, (grpMode == 2));
    }
}

void EcowittBridgeModule::clearAllPasskeys()
{
    if (_gateways == nullptr || _activeGateways == 0)
        return;

    for (uint8_t gw = 0; gw < _activeGateways; gw++)
    {
        _gateways[gw].boundPasskey[0] = '\0';
        _gateways[gw].conflictUntilMs = 0;
    }
    logInfoP("Alle gespeicherten Gateway-PASSKEYs wurden zurückgesetzt.");
}

void EcowittBridgeModule::showInformations()
{
    if (_activeGateways == 0)
    {
        logInfoP("Deaktiviert (0 Gateways)");
        return;
    }
    logInfoP("HTTP-Port: %u", _httpPort);
    for (uint8_t gw = 0; gw < _activeGateways; gw++)
    {
        logInfoP("GW%u: %s | IP: %s | Forward: %s",
                gw + 1,
                isGatewayOnline(gw) ? "ONLINE" : "OFFLINE/WARTEND",
                _gateways[gw].lastKnownIp.toString().c_str(),
                isForwardEnabled(gw) ? getForwardUrl(gw) : "Aus");
    }
}

void EcowittBridgeModule::showHelp()
{
    openknx.console.printHelpLine("eco", "Status der EcowittBridge und KNX-Sendewarteschlange anzeigen");
    openknx.console.printHelpLine("eco gw <1..4>", "Details und Batterie-Status eines Gateways anzeigen");
    openknx.console.printHelpLine("eco sensors <1..4>", "Empfangene Live-Messwerte eines Gateways auflisten");
    openknx.console.printHelpLine("eco batt", "Alle schwachen Batterien / Goldcaps anzeigen");
}

bool EcowittBridgeModule::processCommand(const std::string cmd, bool diagnoseKo)
{
    if (cmd.rfind("eco", 0) != 0)
        return false;

    std::string arg = (cmd.length() > 3) ? cmd.substr(3) : "";
    while (!arg.empty() && arg[0] == ' ')
        arg.erase(0, 1);

    // 1. "eco" oder "eco status"
    if (arg.empty() || arg == "status")
    {
        uint32_t nowMs = millis();
        logInfoP("=== EcowittBridge Diagnose ===");
        logInfoP("HTTP-Server: %s (Port %u) | Aktive Gateways: %u/%u",
                 _serverStarted ? "AKTIV" : "WARTEND", _httpPort, _activeGateways, ECO_MAX_GATEWAYS);
        logInfoP("Startverzögerung: %s | KNX-Queue High: %u | Normal: %u | Verworfen: %lu",
                 EcowittKnxQueue::isStartupHoldActive(nowMs) ? "WARTET" : "FREI",
                 EcowittKnxQueue::getHighQueueCount(),
                 EcowittKnxQueue::getNormalQueueCount(),
                 static_cast<unsigned long>(EcowittKnxQueue::getDroppedCount()));
        logInfoP("Freier ESP32 Heap: %lu Bytes", static_cast<unsigned long>(ESP.getFreeHeap()));

        for (uint8_t gw = 0; gw < _activeGateways; gw++)
        {
            const EcoGatewayState& st = _gateways[gw];
            uint32_t ageSec = st.everReceived ? ((nowMs - st.lastPacketMs) / 1000UL) : 0;
            logInfoP("  GW%u: (PASSKEY: %s) | %s | IP: %s | Letztes Paket: %s (%lus) | Schwache Batt: %u",
                     gw + 1,
                     st.boundPasskey[0] ? st.boundPasskey : "UNBOUND",
                     isGatewayOnline(gw) ? "ONLINE" : "OFFLINE",
                     st.lastKnownIp.toString().c_str(),
                     st.everReceived ? "Ja" : "Nein",
                     static_cast<unsigned long>(ageSec),
                     st.lowBattCount);
        }
        return true;
    }

    // 2. "eco batt"
    if (arg == "batt")
    {
        if (_activeGateways == 0 || _gateways == nullptr)
        {
            logInfoP("Keine aktiven Gateways.");
            return true;
        }
        bool any = false;
        for (uint8_t gw = 0; gw < _activeGateways; gw++)
        {
            const EcoGatewayState& st = _gateways[gw];
            if (st.lowBattCount > 0)
            {
                any = true;
                for (uint8_t k = 0; k < st.lowBattCount; k++)
                    logWarningP("GW%u Batterie schwach: %s", gw + 1, st.lowBattKeys[k]);
            }
        }
        if (!any)
            logInfoP("Alle gemeldeten Batterien & Goldcaps sind OK.");
        return true;
    }

    // 3. "eco gw <1..4>"
    if (arg.rfind("gw ", 0) == 0 && arg.length() >= 4)
    {
        int gwNum = atoi(arg.substr(3).c_str());
        if (gwNum < 1 || gwNum > _activeGateways || _gateways == nullptr)
        {
            logWarningP("Ungültiges Gateway (aktiv: 1..%u)", _activeGateways);
            return true;
        }
        uint8_t gw = static_cast<uint8_t>(gwNum - 1);
        const EcoGatewayState& st = _gateways[gw];
        uint32_t ageSec = st.everReceived ? ((millis() - st.lastPacketMs) / 1000UL) : 0;

        logInfoP("=== Gateway %u Details ===", gwNum);
        logInfoP("Status: %s | IP: %s | Watchdog: %u s",
                 isGatewayOnline(gw) ? "ONLINE" : "OFFLINE",
                 st.lastKnownIp.toString().c_str(),
                 getGatewayWatchdogSec(gw));
        logInfoP("Letzter Push: %s (vor %lu s)", st.everReceived ? "Empfangen" : "Noch keiner", static_cast<unsigned long>(ageSec));
        logInfoP("Forwarding: %s (%s)",
                 isForwardEnabled(gw) ? "Aktiv" : "Aus",
                 isForwardEnabled(gw) ? getForwardUrl(gw) : "-");
        return true;
    }

    // 4. "eco sensors <1..4>"
    if (arg.rfind("sensors ", 0) == 0 && arg.length() >= 9)
    {
        int gwNum = atoi(arg.substr(8).c_str());
        if (gwNum < 1 || gwNum > _activeGateways || _gateways == nullptr)
        {
            logWarningP("Ungültiges Gateway (aktiv: 1..%u)", _activeGateways);
            return true;
        }
        uint8_t gw = static_cast<uint8_t>(gwNum - 1);
        const EcoGatewayState& st = _gateways[gw];
        uint32_t nowMs = millis();
        uint16_t activeCount = 0;

        logInfoP("=== Gateway %u Empfangene Sensoren ===", gwNum);
        for (uint16_t i = 0; i < ECO_SENSOR_COUNT; i++)
        {
            const EcoSensorState& sSt = st.sensors[i];
            if (!sSt.hasValue)
                continue;

            activeCount++;
            const EcoSensorEntry& entry = ECO_SENSORS[i];
            uint32_t ageSec = (nowMs - sSt.lastRxMs) / 1000UL;
            logInfoP("  %-18s = %8.2f (vor %lus)%s",
                     entry.key,
                     sSt.currentValue,
                     static_cast<unsigned long>(ageSec),
                     (sSt.overrides != nullptr) ? " [Bus-Vorgabe]" : "");
        }
        if (activeCount == 0)
            logInfoP("  Noch keine Sensordaten für GW%u empfangen.", gwNum);
        return true;
    }

    logWarningP("Unbekannter Befehl. Nutze: eco | eco gw <1..4> | eco sensors <1..4> | eco batt");
    return true;
}

// Rückgabe: 0 = keine aktiv, 1 = alle OK (Grün), 2 = teilweise gestört (Gelb), 3 = alle gestört (Rot), 4 = PASSKEY-Konflikt (Blinken)
uint8_t EcowittBridgeModule::getWeatherLedState() const
{
    if (!_gateways || _activeGateways == 0)
        return 0;

    uint32_t nowMs = millis();
    uint8_t onlineCnt = 0;
    bool hasConflict = false;

    for (uint8_t gw = 0; gw < _activeGateways; gw++)
    {
        if (_gateways[gw].conflictUntilMs != 0 && static_cast<int32_t>(_gateways[gw].conflictUntilMs - nowMs) > 0)
            hasConflict = true;

        if (isGatewayOnline(gw))
            onlineCnt++;
    }

    if (hasConflict)                  return 4; // PASSKEY-Konflikt -> Blinken (mind. 60s)
    if (onlineCnt == _activeGateways) return 1; // Alle OK -> Grün
    if (onlineCnt == 0)               return 3; // Alle gestört -> Rot
    return 2;                                   // Teilweise gestört -> Gelb
}
