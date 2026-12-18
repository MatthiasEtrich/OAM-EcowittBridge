// EcowittKnxQueue.h
#pragma once
#include <OpenKNX.h>
#include "EcowittBridge_Mapping.h"

enum EcoSendPrio : uint8_t
{
    ECO_PRIO_HIGH   = 0, // Alarme, Schwellwerte, Watchdog, Batterie
    ECO_PRIO_NORMAL = 1  // Messwerte, EMA, Zeit-Durchschnitt
};

class EcowittKnxQueue
{
  public:
    static void init(uint32_t startupDelayMs, uint8_t maxTelegramsPerSec);
    static void loop(uint32_t nowMs);

    static void enqueueFloat(uint16_t koNum, EcoDptType dptType, float value, EcoSendPrio prio);
    static void enqueueBool(uint16_t koNum, bool value, EcoSendPrio prio);
    static void enqueueString14(uint16_t koNum, const char* text, EcoSendPrio prio);
    static void enqueueDateTime(uint16_t koNum, const struct tm& timeinfo, EcoSendPrio prio);

    // Für Etappe 5 (Diagnose)
    static uint16_t getHighQueueCount();
    static uint16_t getNormalQueueCount();
    static uint32_t getDroppedCount();
    static bool     isStartupHoldActive(uint32_t nowMs);
};
