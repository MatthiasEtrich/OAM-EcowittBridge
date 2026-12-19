#pragma once
#include <OpenKNX.h>
#include <HTTPClient.h>
#include <WiFiClient.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/task.h>
#include "EcowittIoTTypes.h"

class EcowittIoTModule : public OpenKNX::Module
{
  public:
    const std::string name() override;
    const std::string version() override;

    void setup(bool configured) override;
    void loop(bool configured) override;
    void showInformations() override;
    void processInputKo(GroupObject& ko) override;
    void showHelp() override;
    bool processCommand(const std::string cmd, bool diagnoseKo) override;
    
    // Rückgabe: 0 = keine aktiv, 1 = alle OK (Grün), 2 = teilweise gestört (Gelb), 3 = alle gestört (Rot)
    uint8_t getIoTLedState() const;

  private:
    enum IotCmdType : uint8_t
    {
        IOT_CMD_QUICK_RUN  = 1,
        IOT_CMD_QUICK_STOP = 2,
        IOT_CMD_POLL_GW    = 3,
        IOT_CMD_SCAN_GW    = 4
    };

    struct IotCommandJob
    {
        IotCmdType type;
        uint8_t    gwIdx;      // 0..7
        uint8_t    devIdx;     // 0..15
        uint32_t   deviceId;
        uint8_t    model;      // 1=WFC01, 2=AC1100, 3=WFC02
        uint8_t    alwaysOn;   // 1=dauerhaft, 0=begrenzt
        uint8_t    valType;    // 0=none, 1=sekunden, 2=liter
        uint32_t   val;        // Sekunden oder Liter
        uint8_t    valPer;     // WFC02 Öffnungsgrad 0..100%
    };

    bool            _configured     = false;
    uint8_t         _activeGateways = 0;
    EcoIotGwRuntime* _gateways      = nullptr;

    QueueHandle_t   _cmdQueue       = nullptr;
    TaskHandle_t    _workerTask     = nullptr;

    // ETS-Parameter-Zugriffe (Slot 85 / ECO85)
    uint32_t getGlobalBaseOffset() const;
    uint32_t getGwBaseOffset(uint8_t gwIdx) const;
    uint8_t  getConfiguredNumGateways() const;
    uint16_t getPollIntervalSec() const;
    uint16_t getFastPollIntervalSec() const;
    uint16_t getHttpTimeoutMs() const;
    uint8_t  getBattThreshold() const;
    const EcoIotGwConfig*     getGwConfig(uint8_t gwIdx) const;
    const EcoIotDeviceConfig* getDevConfig(uint8_t gwIdx, uint8_t devIdx) const;

    // IP-Auflösung & KO-Berechnung
    IPAddress resolveGatewayIp(uint8_t gwIdx) const;
    uint16_t  getGwKoNum(uint8_t gwIdx, uint8_t relKo) const;
    uint16_t  getDevKoNum(uint8_t gwIdx, uint8_t devIdx, uint8_t subKo) const;
    void      updateGwIpKo(uint8_t gwIdx);

    // Steuerungs-Logik & Core-0-Worker
    void        enqueueDeviceStart(uint8_t gwIdx, uint8_t devIdx);
    void        enqueueDeviceStop(uint8_t gwIdx, uint8_t devIdx);
    void        enqueueGatewayStopAll(uint8_t gwIdx);
    void        enqueueGatewayPoll(uint8_t gwIdx, bool isScan = false);
    bool        anyTimerActive() const;

    void        startWorker();
    static void workerTask(void* param);
    void        executeCommandJob(const IotCommandJob& job, char* buf, size_t bufSize);
    void        pollGatewayDevices(uint8_t gwIdx, char* buf, size_t bufSize);
    void        scanGatewayDevices(uint8_t gwIdx, char* buf, size_t bufSize);
    void        parseDeviceResponseObject(uint8_t gwIdx, const char* objStart, const char* objEnd, uint32_t nowMs);
    void        syncDeviceKnx(uint8_t gwIdx, uint8_t devIdx, uint32_t nowMs, bool forceMeas);
    void        syncGatewayAlarmKnx(uint8_t gwIdx);

    void initDeviceParamKos(uint8_t gwIdx, uint8_t devIdx);
};

extern EcowittIoTModule openknxEcowittIoTModule;
