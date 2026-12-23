#pragma once
#include <OpenKNX.h>
#include <WebServer.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/task.h>
#include "EcowittTypes.h"

class EcowittBridgeModule : public OpenKNX::Module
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

    // Schnittstelle für das kommende OFM-EcowittIoTModul
    IPAddress getGatewayIp(uint8_t gwIdx) const;
    bool      isGatewayOnline(uint8_t gwIdx) const;

    // Rückgabe: 0 = keine aktiv, 1 = alle OK (Grün), 2 = teilweise gestört (Gelb), 3 = alle gestört (Rot)
    uint8_t getWeatherLedState() const;
    void clearAllPasskeys();

  private:
    struct EcoForwardJob
    {
        uint8_t  gwIdx;
        uint16_t timeoutMs;
        char     url[65];
        char*    body;
        size_t   bodyLen;
        bool isWindPoll = false;
    };

    WebServer*      _server         = nullptr;
    bool            _serverStarted  = false;
    uint8_t         _activeGateways = 0;
    uint16_t        _httpPort       = 8080;
    EcoGatewayState* _gateways      = nullptr;

    QueueHandle_t   _fwdQueue       = nullptr;
    TaskHandle_t    _fwdTask        = nullptr;

    // Speicherzugriff auf ETS-Parameter über Slots (ECO80, ECO81, ...)
    uint32_t getPrimaryBaseOffset() const;
    uint32_t getSlotGatewayBaseOffset(uint8_t slotIdx, uint8_t gwIdx) const;
    uint16_t getHttpPort() const;
    uint16_t getGatewayWatchdogSec(uint8_t gwIdx) const;
    bool     isForwardEnabled(uint8_t gwIdx) const;
    const char* getForwardUrl(uint8_t gwIdx) const;
    uint16_t getForwardTimeoutMs(uint8_t gwIdx) const;
    bool     isClimatePairEnabled(uint8_t slotIdx, uint8_t gwIdx, uint16_t relEnableOffset) const;
    bool     isLuxEnabled(uint8_t slotIdx, uint8_t gwIdx) const;
    float    getLuxFactor(uint8_t slotIdx, uint8_t gwIdx) const;
    const EcoSensorConfig* getSensorConfig(uint8_t slotIdx, uint8_t gwIdx, const EcoSensorEntry& entry) const;

    // HTTP-Handling, Non-Blocking Forwarding & In-Place-Parser
    void        startHttpServer();
    void        startForwardWorker();
    static void forwardWorkerTask(void* param);
    void        handleGatewayPost(uint8_t gwIdx);
    void        forwardPayload(uint8_t gwIdx, const String& rawBody);
    void        parseAndDispatchPayload(uint8_t gwIdx, const String& body, uint32_t nowMs);
    int         findSensorIndex(const char* key) const;
    void        markDeviceSeen(uint8_t gwIdx, uint16_t dIdx, uint32_t nowMs);
    void        handleBatteryKey(uint8_t gwIdx, const char* keyStr, float bVal);
    bool        isEcowittBatteryKey(const char* key);
    bool        evaluateBatteryLow(const char* key, float val);

    // Fast-Polling fuer Winddaten
    bool    isWindFastPollEnabled(uint8_t gwIdx) const;
    uint8_t getWindFastPollSec(uint8_t gwIdx) const;
    void    enqueueWindPoll(uint8_t gwIdx);
    void    pollGatewayWindLiveData(uint8_t gwIdx);

};

extern EcowittBridgeModule openknxEcowittBridgeModule;
