#pragma once
#include <stdint.h>
#include <IPAddress.h>
#include "EcowittBridge_Mapping.h"

// Exaktes 1:1 Memory-Layout der 33 Parameter-Bytes pro Sensor-Datenpunkt
// (muss exakt den Offsets +0 .. +32 aus generate_ecowitt_bridge.py entsprechen)
#pragma pack(push, 1)
struct EcoThresholdConfig
{
    uint8_t  enabled;       // +0: 0=Aus, 1=Aktiv
    float    threshold;     // +1: Schwellwert
    float    hysteresis;    // +5: Hysterese
    uint8_t  direction;     // +9: 0=(>=Thr -> 1, <=Thr-Hyst -> 0), 1=(<=Thr -> 1, >=Thr+Hyst -> 0)
    uint16_t delayOnSec;    // +10: Einschaltverzögerung (s)
    uint16_t delayOffSec;   // +12: Ausschaltverzögerung (s)
    uint16_t cycleSec;      // +14: Zyklisch senden (s, 0=Aus)
};

struct EcoLockConfig
{
    uint8_t lockMode;     // +0: 0=Aus, 1=Sperre (1-Bit), 2=Zwangsführung (2-Bit)
    uint8_t onLockAct;    // +1: 0=Unverändert, 1=Aus(0), 2=Ein(1)
    uint8_t onUnlockAct;  // +2: 0=Aktuellen SW senden, 1=Unverändert, 2=Aus(0), 3=Ein(1)
};

struct EcoSensorConfig
{
    uint8_t            sendMode;          // +0
    uint32_t           cycleSec;          // +1..4
    float              absChange;          // +5..8
    uint8_t            relChange;          // +9
    uint8_t            almMode;           // +10
    float              minVal;            // +11..14
    float              maxVal;            // +15..18
    float              hystVal;              // +19..22
    uint8_t            rateMode;          // +23
    float              rateThr;           // +24..27
    uint16_t           rateWinMin;        // +28..29
    uint8_t            funcMode;          // +30
    EcoThresholdConfig sw1;               // +31..46 (16 Bytes)
    EcoThresholdConfig sw2;               // +47..62 (16 Bytes)
    EcoLockConfig      sw1Lock;            // +63 .. +65
    EcoLockConfig      sw2Lock;            // +66 .. +68
    uint8_t            emaEnabled;             // +69
    uint8_t            emaSamples;        // +70
    uint16_t           emaCycleSec;       // +71..72
    uint8_t            avgMode;           // +73
    uint16_t           avgWinMin;         // +74..75
    uint16_t           avgCycleSec;         // +76..77
    uint8_t            busParamMinEn;     // +78
    uint8_t            busParamMaxEn;     // +79
    uint8_t            busParamRateEn;    // +80
    uint8_t            busParamRWinEn;    // +81
    uint8_t            extUiEn;           // +82
    uint8_t            useMaster;         // +83
    uint8_t            ovrSend;           // +84
    uint8_t            ovrLogic;          // +85
    uint8_t            ovrStats;          // +86
};
#pragma pack(pop)

static_assert(sizeof(EcoSensorConfig) == 87, "EcoSensorConfig muss exakt 87 Bytes gross sein!");

#pragma pack(push, 1)
struct EcoDeviceConfig
{
    uint8_t  battEn;         // +0: Batterie-Überwachung aktiv
    uint16_t timeoutMin;     // +1..2: Sensor-Ausfall-Timeout (Minuten, 0=Aus)
    uint8_t  capVoltEn;      // +3: WS90 Goldcap-Spannung (V) senden
};
#pragma pack(pop)

static_assert(sizeof(EcoDeviceConfig) == 4, "EcoDeviceConfig muss exakt 4 Bytes gross sein!");

struct EcoDeviceState
{
    uint32_t lastSeenMs      = 0;
    bool     hasSeen         = false;
    bool     timeoutAlarm    = false;
    bool     lastSentTimeout = false;
    bool     hasSentTimeout  = false;

    bool     battLow         = false;
    bool     lastSentBatt    = false;
    bool     hasSentBatt     = false;

    float    capVolt         = 0.0f;
    float    lastSentCap     = -1.0f;
};
struct EcoRuntimeOverrides
{
    bool     hasMinOverride  = false;
    float    minOrSw1Val     = 0.0f;

    bool     hasMaxOverride  = false;
    float    maxOrSw2Val     = 0.0f;

    bool     hasRateOverride = false;
    float    rateThrVal      = 0.0f;

    bool     hasRWinOverride = false;
    uint16_t rateWinMinVal   = 60;
};

// Wird nur dann per new auf dem Heap angelegt, wenn EMA oder Zeit-Durchschnitt aktiv ist (0 Bytes für ungenutzte Sensoren!)
struct EcoSensorStatsState
{
    // EMA (Exponential Moving Average)
    bool     hasEma         = false;
    float    emaValue       = 0.0f;
    float    lastSentEma    = 0.0f;
    uint32_t lastEmaSentMs  = 0;

