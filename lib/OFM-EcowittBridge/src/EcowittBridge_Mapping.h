#pragma once
#include <stdint.h>

constexpr uint8_t  ECO_MAX_GATEWAYS     = 4;
constexpr uint8_t  ECO_SLOT_COUNT       = 3;
constexpr uint16_t ECO_SENSOR_COUNT     = 163;
constexpr uint16_t ECO_LUX_ENABLE_OFF   = 122;
constexpr uint16_t ECO_LUX_FACTOR_OFF   = 123;

struct EcoSlotInfo {
    uint8_t  slotNum;
    uint16_t koOffset;
    uint32_t paramBlockOffset;
    uint16_t kosPerGw;
    uint32_t bytesPerGw;
};

enum EcoKoOffset : uint8_t {
    KO_VALUE    = 0,
    KO_MIN_ALM  = 1,
    KO_MAX_ALM  = 2,
    KO_RATE_ALM = 3,
    KO_TIMEOUT  = 4,
    KO_SW2_LOCK = 5,
    KO_EMA      = 6,
    KO_AVG      = 7,
    KO_BATT     = 8,
    KO_PARAM_MIN = 9,
    KO_PARAM_MAX = 10,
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
    uint16_t groupCfgModeOffset;
    uint32_t masterMemOffset;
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
    {"humidityin", "wh25batt", 0, 16, 214, 105, 0, ECO_DPT_9, false, false, 0, 0},
    {"indoor_dewpoint", "", 0, 29, 301, 105, 119, ECO_DPT_9, true, false, 0, 0},
    {"indoor_abshum", "", 0, 42, 388, 105, 119, ECO_DPT_9, true, false, 0, 0},
    {"indoor_vpd", "", 0, 55, 475, 105, 119, ECO_DPT_9, true, false, 0, 0},
    {"baromrelin", "wh25batt", 0, 68, 562, 105, 0, ECO_DPT_9, false, false, 0, 0},
    {"baromabsin", "wh25batt", 0, 81, 649, 105, 0, ECO_DPT_9, false, false, 0, 0},
    {"tempf", "", 0, 94, 736, 106, 0, ECO_DPT_9, false, false, 0, 0},
    {"humidity", "", 0, 107, 823, 106, 0, ECO_DPT_9, false, false, 0, 0},
    {"outdoor_dewpoint", "", 0, 120, 910, 106, 120, ECO_DPT_9, true, false, 0, 0},
    {"outdoor_abshum", "", 0, 133, 997, 106, 120, ECO_DPT_9, true, false, 0, 0},
    {"outdoor_vpd", "", 0, 146, 1084, 106, 120, ECO_DPT_9, true, false, 0, 0},
    {"winddir", "", 0, 159, 1171, 107, 0, ECO_DPT_5, false, false, 0, 0},
    {"windspeedmph", "", 0, 172, 1258, 107, 0, ECO_DPT_9, false, false, 0, 0},
    {"windgustmph", "", 0, 185, 1345, 107, 0, ECO_DPT_9, false, false, 0, 0},
    {"maxdailygust", "", 0, 198, 1432, 107, 0, ECO_DPT_9, false, false, 0, 0},
    {"solarradiation", "", 0, 211, 1519, 108, 0, ECO_DPT_9, false, false, 0, 0},
    {"solar_lux", "", 0, 224, 1606, 108, 0, ECO_DPT_9, true, true, 0, 0},
    {"uv", "", 0, 237, 1693, 108, 0, ECO_DPT_9, false, false, 0, 0},
    {"rainratein", "wh40batt", 0, 250, 1780, 109, 0, ECO_DPT_9, false, false, 0, 0},
    {"eventrainin", "wh40batt", 0, 263, 1867, 109, 0, ECO_DPT_14, false, false, 0, 0},
    {"hourlyrainin", "wh40batt", 0, 276, 1954, 109, 0, ECO_DPT_14, false, false, 0, 0},
    {"dailyrainin", "wh40batt", 0, 289, 2041, 109, 0, ECO_DPT_14, false, false, 0, 0},
    {"weeklyrainin", "wh40batt", 0, 302, 2128, 109, 0, ECO_DPT_14, false, false, 0, 0},
    {"monthlyrainin", "wh40batt", 0, 315, 2215, 109, 0, ECO_DPT_14, false, false, 0, 0},
    {"yearlyrainin", "wh40batt", 0, 328, 2302, 109, 0, ECO_DPT_14, false, false, 0, 0},
    {"totalrainin", "wh40batt", 0, 341, 2389, 109, 0, ECO_DPT_14, false, false, 0, 0},
    {"srain_piezo", "", 0, 354, 2476, 110, 0, ECO_DPT_1, false, false, 0, 0},
    {"rrain_piezo", "", 0, 367, 2563, 110, 0, ECO_DPT_9, false, false, 0, 0},
    {"erain_piezo", "", 0, 380, 2650, 110, 0, ECO_DPT_14, false, false, 0, 0},
    {"hrain_piezo", "", 0, 393, 2737, 110, 0, ECO_DPT_14, false, false, 0, 0},
    {"drain_piezo", "", 0, 406, 2824, 110, 0, ECO_DPT_14, false, false, 0, 0},
    {"wrain_piezo", "", 0, 419, 2911, 110, 0, ECO_DPT_14, false, false, 0, 0},
    {"mrain_piezo", "", 0, 432, 2998, 110, 0, ECO_DPT_14, false, false, 0, 0},
    {"yrain_piezo", "", 0, 445, 3085, 110, 0, ECO_DPT_14, false, false, 0, 0},
    {"bgt", "wn38batt", 0, 458, 3172, 111, 0, ECO_DPT_9, false, false, 0, 0},
    {"wbgt", "wn38batt", 0, 471, 3259, 111, 0, ECO_DPT_9, false, false, 0, 0},
    {"lightning_num", "wh57batt", 0, 484, 3346, 112, 0, ECO_DPT_12, false, false, 0, 0},
    {"lightning", "wh57batt", 0, 497, 3433, 112, 0, ECO_DPT_9, false, false, 0, 0},
    {"lightning_time", "wh57batt", 0, 510, 3520, 112, 0, ECO_DPT_19, false, false, 0, 0},
    {"tf_co2", "co2_batt", 0, 511, 3607, 113, 0, ECO_DPT_9, false, false, 0, 0},
    {"humi_co2", "co2_batt", 0, 524, 3694, 113, 0, ECO_DPT_9, false, false, 0, 0},
    {"wh45_dewpoint", "", 0, 537, 3781, 113, 121, ECO_DPT_9, true, false, 0, 0},
    {"wh45_abshum", "", 0, 550, 3868, 113, 121, ECO_DPT_9, true, false, 0, 0},
    {"wh45_vpd", "", 0, 563, 3955, 113, 121, ECO_DPT_9, true, false, 0, 0},
    {"co2", "co2_batt", 0, 576, 4042, 113, 0, ECO_DPT_9, false, false, 0, 0},
    {"pm25_co2", "co2_batt", 0, 589, 4129, 113, 0, ECO_DPT_9, false, false, 0, 0},
    {"pm10_co2", "co2_batt", 0, 602, 4216, 113, 0, ECO_DPT_9, false, false, 0, 0},
    {"leak_ch1", "leakbatt1", 0, 615, 4303, 114, 0, ECO_DPT_1, false, false, 104, 4651},
    {"leak_ch2", "leakbatt2", 0, 628, 4390, 114, 0, ECO_DPT_1, false, false, 104, 4651},
    {"leak_ch3", "leakbatt3", 0, 641, 4477, 114, 0, ECO_DPT_1, false, false, 104, 4651},
    {"leak_ch4", "leakbatt4", 0, 654, 4564, 114, 0, ECO_DPT_1, false, false, 104, 4651},
    {"temp1f", "batt1", 1, 0, 30, 3, 0, ECO_DPT_9, false, false, 0, 4206},
    {"humidity1", "batt1", 1, 13, 117, 3, 0, ECO_DPT_9, false, false, 0, 4293},
    {"wh31_1_dewpoint", "", 1, 26, 204, 3, 22, ECO_DPT_9, true, false, 0, 4380},
    {"wh31_1_abshum", "", 1, 39, 291, 3, 22, ECO_DPT_9, true, false, 0, 4467},
    {"wh31_1_vpd", "", 1, 52, 378, 3, 22, ECO_DPT_9, true, false, 0, 4554},
    {"temp2f", "batt2", 1, 65, 465, 3, 0, ECO_DPT_9, false, false, 0, 4206},
    {"humidity2", "batt2", 1, 78, 552, 3, 0, ECO_DPT_9, false, false, 0, 4293},
    {"wh31_2_dewpoint", "", 1, 91, 639, 3, 23, ECO_DPT_9, true, false, 0, 4380},
    {"wh31_2_abshum", "", 1, 104, 726, 3, 23, ECO_DPT_9, true, false, 0, 4467},
    {"wh31_2_vpd", "", 1, 117, 813, 3, 23, ECO_DPT_9, true, false, 0, 4554},
    {"temp3f", "batt3", 1, 130, 900, 3, 0, ECO_DPT_9, false, false, 0, 4206},
    {"humidity3", "batt3", 1, 143, 987, 3, 0, ECO_DPT_9, false, false, 0, 4293},
    {"wh31_3_dewpoint", "", 1, 156, 1074, 3, 24, ECO_DPT_9, true, false, 0, 4380},
    {"wh31_3_abshum", "", 1, 169, 1161, 3, 24, ECO_DPT_9, true, false, 0, 4467},
    {"wh31_3_vpd", "", 1, 182, 1248, 3, 24, ECO_DPT_9, true, false, 0, 4554},
    {"temp4f", "batt4", 1, 195, 1335, 3, 0, ECO_DPT_9, false, false, 0, 4206},
    {"humidity4", "batt4", 1, 208, 1422, 3, 0, ECO_DPT_9, false, false, 0, 4293},
    {"wh31_4_dewpoint", "", 1, 221, 1509, 3, 25, ECO_DPT_9, true, false, 0, 4380},
    {"wh31_4_abshum", "", 1, 234, 1596, 3, 25, ECO_DPT_9, true, false, 0, 4467},
    {"wh31_4_vpd", "", 1, 247, 1683, 3, 25, ECO_DPT_9, true, false, 0, 4554},
    {"temp5f", "batt5", 1, 260, 1770, 3, 0, ECO_DPT_9, false, false, 0, 4206},
    {"humidity5", "batt5", 1, 273, 1857, 3, 0, ECO_DPT_9, false, false, 0, 4293},
    {"wh31_5_dewpoint", "", 1, 286, 1944, 3, 26, ECO_DPT_9, true, false, 0, 4380},
    {"wh31_5_abshum", "", 1, 299, 2031, 3, 26, ECO_DPT_9, true, false, 0, 4467},
    {"wh31_5_vpd", "", 1, 312, 2118, 3, 26, ECO_DPT_9, true, false, 0, 4554},
    {"temp6f", "batt6", 1, 325, 2205, 3, 0, ECO_DPT_9, false, false, 0, 4206},
    {"humidity6", "batt6", 1, 338, 2292, 3, 0, ECO_DPT_9, false, false, 0, 4293},
    {"wh31_6_dewpoint", "", 1, 351, 2379, 3, 27, ECO_DPT_9, true, false, 0, 4380},
    {"wh31_6_abshum", "", 1, 364, 2466, 3, 27, ECO_DPT_9, true, false, 0, 4467},
    {"wh31_6_vpd", "", 1, 377, 2553, 3, 27, ECO_DPT_9, true, false, 0, 4554},
    {"temp7f", "batt7", 1, 390, 2640, 3, 0, ECO_DPT_9, false, false, 0, 4206},
    {"humidity7", "batt7", 1, 403, 2727, 3, 0, ECO_DPT_9, false, false, 0, 4293},
    {"wh31_7_dewpoint", "", 1, 416, 2814, 3, 28, ECO_DPT_9, true, false, 0, 4380},
    {"wh31_7_abshum", "", 1, 429, 2901, 3, 28, ECO_DPT_9, true, false, 0, 4467},
    {"wh31_7_vpd", "", 1, 442, 2988, 3, 28, ECO_DPT_9, true, false, 0, 4554},
    {"temp8f", "batt8", 1, 455, 3075, 3, 0, ECO_DPT_9, false, false, 0, 4206},
    {"humidity8", "batt8", 1, 468, 3162, 3, 0, ECO_DPT_9, false, false, 0, 4293},
    {"wh31_8_dewpoint", "", 1, 481, 3249, 3, 29, ECO_DPT_9, true, false, 0, 4380},
    {"wh31_8_abshum", "", 1, 494, 3336, 3, 29, ECO_DPT_9, true, false, 0, 4467},
    {"wh31_8_vpd", "", 1, 507, 3423, 3, 29, ECO_DPT_9, true, false, 0, 4554},
    {"pm25_ch1", "pm25batt1", 1, 520, 3510, 12, 0, ECO_DPT_9, false, false, 1, 4641},
    {"pm25_ch2", "pm25batt2", 1, 533, 3597, 12, 0, ECO_DPT_9, false, false, 1, 4641},
    {"pm25_ch3", "pm25batt3", 1, 546, 3684, 12, 0, ECO_DPT_9, false, false, 1, 4641},
    {"pm25_ch4", "pm25batt4", 1, 559, 3771, 12, 0, ECO_DPT_9, false, false, 1, 4641},
    {"depth_ch1", "ldsbatt1", 1, 572, 3858, 17, 0, ECO_DPT_14, false, false, 2, 4728},
    {"depth_ch2", "ldsbatt2", 1, 585, 3945, 17, 0, ECO_DPT_14, false, false, 2, 4728},
    {"depth_ch3", "ldsbatt3", 1, 598, 4032, 17, 0, ECO_DPT_14, false, false, 2, 4728},
    {"depth_ch4", "ldsbatt4", 1, 611, 4119, 17, 0, ECO_DPT_14, false, false, 2, 4728},
    {"soil_ec_temp1", "soilbatt1", 2, 0, 38, 3, 0, ECO_DPT_9, false, false, 0, 5519},
    {"soil_ec1", "soilbatt1", 2, 13, 125, 3, 0, ECO_DPT_14, false, false, 0, 5606},
    {"soilmoisture2", "soilbatt2", 2, 26, 212, 3, 0, ECO_DPT_9, false, false, 0, 5693},
    {"soil_ec_temp2", "soilbatt2", 2, 39, 299, 3, 0, ECO_DPT_9, false, false, 0, 5519},
    {"soil_ec2", "soilbatt2", 2, 52, 386, 3, 0, ECO_DPT_14, false, false, 0, 5606},
    {"soilmoisture3", "soilbatt3", 2, 65, 473, 3, 0, ECO_DPT_9, false, false, 0, 5693},
    {"soil_ec_temp3", "soilbatt3", 2, 78, 560, 3, 0, ECO_DPT_9, false, false, 0, 5519},
    {"soil_ec3", "soilbatt3", 2, 91, 647, 3, 0, ECO_DPT_14, false, false, 0, 5606},
    {"soilmoisture4", "soilbatt4", 2, 104, 734, 3, 0, ECO_DPT_9, false, false, 0, 5693},
    {"soil_ec_temp4", "soilbatt4", 2, 117, 821, 3, 0, ECO_DPT_9, false, false, 0, 5519},
    {"soil_ec4", "soilbatt4", 2, 130, 908, 3, 0, ECO_DPT_14, false, false, 0, 5606},
    {"soilmoisture5", "soilbatt5", 2, 143, 995, 3, 0, ECO_DPT_9, false, false, 0, 5693},
    {"soil_ec_temp5", "soilbatt5", 2, 156, 1082, 3, 0, ECO_DPT_9, false, false, 0, 5519},
    {"soil_ec5", "soilbatt5", 2, 169, 1169, 3, 0, ECO_DPT_14, false, false, 0, 5606},
    {"soilmoisture6", "soilbatt6", 2, 182, 1256, 3, 0, ECO_DPT_9, false, false, 0, 5693},
    {"soil_ec_temp6", "soilbatt6", 2, 195, 1343, 3, 0, ECO_DPT_9, false, false, 0, 5519},
    {"soil_ec6", "soilbatt6", 2, 208, 1430, 3, 0, ECO_DPT_14, false, false, 0, 5606},
    {"soilmoisture7", "soilbatt7", 2, 221, 1517, 3, 0, ECO_DPT_9, false, false, 0, 5693},
    {"soil_ec_temp7", "soilbatt7", 2, 234, 1604, 3, 0, ECO_DPT_9, false, false, 0, 5519},
    {"soil_ec7", "soilbatt7", 2, 247, 1691, 3, 0, ECO_DPT_14, false, false, 0, 5606},
    {"soilmoisture8", "soilbatt8", 2, 260, 1778, 3, 0, ECO_DPT_9, false, false, 0, 5693},
    {"soil_ec_temp8", "soilbatt8", 2, 273, 1865, 3, 0, ECO_DPT_9, false, false, 0, 5519},
    {"soil_ec8", "soilbatt8", 2, 286, 1952, 3, 0, ECO_DPT_14, false, false, 0, 5606},
    {"soilmoisture9", "soilbatt9", 2, 299, 2039, 3, 0, ECO_DPT_9, false, false, 0, 5693},
    {"soil_ec_temp9", "soilbatt9", 2, 312, 2126, 3, 0, ECO_DPT_9, false, false, 0, 5519},
    {"soil_ec9", "soilbatt9", 2, 325, 2213, 3, 0, ECO_DPT_14, false, false, 0, 5606},
    {"soilmoisture10", "soilbatt10", 2, 338, 2300, 3, 0, ECO_DPT_9, false, false, 0, 5693},
    {"soil_ec_temp10", "soilbatt10", 2, 351, 2387, 3, 0, ECO_DPT_9, false, false, 0, 5519},
    {"soil_ec10", "soilbatt10", 2, 364, 2474, 3, 0, ECO_DPT_14, false, false, 0, 5606},
    {"soilmoisture11", "soilbatt11", 2, 377, 2561, 3, 0, ECO_DPT_9, false, false, 0, 5693},
    {"soil_ec_temp11", "soilbatt11", 2, 390, 2648, 3, 0, ECO_DPT_9, false, false, 0, 5519},
    {"soil_ec11", "soilbatt11", 2, 403, 2735, 3, 0, ECO_DPT_14, false, false, 0, 5606},
    {"soilmoisture12", "soilbatt12", 2, 416, 2822, 3, 0, ECO_DPT_9, false, false, 0, 5693},
    {"soil_ec_temp12", "soilbatt12", 2, 429, 2909, 3, 0, ECO_DPT_9, false, false, 0, 5519},
    {"soil_ec12", "soilbatt12", 2, 442, 2996, 3, 0, ECO_DPT_14, false, false, 0, 5606},
    {"soilmoisture13", "soilbatt13", 2, 455, 3083, 3, 0, ECO_DPT_9, false, false, 0, 5693},
    {"soil_ec_temp13", "soilbatt13", 2, 468, 3170, 3, 0, ECO_DPT_9, false, false, 0, 5519},
    {"soil_ec13", "soilbatt13", 2, 481, 3257, 3, 0, ECO_DPT_14, false, false, 0, 5606},
    {"soilmoisture14", "soilbatt14", 2, 494, 3344, 3, 0, ECO_DPT_9, false, false, 0, 5693},
    {"soil_ec_temp14", "soilbatt14", 2, 507, 3431, 3, 0, ECO_DPT_9, false, false, 0, 5519},
    {"soil_ec14", "soilbatt14", 2, 520, 3518, 3, 0, ECO_DPT_14, false, false, 0, 5606},
    {"soilmoisture15", "soilbatt15", 2, 533, 3605, 3, 0, ECO_DPT_9, false, false, 0, 5693},
    {"soil_ec_temp15", "soilbatt15", 2, 546, 3692, 3, 0, ECO_DPT_9, false, false, 0, 5519},
    {"soil_ec15", "soilbatt15", 2, 559, 3779, 3, 0, ECO_DPT_14, false, false, 0, 5606},
    {"soilmoisture16", "soilbatt16", 2, 572, 3866, 3, 0, ECO_DPT_9, false, false, 0, 5693},
    {"soil_ec_temp16", "soilbatt16", 2, 585, 3953, 3, 0, ECO_DPT_9, false, false, 0, 5519},
    {"soil_ec16", "soilbatt16", 2, 598, 4040, 3, 0, ECO_DPT_14, false, false, 0, 5606},
    {"tf_ch1", "tf_batt1", 2, 611, 4127, 20, 0, ECO_DPT_9, false, false, 1, 5780},
    {"tf_ch2", "tf_batt2", 2, 624, 4214, 20, 0, ECO_DPT_9, false, false, 1, 5780},
    {"tf_ch3", "tf_batt3", 2, 637, 4301, 20, 0, ECO_DPT_9, false, false, 1, 5780},
    {"tf_ch4", "tf_batt4", 2, 650, 4388, 20, 0, ECO_DPT_9, false, false, 1, 5780},
    {"tf_ch5", "tf_batt5", 2, 663, 4475, 20, 0, ECO_DPT_9, false, false, 1, 5780},
    {"tf_ch6", "tf_batt6", 2, 676, 4562, 20, 0, ECO_DPT_9, false, false, 1, 5780},
    {"tf_ch7", "tf_batt7", 2, 689, 4649, 20, 0, ECO_DPT_9, false, false, 1, 5780},
    {"tf_ch8", "tf_batt8", 2, 702, 4736, 20, 0, ECO_DPT_9, false, false, 1, 5780},
    {"leafwetness_ch1", "leaf_batt1", 2, 715, 4823, 29, 0, ECO_DPT_9, false, false, 2, 5867},
    {"leafwetness_ch2", "leaf_batt2", 2, 728, 4910, 29, 0, ECO_DPT_9, false, false, 2, 5867},
    {"leafwetness_ch3", "leaf_batt3", 2, 741, 4997, 29, 0, ECO_DPT_9, false, false, 2, 5867},
    {"leafwetness_ch4", "leaf_batt4", 2, 754, 5084, 29, 0, ECO_DPT_9, false, false, 2, 5867},
    {"leafwetness_ch5", "leaf_batt5", 2, 767, 5171, 29, 0, ECO_DPT_9, false, false, 2, 5867},
    {"leafwetness_ch6", "leaf_batt6", 2, 780, 5258, 29, 0, ECO_DPT_9, false, false, 2, 5867},
    {"leafwetness_ch7", "leaf_batt7", 2, 793, 5345, 29, 0, ECO_DPT_9, false, false, 2, 5867},
    {"leafwetness_ch8", "leaf_batt8", 2, 806, 5432, 29, 0, ECO_DPT_9, false, false, 2, 5867},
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
        {80, ECO80_KoOffset, ECO80_ParamBlockOffset, 667, 4651},
        {81, ECO81_KoOffset, ECO81_ParamBlockOffset, 624, 4206},
        {82, ECO82_KoOffset, ECO82_ParamBlockOffset, 819, 5519},
    };
    return slots;
}

constexpr uint8_t  ECOIOT_SLOT             = 85;
constexpr uint16_t ECOIOT_KO_OFFSET        = 13000;
constexpr uint8_t  ECOIOT_MAX_GATEWAYS     = 8;
constexpr uint8_t  ECOIOT_DEVS_PER_GW      = 16;
constexpr uint8_t  ECOIOT_KOS_PER_DEV      = 12;
constexpr uint8_t  ECOIOT_BASE_KOS_PER_GW  = 5;
constexpr uint16_t ECOIOT_KO_SINGLE_OFFSET = 200;
constexpr uint16_t ECOIOT_GW_HEADER_BYTES  = 39;
constexpr uint16_t ECOIOT_DEV_STRIDE_BYTES = 50;
constexpr uint16_t ECOIOT_BYTES_PER_GW     = 39 + (16 * 50);
