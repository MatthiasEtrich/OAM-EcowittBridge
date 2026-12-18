// ==============================================================================
// SLOT 85: ECOWITT IOT (AC1100, WFC01, WFC02) - 8 Gateways x 16 Geräte
// ==============================================================================

enum EcoIotModel : uint8_t
{
    ECO_IOT_NONE   = 0,
    ECO_IOT_WFC01  = 1,
    ECO_IOT_AC1100 = 2,
    ECO_IOT_WFC02  = 3
};

enum EcoIotGwSource : uint8_t
{
    ECO_IOT_GW_DISABLED = 0,
    ECO_IOT_GW_BRIDGE   = 1,
    ECO_IOT_GW_STATIC   = 2
};

enum EcoIotLimitMode : uint8_t
{
    ECO_IOT_LIM_NONE   = 0,
    ECO_IOT_LIM_TIME   = 1,
    ECO_IOT_LIM_VOLUME = 2
};

#pragma pack(push, 1)
struct EcoIotGwConfig
{
    uint8_t  ipSource;      // +0: 0=Aus, 1=Von Bridge (GW 1..4), 2=Statische IP
    uint8_t  ipOctets[4];   // +1..+4: Statische IP
    char     name[32];      // +5..+36: Gateway-Name
    uint8_t  offlineAlmEn;  // +37: Gateway Offline-Alarm aktiv
    uint8_t  battAlmEn;     // +38: Gateway Sammel-Batteriealarm aktiv
    uint16_t pollSec;       // +39..+40: Polling-Intervall (0 = Globalen Standard übernehmen)
};

struct EcoIotDeviceConfig
{
    uint8_t  model;          // +0: EcoIotModel (0=Aus, 1=WFC01, 2=AC1100, 3=WFC02)
    uint32_t deviceId;       // +1..+4: Sub-GHz Device-ID
    char     name[32];       // +5..+36: Gerätename
    uint8_t  limitMode;      // +37: EcoIotLimitMode (0=Dauerhaft, 1=Zeit s, 2=Liter)
    uint32_t limitSec;       // +38..+41: Standard-Laufzeit in Sekunden
    uint16_t limitLit;       // +42..+43: Standard-Wassermenge in Litern
    uint8_t  busActMode;     // +44: 0=Nur Vorgabe speichern, 1=Sofort mit Vorgabe starten
    uint8_t  tempUnit;       // +45: 0=Celsius, 1=Fahrenheit
    uint16_t measCycleSec;   // +46..+47: Messwerte zyklisch senden (s)
    uint8_t  enTimerKos;     // +48: Bus-Vorgaben & Restzeit/-menge KOs aktiv
    uint8_t  enMeasKos;      // +49: Messwerte & Zählerstände einblenden
    uint8_t  enBattKos;      // +50: Einzel-Batterie-/Gerätealarm einblenden
    uint8_t  almMode;        // +51: 0=Aus, 1=Min, 2=Max, 3=Min+Max
    float    almMin;         // +52..+55: Unterer Grenzwert (W bzw. L/min)
    float    almMax;         // +56..+59: Oberer Grenzwert (W bzw. L/min)
    float    almHyst;        // +60..+63: Hysterese
    uint8_t  rateMode;       // +64: 0=Aus, 1=Anstieg(+), 2=Abfall(-), 3=Beides
    float    rateThr;        // +65..+68: Änderungs-Schwelle
    uint16_t rateWinMin;     // +69..+70: Gradienten-Zeitfenster (Min)
    uint8_t  busMinEn;       // +71: Min-Grenzwert über Bus anpassbar
    uint8_t  busMaxEn;       // +72: Max-Grenzwert über Bus anpassbar
    uint8_t  busRateEn;      // +73: Gradienten-Schwelle über Bus anpassbar
    uint8_t  busRWinEn;      // +74: Gradienten-Zeitfenster über Bus anpassbar
    uint8_t  reserved;       // +75: Reserve auf 76 Bytes
};
#pragma pack(pop)

static_assert(sizeof(EcoIotGwConfig) == 41, "EcoIotGwConfig muss exakt 41 Bytes gross sein!");
static_assert(sizeof(EcoIotDeviceConfig) == 76, "EcoIotDeviceConfig muss exakt 76 Bytes gross sein!");

struct EcoIotRateSample
{
    uint32_t tsSec;
    float    val;
};

struct EcoIotDeviceState
{
    bool     hasData         = false;
    bool     isOn            = false;
    bool     lastSentIsOn    = false;
    bool     hasSentIsOn     = false;

    uint8_t  valvePct        = 0;
    uint8_t  lastSentPct     = 255;

    uint32_t busTimeSec      = 0;
    uint16_t busLit          = 0;
    uint8_t  targetPct       = 100;

    bool     timerActive     = false;
    uint32_t remTimeSec      = 0;
    uint16_t remLit          = 0;

    float    pwrOrFlow       = 0.0f;
    uint32_t totalConsump    = 0;
    float    voltOrTemp      = 0.0f;
    float    currentA        = 0.0f;
    uint8_t  battery         = 9;
    uint8_t  warning         = 0;
    bool     rfOnline        = false;
    bool     alarmActive     = false;
    bool     lastSentAlarm   = false;
    bool     hasSentAlarm    = false;

    // Min/Max- & Gradienten-Alarme auf pwrOrFlow (W bzw. L/min)
    bool     minMaxAlarm     = false;
    bool     lastSentMinMax  = false;
    bool     hasSentMinMax   = false;
    bool     rateAlarm       = false;
    bool     lastSentRate    = false;
    bool     hasSentRate     = false;

    EcoIotRateSample hist[8] = {};
    uint8_t  histCount       = 0;
    uint8_t  histHead        = 0;

    // Laufzeit-Overrides vom Bus (+14 .. +17)
    bool     hasMinOvr       = false;
    float    ovrMinVal       = 0.0f;
    bool     hasMaxOvr       = false;
    float    ovrMaxVal       = 0.0f;
    bool     hasRateOvr      = false;
    float    ovrRateVal      = 0.0f;
    bool     hasRWinOvr      = false;
    uint16_t ovrRWinMin      = 10;

    uint32_t lastMeasSentMs  = 0;
};

struct EcoIotGwRuntime
{
    bool              online         = false;
    bool              lastSentOnline = true;
    bool              hasSentOnline  = false;
    bool              battLow        = false;
    bool              lastSentBatt   = false;
    bool              hasSentBatt    = false;
    uint32_t          lastPollMs     = 0;
    uint8_t           failCount      = 0;
    EcoIotDeviceState devices[16];
};
