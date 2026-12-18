// AUTO-GENERATED FILE by EcowittBridge-Generator - DO NOT EDIT DIRECTLY
#pragma once
#include <stdint.h>

constexpr uint8_t  ECO_MAX_GATEWAYS     = 4;
constexpr uint8_t  ECO_SLOT_COUNT       = 3;
constexpr uint16_t ECO_SENSOR_COUNT     = 163;
constexpr uint16_t ECO_LUX_ENABLE_OFF   = 122;
constexpr uint16_t ECO_LUX_FACTOR_OFF   = 123;

constexpr uint8_t  ECOIOT_SLOT             = 85;
constexpr uint16_t ECOIOT_KO_OFFSET        = 13000;
constexpr uint8_t  ECOIOT_MAX_GATEWAYS     = 8;
constexpr uint8_t  ECOIOT_DEVS_PER_GW      = 16;
constexpr uint8_t  ECOIOT_KOS_PER_DEV      = 18;
constexpr uint8_t  ECOIOT_BASE_KOS_PER_GW  = 5;
constexpr uint16_t ECOIOT_KO_SINGLE_OFFSET = 300;
constexpr uint16_t ECOIOT_GW_HEADER_BYTES  = 41;
constexpr uint16_t ECOIOT_DEV_STRIDE_BYTES = 76;
constexpr uint16_t ECOIOT_BYTES_PER_GW     = 1257;

struct EcoSlotInfo {
    uint8_t  slotNum;
    uint16_t koOffset;
    uint32_t paramBlockOffset;
    uint16_t kosPerGw;
    uint32_t bytesPerGw;
};

enum EcoKoOffset : uint8_t {
    KO_VALUE      = 0,
    KO_MIN_ALM    = 1,
    KO_MAX_ALM    = 2,
    KO_RATE_ALM   = 3,
    KO_TIMEOUT    = 4,
    KO_SW2_LOCK   = 5,
    KO_EMA        = 6,
    KO_AVG        = 7,
    KO_BATT       = 8,
    KO_PARAM_MIN  = 9,
    KO_PARAM_MAX  = 10,
    KO_PARAM_RATE = 11,
    KO_PARAM_RWIN = 12
};

enum EcoDptType : uint8_t {
    ECO_DPT_1  = 1,
    ECO_DPT_5  = 5,
    ECO_DPT_9  = 9,
    ECO_DPT_12 = 12,
    ECO_DPT_14 = 14,
    ECO_DPT_16 = 16,
    ECO_DPT_19 = 19
};

struct EcoSensorEntry {
    const char* key;
    const char* battKey;
    uint8_t     slotIdx;
    uint16_t    relBaseKo;
    uint32_t    relMemOffset;
    uint16_t    groupEnableOffset;
    uint16_t    climateEnableOffset;
    EcoDptType  dptType;
    bool        isVirtual;
    bool        isLuxVirtual;
    uint16_t    groupCfgModeOffset;
    uint32_t    masterMemOffset;
};

struct EcoClimatePair {
    const char* pairId;
    const char* tempKey;
    const char* humKey;
    const char* dewKey;
    const char* absHumKey;
    const char* vpdKey;
    uint8_t     slotIdx;
    uint16_t    enableOffset;
};