    // Zeitgewichteter Durchschnitt
    bool     hasAvg         = false;
    double   weightedSum    = 0.0;
    uint32_t totalDurMs     = 0;
    uint32_t lastSampleMs   = 0;
    uint32_t windowStartMs  = 0;
    float    lastSampleVal  = 0.0f;
    float    lastSentAvg    = 0.0f;
    uint32_t lastAvgSentMs  = 0;
};

struct EcoThresholdState
{
    bool     outputActive     = false;
    bool     hasSent          = false;
    bool     pendingActive    = false;
    bool     timerRunning     = false;
    bool     isLocked         = false; 
    uint8_t  forceState       = 0; // (0=Inaktiv, 2=Zwangs-Aus, 3=Zwangs-Ein)
    uint32_t timerStartMs     = 0;
    uint32_t lastSentMs       = 0;
};

// Kompaktes Ringpuffer-Sample für den Gradienten-Alarm (8 Samples pro Sensor)
struct EcoRateSample
{
    uint32_t timestampSec;
    float    value;
};

constexpr uint8_t ECO_RATE_HISTORY_LEN = 8;

// Laufzeit-Zustand eines einzelnen Sensor-Datenpunkts (pro Gateway)
struct EcoSensorState
{
    float    currentValue   = 0.0f;
    float    lastSentValue  = 0.0f;
    uint32_t lastRxMs       = 0;
    uint32_t lastSentMs     = 0;
    bool     hasValue       = false;
    bool     hasSent        = false;

    // Alarm-Zustände (für Hysterese & Flankenwechsel)
    bool     minAlarmActive  = false;
    bool     maxAlarmActive  = false;
    bool     rateAlarmActive = false;
    bool     timeoutActive   = false;

    // Verlauf für Gradienten-Berechnung
    EcoRateSample history[ECO_RATE_HISTORY_LEN];
    uint8_t       historyCount = 0;
    uint8_t       historyHead  = 0;
    EcoThresholdState sw1State;
    EcoThresholdState sw2State;    

    EcoSensorStatsState* stats = nullptr;
    bool battLow = false;
    bool battSent = false;
    EcoRuntimeOverrides* overrides = nullptr;
};

static inline float getEffMin(const EcoSensorConfig& cfg, const EcoSensorState& st)
{
    return (st.overrides && st.overrides->hasMinOverride) ? st.overrides->minOrSw1Val : cfg.minVal;
}
static inline float getEffMax(const EcoSensorConfig& cfg, const EcoSensorState& st)
{
    return (st.overrides && st.overrides->hasMaxOverride) ? st.overrides->maxOrSw2Val : cfg.maxVal;
}
static inline float getEffSw1Thr(const EcoSensorConfig& cfg, const EcoSensorState& st)
{
    return (st.overrides && st.overrides->hasMinOverride) ? st.overrides->minOrSw1Val : cfg.sw1.threshold;
}
static inline float getEffSw2Thr(const EcoSensorConfig& cfg, const EcoSensorState& st)
{
    return (st.overrides && st.overrides->hasMaxOverride) ? st.overrides->maxOrSw2Val : cfg.sw2.threshold;
}
static inline float getEffRateThr(const EcoSensorConfig& cfg, const EcoSensorState& st)
{
    return (st.overrides && st.overrides->hasRateOverride) ? st.overrides->rateThrVal : cfg.rateThr;
}
static inline uint16_t getEffRateWin(const EcoSensorConfig& cfg, const EcoSensorState& st)
{
    return (st.overrides && st.overrides->hasRWinOverride) ? st.overrides->rateWinMinVal : cfg.rateWinMin;
}

// Laufzeit-Zustand eines kompletten Gateways (1..4)
struct EcoGatewayState
{
    IPAddress      lastKnownIp;          // Wird beim HTTP-POST erfasst (auch nutzbar für OFM-EcowittIoTModul)
    uint32_t       lastPacketMs = 0;
    bool           everReceived = false;
    bool           offlineAlarm = false;
    char           boundPasskey[40]  = {0}; // PASSKEY des ersten Gateways auf diesem Endpunkt
    uint32_t       conflictUntilMs   = 0;   // > millis(), solange PASSKEY-Konflikt vorliegt (mind. 60s)

    EcoSensorState sensors[ECO_SENSOR_COUNT];
    EcoDeviceState devices[ECO_DEVICE_COUNT];    

    // Batterie-Sammelüberwachung pro Gateway
    static constexpr uint8_t MAX_LOW_BATT_KEYS = 24;
    char    lowBattKeys[MAX_LOW_BATT_KEYS][20] = {};
    uint8_t lowBattCount                       = 0;
    bool    gwBattLow                          = false;
    bool    gwBattSent                         = false;
    char    lastLowBattText[15] = {0};
    
    uint32_t lastWindPollMs = 0;
};
