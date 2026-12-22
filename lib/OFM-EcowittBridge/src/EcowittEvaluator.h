#pragma once
#include <Arduino.h>
#include <OpenKNX.h>
#include "EcowittTypes.h"

class EcowittEvaluator
{
  public:
    // Verarbeitet einen neu eingetroffenen (oder berechneten) Messwert für einen Sensor
    static void processValue(uint8_t gwIdx,
                             const EcoSensorEntry& entry,
                             const EcoSensorConfig& cfg,
                             EcoSensorState& state,
                             float value,
                             uint32_t nowMs, 
                             bool muteKnx);

    // Zyklische Prüfung im loop() für zyklisches Senden und Sensor-Ausfall-Timeouts
    static void processLoop(uint8_t gwIdx,
                            const EcoSensorEntry& entry,
                            const EcoSensorConfig& cfg,
                            EcoSensorState& state,
                            uint32_t nowMs, 
                            bool muteKnx);
    // Verarbeitet eingehende Sperr- (1-Bit) oder Zwangsführungs-Telegramme (2-Bit)
    static void handleLockKo(uint8_t slotIdx, 
                            uint8_t gwIdx, 
                            uint16_t outRelKo,
                            const EcoThresholdConfig& swCfg, 
                            float effThr,
                            const EcoLockConfig& lockCfg,
                            EcoThresholdState& swState, 
                            float currentValue, 
                            bool hasValue,
                            bool isForceKo, 
                            GroupObject& inKo, 
                            bool muteKnx);

                            // Befüllt aktivierte Vorgabe-KOs (+9..+12) beim Start mit den ETS-Parametern (ohne Bus-Telegramm)
    static void initParamKos(uint8_t gwIdx,
                             const EcoSensorEntry& entry,
                             const EcoSensorConfig& cfg);

    // Verarbeitet eingehende Vorgabe-Werte vom Bus (+9=Min/SW1, +10=Max/SW2, +11=RateThr, +12=RateWin)
    static void handleParamKo(uint8_t gwIdx,
                              const EcoSensorEntry& entry,
                              const EcoSensorConfig& cfg,
                              EcoSensorState& state,
                              uint8_t sensorSub,
                              GroupObject& inKo,
                              uint32_t nowMs,
                              bool muteKnx);
    static uint16_t getKoNumber(uint8_t slotIdx, 
                                uint8_t gwIdx, 
                                uint16_t relBaseKo, 
                                uint8_t koOffset);

  private:
    static void sendValueToKnx(uint16_t koNum, 
                               EcoDptType dptType, 
                               float value);
    static void sendAlarmToKnx(uint16_t koNum, 
                               bool active);
    static void updateValueNoSend(uint16_t koNum, 
                                  EcoDptType dptType, 
                                  float value);

    static void evaluateMinMax(uint8_t gwIdx,
                               const EcoSensorEntry& entry,
                               const EcoSensorConfig& cfg,
                               EcoSensorState& state,
                               float value, 
                               bool muteKnx);

    static void evaluateRate(uint8_t gwIdx,
                             const EcoSensorEntry& entry,
                             const EcoSensorConfig& cfg,
                             EcoSensorState& state,
                             float value,
                             uint32_t nowMs, 
                             bool muteKnx);

    static void evaluateThreshold(uint8_t slotIdx, 
                                 uint8_t gwIdx, 
                                 uint16_t relKo,
                                 const EcoThresholdConfig& swCfg, 
                                 float effThr,
                                 EcoThresholdState& swState,
                                 float value, 
                                 bool hasValue, 
                                 uint32_t nowMs, 
                                 bool muteKnx);

    static void evaluateStats(const EcoSensorEntry& entry,
                              uint8_t gwIdx,
                              const EcoSensorConfig& cfg,
                              EcoSensorState& state,
                              float value,
                              bool hasNewSample,
                              uint32_t nowMs,
                              bool muteKnx);

};