constexpr EcoSensorEntry ECO_SENSORS[] = {
    {"tempinf", "wh25batt", 0, 3, 127, 105, 0, ECO_DPT_9, false, false, 0, 0},
    {"humidityin", "wh25batt", 0, 16, 218, 105, 0, ECO_DPT_9, false, false, 0, 0},
    {"indoor_dewpoint", "", 0, 29, 309, 105, 119, ECO_DPT_9, true, false, 0, 0},
    {"indoor_abshum", "", 0, 42, 400, 105, 119, ECO_DPT_9, true, false, 0, 0},
    {"indoor_vpd", "", 0, 55, 491, 105, 119, ECO_DPT_9, true, false, 0, 0},
    {"baromrelin", "wh25batt", 0, 68, 582, 105, 0, ECO_DPT_9, false, false, 0, 0},
    {"baromabsin", "wh25batt", 0, 81, 673, 105, 0, ECO_DPT_9, false, false, 0, 0},
    {"tempf", "", 0, 94, 764, 106, 0, ECO_DPT_9, false, false, 0, 0},
    {"humidity", "", 0, 107, 855, 106, 0, ECO_DPT_9, false, false, 0, 0},
    {"outdoor_dewpoint", "", 0, 120, 946, 106, 120, ECO_DPT_9, true, false, 0, 0},
    {"outdoor_abshum", "", 0, 133, 1037, 106, 120, ECO_DPT_9, true, false, 0, 0},
    {"outdoor_vpd", "", 0, 146, 1128, 106, 120, ECO_DPT_9, true, false, 0, 0},
    {"winddir", "", 0, 159, 1219, 107, 0, ECO_DPT_5, false, false, 0, 0},
    {"windspeedmph", "", 0, 172, 1310, 107, 0, ECO_DPT_9, false, false, 0, 0},
    {"windgustmph", "", 0, 185, 1401, 107, 0, ECO_DPT_9, false, false, 0, 0},
    {"maxdailygust", "", 0, 198, 1492, 107, 0, ECO_DPT_9, false, false, 0, 0},
    {"solarradiation", "", 0, 211, 1583, 108, 0, ECO_DPT_9, false, false, 0, 0},
    {"solar_lux", "", 0, 224, 1674, 108, 0, ECO_DPT_9, true, true, 0, 0},
    {"uv", "", 0, 237, 1765, 108, 0, ECO_DPT_9, false, false, 0, 0},
    {"rainratein", "wh40batt", 0, 250, 1856, 109, 0, ECO_DPT_9, false, false, 0, 0},
    {"eventrainin", "wh40batt", 0, 263, 1947, 109, 0, ECO_DPT_14, false, false, 0, 0},
    {"hourlyrainin", "wh40batt", 0, 276, 2038, 109, 0, ECO_DPT_14, false, false, 0, 0},
    {"dailyrainin", "wh40batt", 0, 289, 2129, 109, 0, ECO_DPT_14, false, false, 0, 0},
    {"weeklyrainin", "wh40batt", 0, 302, 2220, 109, 0, ECO_DPT_14, false, false, 0, 0},
    {"monthlyrainin", "wh40batt", 0, 315, 2311, 109, 0, ECO_DPT_14, false, false, 0, 0},
    {"yearlyrainin", "wh40batt", 0, 328, 2402, 109, 0, ECO_DPT_14, false, false, 0, 0},
    {"totalrainin", "wh40batt", 0, 341, 2493, 109, 0, ECO_DPT_14, false, false, 0, 0},
    {"srain_piezo", "", 0, 354, 2584, 110, 0, ECO_DPT_1, false, false, 0, 0},
    {"rrain_piezo", "", 0, 367, 2675, 110, 0, ECO_DPT_9, false, false, 0, 0},
    {"erain_piezo", "", 0, 380, 2766, 110, 0, ECO_DPT_14, false, false, 0, 0},
    {"hrain_piezo", "", 0, 393, 2857, 110, 0, ECO_DPT_14, false, false, 0, 0},
    {"drain_piezo", "", 0, 406, 2948, 110, 0, ECO_DPT_14, false, false, 0, 0},
    {"wrain_piezo", "", 0, 419, 3039, 110, 0, ECO_DPT_14, false, false, 0, 0},
    {"mrain_piezo", "", 0, 432, 3130, 110, 0, ECO_DPT_14, false, false, 0, 0},
    {"yrain_piezo", "", 0, 445, 3221, 110, 0, ECO_DPT_14, false, false, 0, 0},
    {"bgt", "wn38batt", 0, 458, 3312, 111, 0, ECO_DPT_9, false, false, 0, 0},
    {"wbgt", "wn38batt", 0, 471, 3403, 111, 0, ECO_DPT_9, false, false, 0, 0},
    {"lightning_num", "wh57batt", 0, 484, 3494, 112, 0, ECO_DPT_12, false, false, 0, 0},
    {"lightning", "wh57batt", 0, 497, 3585, 112, 0, ECO_DPT_9, false, false, 0, 0},
    {"lightning_time", "wh57batt", 0, 510, 3676, 112, 0, ECO_DPT_19, false, false, 0, 0},
    {"tf_co2", "co2_batt", 0, 511, 3767, 113, 0, ECO_DPT_9, false, false, 0, 0},
    {"humi_co2", "co2_batt", 0, 524, 3858, 113, 0, ECO_DPT_9, false, false, 0, 0},
    {"wh45_dewpoint", "", 0, 537, 3949, 113, 121, ECO_DPT_9, true, false, 0, 0},
    {"wh45_abshum", "", 0, 550, 4040, 113, 121, ECO_DPT_9, true, false, 0, 0},
    {"wh45_vpd", "", 0, 563, 4131, 113, 121, ECO_DPT_9, true, false, 0, 0},
    {"co2", "co2_batt", 0, 576, 4222, 113, 0, ECO_DPT_9, false, false, 0, 0},
    {"pm25_co2", "co2_batt", 0, 589, 4313, 113, 0, ECO_DPT_9, false, false, 0, 0},
    {"pm10_co2", "co2_batt", 0, 602, 4404, 113, 0, ECO_DPT_9, false, false, 0, 0},
    {"leak_ch1", "leakbatt1", 0, 615, 4495, 114, 0, ECO_DPT_1, false, false, 104, 4859},
    {"leak_ch2", "leakbatt2", 0, 628, 4586, 114, 0, ECO_DPT_1, false, false, 104, 4859},
    {"leak_ch3", "leakbatt3", 0, 641, 4677, 114, 0, ECO_DPT_1, false, false, 104, 4859},
    {"leak_ch4", "leakbatt4", 0, 654, 4768, 114, 0, ECO_DPT_1, false, false, 104, 4859},
    {"temp1f", "batt1", 1, 0, 30, 3, 0, ECO_DPT_9, false, false, 0, 4398},
    {"humidity1", "batt1", 1, 13, 121, 3, 0, ECO_DPT_9, false, false, 0, 4489},
    {"wh31_1_dewpoint", "", 1, 26, 212, 3, 22, ECO_DPT_9, true, false, 0, 4580},
    {"wh31_1_abshum", "", 1, 39, 303, 3, 22, ECO_DPT_9, true, false, 0, 4671},
    {"wh31_1_vpd", "", 1, 52, 394, 3, 22, ECO_DPT_9, true, false, 0, 4762},
    {"temp2f", "batt2", 1, 65, 485, 3, 0, ECO_DPT_9, false, false, 0, 4398},
    {"humidity2", "batt2", 1, 78, 576, 3, 0, ECO_DPT_9, false, false, 0, 4489},
    {"wh31_2_dewpoint", "", 1, 91, 667, 3, 23, ECO_DPT_9, true, false, 0, 4580},
    {"wh31_2_abshum", "", 1, 104, 758, 3, 23, ECO_DPT_9, true, false, 0, 4671},
    {"wh31_2_vpd", "", 1, 117, 849, 3, 23, ECO_DPT_9, true, false, 0, 4762},
    {"temp3f", "batt3", 1, 130, 940, 3, 0, ECO_DPT_9, false, false, 0, 4398},
    {"humidity3", "batt3", 1, 143, 1031, 3, 0, ECO_DPT_9, false, false, 0, 4489},
    {"wh31_3_dewpoint", "", 1, 156, 1122, 3, 24, ECO_DPT_9, true, false, 0, 4580},
    {"wh31_3_abshum", "", 1, 169, 1213, 3, 24, ECO_DPT_9, true, false, 0, 4671},
    {"wh31_3_vpd", "", 1, 182, 1304, 3, 24, ECO_DPT_9, true, false, 0, 4762},
    {"temp4f", "batt4", 1, 195, 1395, 3, 0, ECO_DPT_9, false, false, 0, 4398},
    {"humidity4", "batt4", 1, 208, 1486, 3, 0, ECO_DPT_9, false, false, 0, 4489},
    {"wh31_4_dewpoint", "", 1, 221, 1577, 3, 25, ECO_DPT_9, true, false, 0, 4580},
    {"wh31_4_abshum", "", 1, 234, 1668, 3, 25, ECO_DPT_9, true, false, 0, 4671},
    {"wh31_4_vpd", "", 1, 247, 1759, 3, 25, ECO_DPT_9, true, false, 0, 4762},
    {"temp5f", "batt5", 1, 260, 1850, 3, 0, ECO_DPT_9, false, false, 0, 4398},
    {"humidity5", "batt5", 1, 273, 1941, 3, 0, ECO_DPT_9, false, false, 0, 4489},
    {"wh31_5_dewpoint", "", 1, 286, 2032, 3, 26, ECO_DPT_9, true, false, 0, 4580},
    {"wh31_5_abshum", "", 1, 299, 2123, 3, 26, ECO_DPT_9, true, false, 0, 4671},
    {"wh31_5_vpd", "", 1, 312, 2214, 3, 26, ECO_DPT_9, true, false, 0, 4762},
    {"temp6f", "batt6", 1, 325, 2305, 3, 0, ECO_DPT_9, false, false, 0, 4398},
    {"humidity6", "batt6", 1, 338, 2396, 3, 0, ECO_DPT_9, false, false, 0, 4489},
    {"wh31_6_dewpoint", "", 1, 351, 2487, 3, 27, ECO_DPT_9, true, false, 0, 4580},
    {"wh31_6_abshum", "", 1, 364, 2578, 3, 27, ECO_DPT_9, true, false, 0, 4671},
    {"wh31_6_vpd", "", 1, 377, 2669, 3, 27, ECO_DPT_9, true, false, 0, 4762},
    {"temp7f", "batt7", 1, 390, 2760, 3, 0, ECO_DPT_9, false, false, 0, 4398},
    {"humidity7", "batt7", 1, 403, 2851, 3, 0, ECO_DPT_9, false, false, 0, 4489},
    {"wh31_7_dewpoint", "", 1, 416, 2942, 3, 28, ECO_DPT_9, true, false, 0, 4580},
    {"wh31_7_abshum", "", 1, 429, 3033, 3, 28, ECO_DPT_9, true, false, 0, 4671},
    {"wh31_7_vpd", "", 1, 442, 3124, 3, 28, ECO_DPT_9, true, false, 0, 4762},
    {"temp8f", "batt8", 1, 455, 3215, 3, 0, ECO_DPT_9, false, false, 0, 4398},
    {"humidity8", "batt8", 1, 468, 3306, 3, 0, ECO_DPT_9, false, false, 0, 4489},
    {"wh31_8_dewpoint", "", 1, 481, 3397, 3, 29, ECO_DPT_9, true, false, 0, 4580},
    {"wh31_8_abshum", "", 1, 494, 3488, 3, 29, ECO_DPT_9, true, false, 0, 4671},
    {"wh31_8_vpd", "", 1, 507, 3579, 3, 29, ECO_DPT_9, true, false, 0, 4762},
    {"pm25_ch1", "pm25batt1", 1, 520, 3670, 12, 0, ECO_DPT_9, false, false, 1, 4853},
    {"pm25_ch2", "pm25batt2", 1, 533, 3761, 12, 0, ECO_DPT_9, false, false, 1, 4853},
    {"pm25_ch3", "pm25batt3", 1, 546, 3852, 12, 0, ECO_DPT_9, false, false, 1, 4853},
    {"pm25_ch4", "pm25batt4", 1, 559, 3943, 12, 0, ECO_DPT_9, false, false, 1, 4853},
    {"depth_ch1", "ldsbatt1", 1, 572, 4034, 17, 0, ECO_DPT_14, false, false, 2, 4944},
    {"depth_ch2", "ldsbatt2", 1, 585, 4125, 17, 0, ECO_DPT_14, false, false, 2, 4944},
    {"depth_ch3", "ldsbatt3", 1, 598, 4216, 17, 0, ECO_DPT_14, false, false, 2, 4944},
    {"depth_ch4", "ldsbatt4", 1, 611, 4307, 17, 0, ECO_DPT_14, false, false, 2, 4944},
    {"soil_ec_temp1", "soilbatt1", 2, 0, 38, 3, 0, ECO_DPT_9, false, false, 0, 5771},
    {"soil_ec1", "soilbatt1", 2, 13, 129, 3, 0, ECO_DPT_14, false, false, 0, 5862},
    {"soilmoisture2", "soilbatt2", 2, 26, 220, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec_temp2", "soilbatt2", 2, 39, 311, 3, 0, ECO_DPT_9, false, false, 0, 5771},
    {"soil_ec2", "soilbatt2", 2, 52, 402, 3, 0, ECO_DPT_14, false, false, 0, 5862},
    {"soilmoisture3", "soilbatt3", 2, 65, 493, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec_temp3", "soilbatt3", 2, 78, 584, 3, 0, ECO_DPT_9, false, false, 0, 5771},
    {"soil_ec3", "soilbatt3", 2, 91, 675, 3, 0, ECO_DPT_14, false, false, 0, 5862},
    {"soilmoisture4", "soilbatt4", 2, 104, 766, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec_temp4", "soilbatt4", 2, 117, 857, 3, 0, ECO_DPT_9, false, false, 0, 5771},
    {"soil_ec4", "soilbatt4", 2, 130, 948, 3, 0, ECO_DPT_14, false, false, 0, 5862},
    {"soilmoisture5", "soilbatt5", 2, 143, 1039, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec_temp5", "soilbatt5", 2, 156, 1130, 3, 0, ECO_DPT_9, false, false, 0, 5771},
    {"soil_ec5", "soilbatt5", 2, 169, 1221, 3, 0, ECO_DPT_14, false, false, 0, 5862},
    {"soilmoisture6", "soilbatt6", 2, 182, 1312, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec_temp6", "soilbatt6", 2, 195, 1403, 3, 0, ECO_DPT_9, false, false, 0, 5771},
    {"soil_ec6", "soilbatt6", 2, 208, 1494, 3, 0, ECO_DPT_14, false, false, 0, 5862},
    {"soilmoisture7", "soilbatt7", 2, 221, 1585, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec_temp7", "soilbatt7", 2, 234, 1676, 3, 0, ECO_DPT_9, false, false, 0, 5771},
    {"soil_ec7", "soilbatt7", 2, 247, 1767, 3, 0, ECO_DPT_14, false, false, 0, 5862},
    {"soilmoisture8", "soilbatt8", 2, 260, 1858, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec_temp8", "soilbatt8", 2, 273, 1949, 3, 0, ECO_DPT_9, false, false, 0, 5771},
    {"soil_ec8", "soilbatt8", 2, 286, 2040, 3, 0, ECO_DPT_14, false, false, 0, 5862},
    {"soilmoisture9", "soilbatt9", 2, 299, 2131, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec_temp9", "soilbatt9", 2, 312, 2222, 3, 0, ECO_DPT_9, false, false, 0, 5771},
    {"soil_ec9", "soilbatt9", 2, 325, 2313, 3, 0, ECO_DPT_14, false, false, 0, 5862},
    {"soilmoisture10", "soilbatt10", 2, 338, 2404, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec_temp10", "soilbatt10", 2, 351, 2495, 3, 0, ECO_DPT_9, false, false, 0, 5771},
    {"soil_ec10", "soilbatt10", 2, 364, 2586, 3, 0, ECO_DPT_14, false, false, 0, 5862},
    {"soilmoisture11", "soilbatt11", 2, 377, 2677, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec_temp11", "soilbatt11", 2, 390, 2768, 3, 0, ECO_DPT_9, false, false, 0, 5771},
    {"soil_ec11", "soilbatt11", 2, 403, 2859, 3, 0, ECO_DPT_14, false, false, 0, 5862},
    {"soilmoisture12", "soilbatt12", 2, 416, 2950, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec_temp12", "soilbatt12", 2, 429, 3041, 3, 0, ECO_DPT_9, false, false, 0, 5771},
    {"soil_ec12", "soilbatt12", 2, 442, 3132, 3, 0, ECO_DPT_14, false, false, 0, 5862},
    {"soilmoisture13", "soilbatt13", 2, 455, 3223, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec_temp13", "soilbatt13", 2, 468, 3314, 3, 0, ECO_DPT_9, false, false, 0, 5771},
    {"soil_ec13", "soilbatt13", 2, 481, 3405, 3, 0, ECO_DPT_14, false, false, 0, 5862},
    {"soilmoisture14", "soilbatt14", 2, 494, 3496, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec_temp14", "soilbatt14", 2, 507, 3587, 3, 0, ECO_DPT_9, false, false, 0, 5771},
    {"soil_ec14", "soilbatt14", 2, 520, 3678, 3, 0, ECO_DPT_14, false, false, 0, 5862},
    {"soilmoisture15", "soilbatt15", 2, 533, 3769, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec_temp15", "soilbatt15", 2, 546, 3860, 3, 0, ECO_DPT_9, false, false, 0, 5771},
    {"soil_ec15", "soilbatt15", 2, 559, 3951, 3, 0, ECO_DPT_14, false, false, 0, 5862},
    {"soilmoisture16", "soilbatt16", 2, 572, 4042, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec_temp16", "soilbatt16", 2, 585, 4133, 3, 0, ECO_DPT_9, false, false, 0, 5771},
    {"soil_ec16", "soilbatt16", 2, 598, 4224, 3, 0, ECO_DPT_14, false, false, 0, 5862},
    {"tf_ch1", "tf_batt1", 2, 611, 4315, 20, 0, ECO_DPT_9, false, false, 1, 6044},
    {"tf_ch2", "tf_batt2", 2, 624, 4406, 20, 0, ECO_DPT_9, false, false, 1, 6044},
    {"tf_ch3", "tf_batt3", 2, 637, 4497, 20, 0, ECO_DPT_9, false, false, 1, 6044},
    {"tf_ch4", "tf_batt4", 2, 650, 4588, 20, 0, ECO_DPT_9, false, false, 1, 6044},
    {"tf_ch5", "tf_batt5", 2, 663, 4679, 20, 0, ECO_DPT_9, false, false, 1, 6044},
    {"tf_ch6", "tf_batt6", 2, 676, 4770, 20, 0, ECO_DPT_9, false, false, 1, 6044},
    {"tf_ch7", "tf_batt7", 2, 689, 4861, 20, 0, ECO_DPT_9, false, false, 1, 6044},
    {"tf_ch8", "tf_batt8", 2, 702, 4952, 20, 0, ECO_DPT_9, false, false, 1, 6044},
    {"leafwetness_ch1", "leaf_batt1", 2, 715, 5043, 29, 0, ECO_DPT_9, false, false, 2, 6135},
    {"leafwetness_ch2", "leaf_batt2", 2, 728, 5134, 29, 0, ECO_DPT_9, false, false, 2, 6135},
    {"leafwetness_ch3", "leaf_batt3", 2, 741, 5225, 29, 0, ECO_DPT_9, false, false, 2, 6135},
    {"leafwetness_ch4", "leaf_batt4", 2, 754, 5316, 29, 0, ECO_DPT_9, false, false, 2, 6135},
    {"leafwetness_ch5", "leaf_batt5", 2, 767, 5407, 29, 0, ECO_DPT_9, false, false, 2, 6135},
    {"leafwetness_ch6", "leaf_batt6", 2, 780, 5498, 29, 0, ECO_DPT_9, false, false, 2, 6135},
    {"leafwetness_ch7", "leaf_batt7", 2, 793, 5589, 29, 0, ECO_DPT_9, false, false, 2, 6135},
    {"leafwetness_ch8", "leaf_batt8", 2, 806, 5680, 29, 0, ECO_DPT_9, false, false, 2, 6135},
};

constexpr uint16_t ECO_CLIMATE_COUNT = 11;
constexpr EcoClimatePair ECO_CLIMATE_PAIRS[] = {
    {"indoor", "tempinf", "humidityin", "indoor_dewpoint", "indoor_abshum", "indoor_vpd", 0, 119},
    {"outdoor", "tempf", "humidity", "outdoor_dewpoint", "outdoor_abshum", "outdoor_vpd", 0, 120},
    {"wh45", "tf_co2", "humi_co2", "wh45_dewpoint", "wh45_abshum", "wh45_vpd", 0, 121},
    {"wh31_1", "temp1f", "humidity1", "wh31_1_dewpoint", "wh31_1_abshum", "wh31_1_vpd", 1, 22},
    {"wh31_2", "temp2f", "humidity2", "wh31_2_dewpoint", "wh31_2_abshum", "wh31_2_vpd", 1, 23},
    {"wh31_3", "temp3f", "humidity3", "wh31_3_dewpoint", "wh31_3_abshum", "wh31_3_vpd", 1, 24},
    {"wh31_4", "temp4f", "humidity4", "wh31_4_dewpoint", "wh31_4_abshum", "wh31_4_vpd", 1, 25},
    {"wh31_5", "temp5f", "humidity5", "wh31_5_dewpoint", "wh31_5_abshum", "wh31_5_vpd", 1, 26},
    {"wh31_6", "temp6f", "humidity6", "wh31_6_dewpoint", "wh31_6_abshum", "wh31_6_vpd", 1, 27},
    {"wh31_7", "temp7f", "humidity7", "wh31_7_dewpoint", "wh31_7_abshum", "wh31_7_vpd", 1, 28},
    {"wh31_8", "temp8f", "humidity8", "wh31_8_dewpoint", "wh31_8_abshum", "wh31_8_vpd", 1, 29},
};

inline const EcoSlotInfo* getEcoSlots() {
    static const EcoSlotInfo slots[] = {
        {80, ECO80_KoOffset, ECO80_ParamBlockOffset, 667, 4950},
        {81, ECO81_KoOffset, ECO81_ParamBlockOffset, 624, 5035},
        {82, ECO82_KoOffset, ECO82_ParamBlockOffset, 819, 6226},
    };
    return slots;
}
