// AUTO-GENERATED FILE by EcowittBridge-Generator - DO NOT EDIT DIRECTLY
#pragma once
#include <stdint.h>

constexpr uint8_t  ECO_MAX_GATEWAYS     = 4;
constexpr uint8_t  ECO_SLOT_COUNT       = 3;
constexpr uint16_t ECO_SENSOR_COUNT     = 172;
constexpr uint16_t ECO_LUX_ENABLE_OFF   = 123;
constexpr uint16_t ECO_LUX_FACTOR_OFF   = 124;
constexpr uint8_t ECO_LDS_SLOT_IDX = 1;
struct EcoLdsVolParam { uint16_t enableOff; uint16_t factorOff; };
constexpr EcoLdsVolParam ECO_LDS_VOL_PARAMS[4] = {
    {30, 31},
    {35, 36},
    {40, 41},
    {45, 46},
};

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
    {"tempinf", "wh25batt", 0, 3, 128, 105, 0, ECO_DPT_9, false, false, 0, 0},
    {"humidityin", "wh25batt", 0, 16, 219, 105, 0, ECO_DPT_9, false, false, 0, 0},
    {"indoor_dewpoint", "", 0, 29, 310, 105, 120, ECO_DPT_9, true, false, 0, 0},
    {"indoor_abshum", "", 0, 42, 401, 105, 120, ECO_DPT_9, true, false, 0, 0},
    {"indoor_vpd", "", 0, 55, 492, 105, 120, ECO_DPT_9, true, false, 0, 0},
    {"baromrelin", "wh25batt", 0, 68, 583, 105, 0, ECO_DPT_9, false, false, 0, 0},
    {"baromabsin", "wh25batt", 0, 81, 674, 105, 0, ECO_DPT_9, false, false, 0, 0},
    {"tempf", "", 0, 94, 765, 106, 0, ECO_DPT_9, false, false, 0, 0},
    {"humidity", "", 0, 107, 856, 106, 0, ECO_DPT_9, false, false, 0, 0},
    {"outdoor_dewpoint", "", 0, 120, 947, 106, 121, ECO_DPT_9, true, false, 0, 0},
    {"outdoor_abshum", "", 0, 133, 1038, 106, 121, ECO_DPT_9, true, false, 0, 0},
    {"outdoor_vpd", "", 0, 146, 1129, 106, 121, ECO_DPT_9, true, false, 0, 0},
    {"winddir", "", 0, 159, 1220, 107, 0, ECO_DPT_5, false, false, 0, 0},
    {"windspeedmph", "", 0, 172, 1311, 107, 0, ECO_DPT_9, false, false, 0, 0},
    {"windgustmph", "", 0, 185, 1402, 107, 0, ECO_DPT_9, false, false, 0, 0},
    {"maxdailygust", "", 0, 198, 1493, 107, 0, ECO_DPT_9, false, false, 0, 0},
    {"solarradiation", "", 0, 211, 1584, 108, 0, ECO_DPT_9, false, false, 0, 0},
    {"solar_lux", "", 0, 224, 1675, 108, 0, ECO_DPT_9, true, true, 0, 0},
    {"uv", "", 0, 237, 1766, 108, 0, ECO_DPT_9, false, false, 0, 0},
    {"rainratein", "wh40batt", 0, 250, 1857, 109, 0, ECO_DPT_9, false, false, 0, 0},
    {"eventrainin", "wh40batt", 0, 263, 1948, 109, 0, ECO_DPT_14, false, false, 0, 0},
    {"hourlyrainin", "wh40batt", 0, 276, 2039, 109, 0, ECO_DPT_14, false, false, 0, 0},
    {"dailyrainin", "wh40batt", 0, 289, 2130, 109, 0, ECO_DPT_14, false, false, 0, 0},
    {"weeklyrainin", "wh40batt", 0, 302, 2221, 109, 0, ECO_DPT_14, false, false, 0, 0},
    {"monthlyrainin", "wh40batt", 0, 315, 2312, 109, 0, ECO_DPT_14, false, false, 0, 0},
    {"yearlyrainin", "wh40batt", 0, 328, 2403, 109, 0, ECO_DPT_14, false, false, 0, 0},
    {"totalrainin", "wh40batt", 0, 341, 2494, 109, 0, ECO_DPT_14, false, false, 0, 0},
    {"srain_piezo", "", 0, 354, 2585, 110, 0, ECO_DPT_1, false, false, 0, 0},
    {"rrain_piezo", "", 0, 367, 2676, 111, 0, ECO_DPT_9, false, false, 0, 0},
    {"erain_piezo", "", 0, 380, 2767, 111, 0, ECO_DPT_14, false, false, 0, 0},
    {"hrain_piezo", "", 0, 393, 2858, 111, 0, ECO_DPT_14, false, false, 0, 0},
    {"drain_piezo", "", 0, 406, 2949, 111, 0, ECO_DPT_14, false, false, 0, 0},
    {"wrain_piezo", "", 0, 419, 3040, 111, 0, ECO_DPT_14, false, false, 0, 0},
    {"mrain_piezo", "", 0, 432, 3131, 111, 0, ECO_DPT_14, false, false, 0, 0},
    {"yrain_piezo", "", 0, 445, 3222, 111, 0, ECO_DPT_14, false, false, 0, 0},
    {"bgt", "wn38batt", 0, 458, 3313, 112, 0, ECO_DPT_9, false, false, 0, 0},
    {"wbgt", "wn38batt", 0, 471, 3404, 112, 0, ECO_DPT_9, false, false, 0, 0},
    {"lightning_num", "wh57batt", 0, 484, 3495, 113, 0, ECO_DPT_12, false, false, 0, 0},
    {"lightning", "wh57batt", 0, 497, 3586, 113, 0, ECO_DPT_9, false, false, 0, 0},
    {"lightning_time", "wh57batt", 0, 510, 3677, 113, 0, ECO_DPT_19, false, false, 0, 0},
    {"tf_co2", "co2_batt", 0, 511, 3768, 114, 0, ECO_DPT_9, false, false, 0, 0},
    {"humi_co2", "co2_batt", 0, 524, 3859, 114, 0, ECO_DPT_9, false, false, 0, 0},
    {"wh45_dewpoint", "", 0, 537, 3950, 114, 122, ECO_DPT_9, true, false, 0, 0},
    {"wh45_abshum", "", 0, 550, 4041, 114, 122, ECO_DPT_9, true, false, 0, 0},
    {"wh45_vpd", "", 0, 563, 4132, 114, 122, ECO_DPT_9, true, false, 0, 0},
    {"co2", "co2_batt", 0, 576, 4223, 114, 0, ECO_DPT_9, false, false, 0, 0},
    {"pm25_co2", "co2_batt", 0, 589, 4314, 114, 0, ECO_DPT_9, false, false, 0, 0},
    {"pm10_co2", "co2_batt", 0, 602, 4405, 114, 0, ECO_DPT_9, false, false, 0, 0},
    {"leak_ch1", "leakbatt1", 0, 615, 4496, 115, 0, ECO_DPT_1, false, false, 104, 4860},
    {"leak_ch2", "leakbatt2", 0, 628, 4587, 115, 0, ECO_DPT_1, false, false, 104, 4860},
    {"leak_ch3", "leakbatt3", 0, 641, 4678, 115, 0, ECO_DPT_1, false, false, 104, 4860},
    {"leak_ch4", "leakbatt4", 0, 654, 4769, 115, 0, ECO_DPT_1, false, false, 104, 4860},
    {"temp1f", "batt1", 1, 0, 50, 3, 0, ECO_DPT_9, false, false, 0, 5146},
    {"humidity1", "batt1", 1, 13, 141, 3, 0, ECO_DPT_9, false, false, 0, 5237},
    {"wh31_1_dewpoint", "", 1, 26, 232, 3, 22, ECO_DPT_9, true, false, 0, 5328},
    {"wh31_1_abshum", "", 1, 39, 323, 3, 22, ECO_DPT_9, true, false, 0, 5419},
    {"wh31_1_vpd", "", 1, 52, 414, 3, 22, ECO_DPT_9, true, false, 0, 5510},
    {"temp2f", "batt2", 1, 65, 505, 3, 0, ECO_DPT_9, false, false, 0, 5146},
    {"humidity2", "batt2", 1, 78, 596, 3, 0, ECO_DPT_9, false, false, 0, 5237},
    {"wh31_2_dewpoint", "", 1, 91, 687, 3, 23, ECO_DPT_9, true, false, 0, 5328},
    {"wh31_2_abshum", "", 1, 104, 778, 3, 23, ECO_DPT_9, true, false, 0, 5419},
    {"wh31_2_vpd", "", 1, 117, 869, 3, 23, ECO_DPT_9, true, false, 0, 5510},
    {"temp3f", "batt3", 1, 130, 960, 3, 0, ECO_DPT_9, false, false, 0, 5146},
    {"humidity3", "batt3", 1, 143, 1051, 3, 0, ECO_DPT_9, false, false, 0, 5237},
    {"wh31_3_dewpoint", "", 1, 156, 1142, 3, 24, ECO_DPT_9, true, false, 0, 5328},
    {"wh31_3_abshum", "", 1, 169, 1233, 3, 24, ECO_DPT_9, true, false, 0, 5419},
    {"wh31_3_vpd", "", 1, 182, 1324, 3, 24, ECO_DPT_9, true, false, 0, 5510},
    {"temp4f", "batt4", 1, 195, 1415, 3, 0, ECO_DPT_9, false, false, 0, 5146},
    {"humidity4", "batt4", 1, 208, 1506, 3, 0, ECO_DPT_9, false, false, 0, 5237},
    {"wh31_4_dewpoint", "", 1, 221, 1597, 3, 25, ECO_DPT_9, true, false, 0, 5328},
    {"wh31_4_abshum", "", 1, 234, 1688, 3, 25, ECO_DPT_9, true, false, 0, 5419},
    {"wh31_4_vpd", "", 1, 247, 1779, 3, 25, ECO_DPT_9, true, false, 0, 5510},
    {"temp5f", "batt5", 1, 260, 1870, 3, 0, ECO_DPT_9, false, false, 0, 5146},
    {"humidity5", "batt5", 1, 273, 1961, 3, 0, ECO_DPT_9, false, false, 0, 5237},
    {"wh31_5_dewpoint", "", 1, 286, 2052, 3, 26, ECO_DPT_9, true, false, 0, 5328},
    {"wh31_5_abshum", "", 1, 299, 2143, 3, 26, ECO_DPT_9, true, false, 0, 5419},
    {"wh31_5_vpd", "", 1, 312, 2234, 3, 26, ECO_DPT_9, true, false, 0, 5510},
    {"temp6f", "batt6", 1, 325, 2325, 3, 0, ECO_DPT_9, false, false, 0, 5146},
    {"humidity6", "batt6", 1, 338, 2416, 3, 0, ECO_DPT_9, false, false, 0, 5237},
    {"wh31_6_dewpoint", "", 1, 351, 2507, 3, 27, ECO_DPT_9, true, false, 0, 5328},
    {"wh31_6_abshum", "", 1, 364, 2598, 3, 27, ECO_DPT_9, true, false, 0, 5419},
    {"wh31_6_vpd", "", 1, 377, 2689, 3, 27, ECO_DPT_9, true, false, 0, 5510},
    {"temp7f", "batt7", 1, 390, 2780, 3, 0, ECO_DPT_9, false, false, 0, 5146},
    {"humidity7", "batt7", 1, 403, 2871, 3, 0, ECO_DPT_9, false, false, 0, 5237},
    {"wh31_7_dewpoint", "", 1, 416, 2962, 3, 28, ECO_DPT_9, true, false, 0, 5328},
    {"wh31_7_abshum", "", 1, 429, 3053, 3, 28, ECO_DPT_9, true, false, 0, 5419},
    {"wh31_7_vpd", "", 1, 442, 3144, 3, 28, ECO_DPT_9, true, false, 0, 5510},
    {"temp8f", "batt8", 1, 455, 3235, 3, 0, ECO_DPT_9, false, false, 0, 5146},
    {"humidity8", "batt8", 1, 468, 3326, 3, 0, ECO_DPT_9, false, false, 0, 5237},
    {"wh31_8_dewpoint", "", 1, 481, 3417, 3, 29, ECO_DPT_9, true, false, 0, 5328},
    {"wh31_8_abshum", "", 1, 494, 3508, 3, 29, ECO_DPT_9, true, false, 0, 5419},
    {"wh31_8_vpd", "", 1, 507, 3599, 3, 29, ECO_DPT_9, true, false, 0, 5510},
    {"pm25_ch1", "pm25batt1", 1, 520, 3690, 12, 0, ECO_DPT_9, false, false, 1, 5601},
    {"pm25_ch2", "pm25batt2", 1, 533, 3781, 12, 0, ECO_DPT_9, false, false, 1, 5601},
    {"pm25_ch3", "pm25batt3", 1, 546, 3872, 12, 0, ECO_DPT_9, false, false, 1, 5601},
    {"pm25_ch4", "pm25batt4", 1, 559, 3963, 12, 0, ECO_DPT_9, false, false, 1, 5601},
    {"air_ch1", "ldsbatt1", 1, 572, 4054, 17, 0, ECO_DPT_14, false, false, 2, 5692},
    {"depth_ch1", "ldsbatt1", 1, 585, 4145, 17, 0, ECO_DPT_14, false, false, 2, 5783},
    {"lds_vol_ch1", "", 1, 598, 4236, 17, 0, ECO_DPT_14, true, false, 2, 5874},
    {"air_ch2", "ldsbatt2", 1, 611, 4327, 17, 0, ECO_DPT_14, false, false, 2, 5692},
    {"depth_ch2", "ldsbatt2", 1, 624, 4418, 17, 0, ECO_DPT_14, false, false, 2, 5783},
    {"lds_vol_ch2", "", 1, 637, 4509, 17, 0, ECO_DPT_14, true, false, 2, 5874},
    {"air_ch3", "ldsbatt3", 1, 650, 4600, 17, 0, ECO_DPT_14, false, false, 2, 5692},
    {"depth_ch3", "ldsbatt3", 1, 663, 4691, 17, 0, ECO_DPT_14, false, false, 2, 5783},
    {"lds_vol_ch3", "", 1, 676, 4782, 17, 0, ECO_DPT_14, true, false, 2, 5874},
    {"air_ch4", "ldsbatt4", 1, 689, 4873, 17, 0, ECO_DPT_14, false, false, 2, 5692},
    {"depth_ch4", "ldsbatt4", 1, 702, 4964, 17, 0, ECO_DPT_14, false, false, 2, 5783},
    {"lds_vol_ch4", "", 1, 715, 5055, 17, 0, ECO_DPT_14, true, false, 2, 5874},
    {"soilmoisture1", "soilbatt1", 2, 0, 38, 3, 0, ECO_DPT_9, false, false, 0, 5862},
    {"soil_ec_temp1", "soilbatt1", 2, 13, 129, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec1", "soilbatt1", 2, 26, 220, 3, 0, ECO_DPT_14, false, false, 0, 6044},
    {"soilmoisture2", "soilbatt2", 2, 39, 311, 3, 0, ECO_DPT_9, false, false, 0, 5862},
    {"soil_ec_temp2", "soilbatt2", 2, 52, 402, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec2", "soilbatt2", 2, 65, 493, 3, 0, ECO_DPT_14, false, false, 0, 6044},
    {"soilmoisture3", "soilbatt3", 2, 78, 584, 3, 0, ECO_DPT_9, false, false, 0, 5862},
    {"soil_ec_temp3", "soilbatt3", 2, 91, 675, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec3", "soilbatt3", 2, 104, 766, 3, 0, ECO_DPT_14, false, false, 0, 6044},
    {"soilmoisture4", "soilbatt4", 2, 117, 857, 3, 0, ECO_DPT_9, false, false, 0, 5862},
    {"soil_ec_temp4", "soilbatt4", 2, 130, 948, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec4", "soilbatt4", 2, 143, 1039, 3, 0, ECO_DPT_14, false, false, 0, 6044},
    {"soilmoisture5", "soilbatt5", 2, 156, 1130, 3, 0, ECO_DPT_9, false, false, 0, 5862},
    {"soil_ec_temp5", "soilbatt5", 2, 169, 1221, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec5", "soilbatt5", 2, 182, 1312, 3, 0, ECO_DPT_14, false, false, 0, 6044},
    {"soilmoisture6", "soilbatt6", 2, 195, 1403, 3, 0, ECO_DPT_9, false, false, 0, 5862},
    {"soil_ec_temp6", "soilbatt6", 2, 208, 1494, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec6", "soilbatt6", 2, 221, 1585, 3, 0, ECO_DPT_14, false, false, 0, 6044},
    {"soilmoisture7", "soilbatt7", 2, 234, 1676, 3, 0, ECO_DPT_9, false, false, 0, 5862},
    {"soil_ec_temp7", "soilbatt7", 2, 247, 1767, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec7", "soilbatt7", 2, 260, 1858, 3, 0, ECO_DPT_14, false, false, 0, 6044},
    {"soilmoisture8", "soilbatt8", 2, 273, 1949, 3, 0, ECO_DPT_9, false, false, 0, 5862},
    {"soil_ec_temp8", "soilbatt8", 2, 286, 2040, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec8", "soilbatt8", 2, 299, 2131, 3, 0, ECO_DPT_14, false, false, 0, 6044},
    {"soilmoisture9", "soilbatt9", 2, 312, 2222, 3, 0, ECO_DPT_9, false, false, 0, 5862},
    {"soil_ec_temp9", "soilbatt9", 2, 325, 2313, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec9", "soilbatt9", 2, 338, 2404, 3, 0, ECO_DPT_14, false, false, 0, 6044},
    {"soilmoisture10", "soilbatt10", 2, 351, 2495, 3, 0, ECO_DPT_9, false, false, 0, 5862},
    {"soil_ec_temp10", "soilbatt10", 2, 364, 2586, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec10", "soilbatt10", 2, 377, 2677, 3, 0, ECO_DPT_14, false, false, 0, 6044},
    {"soilmoisture11", "soilbatt11", 2, 390, 2768, 3, 0, ECO_DPT_9, false, false, 0, 5862},
    {"soil_ec_temp11", "soilbatt11", 2, 403, 2859, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec11", "soilbatt11", 2, 416, 2950, 3, 0, ECO_DPT_14, false, false, 0, 6044},
    {"soilmoisture12", "soilbatt12", 2, 429, 3041, 3, 0, ECO_DPT_9, false, false, 0, 5862},
    {"soil_ec_temp12", "soilbatt12", 2, 442, 3132, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec12", "soilbatt12", 2, 455, 3223, 3, 0, ECO_DPT_14, false, false, 0, 6044},
    {"soilmoisture13", "soilbatt13", 2, 468, 3314, 3, 0, ECO_DPT_9, false, false, 0, 5862},
    {"soil_ec_temp13", "soilbatt13", 2, 481, 3405, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec13", "soilbatt13", 2, 494, 3496, 3, 0, ECO_DPT_14, false, false, 0, 6044},
    {"soilmoisture14", "soilbatt14", 2, 507, 3587, 3, 0, ECO_DPT_9, false, false, 0, 5862},
    {"soil_ec_temp14", "soilbatt14", 2, 520, 3678, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec14", "soilbatt14", 2, 533, 3769, 3, 0, ECO_DPT_14, false, false, 0, 6044},
    {"soilmoisture15", "soilbatt15", 2, 546, 3860, 3, 0, ECO_DPT_9, false, false, 0, 5862},
    {"soil_ec_temp15", "soilbatt15", 2, 559, 3951, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec15", "soilbatt15", 2, 572, 4042, 3, 0, ECO_DPT_14, false, false, 0, 6044},
    {"soilmoisture16", "soilbatt16", 2, 585, 4133, 3, 0, ECO_DPT_9, false, false, 0, 5862},
    {"soil_ec_temp16", "soilbatt16", 2, 598, 4224, 3, 0, ECO_DPT_9, false, false, 0, 5953},
    {"soil_ec16", "soilbatt16", 2, 611, 4315, 3, 0, ECO_DPT_14, false, false, 0, 6044},
    {"tf_ch1", "tf_batt1", 2, 624, 4406, 20, 0, ECO_DPT_9, false, false, 1, 6135},
    {"tf_ch2", "tf_batt2", 2, 637, 4497, 20, 0, ECO_DPT_9, false, false, 1, 6135},
    {"tf_ch3", "tf_batt3", 2, 650, 4588, 20, 0, ECO_DPT_9, false, false, 1, 6135},
    {"tf_ch4", "tf_batt4", 2, 663, 4679, 20, 0, ECO_DPT_9, false, false, 1, 6135},
    {"tf_ch5", "tf_batt5", 2, 676, 4770, 20, 0, ECO_DPT_9, false, false, 1, 6135},
    {"tf_ch6", "tf_batt6", 2, 689, 4861, 20, 0, ECO_DPT_9, false, false, 1, 6135},
    {"tf_ch7", "tf_batt7", 2, 702, 4952, 20, 0, ECO_DPT_9, false, false, 1, 6135},
    {"tf_ch8", "tf_batt8", 2, 715, 5043, 20, 0, ECO_DPT_9, false, false, 1, 6135},
    {"leafwetness_ch1", "leaf_batt1", 2, 728, 5134, 29, 0, ECO_DPT_9, false, false, 2, 6226},
    {"leafwetness_ch2", "leaf_batt2", 2, 741, 5225, 29, 0, ECO_DPT_9, false, false, 2, 6226},
    {"leafwetness_ch3", "leaf_batt3", 2, 754, 5316, 29, 0, ECO_DPT_9, false, false, 2, 6226},
    {"leafwetness_ch4", "leaf_batt4", 2, 767, 5407, 29, 0, ECO_DPT_9, false, false, 2, 6226},
    {"leafwetness_ch5", "leaf_batt5", 2, 780, 5498, 29, 0, ECO_DPT_9, false, false, 2, 6226},
    {"leafwetness_ch6", "leaf_batt6", 2, 793, 5589, 29, 0, ECO_DPT_9, false, false, 2, 6226},
    {"leafwetness_ch7", "leaf_batt7", 2, 806, 5680, 29, 0, ECO_DPT_9, false, false, 2, 6226},
    {"leafwetness_ch8", "leaf_batt8", 2, 819, 5771, 29, 0, ECO_DPT_9, false, false, 2, 6226},
};

constexpr uint16_t ECO_CLIMATE_COUNT = 11;
constexpr EcoClimatePair ECO_CLIMATE_PAIRS[] = {
    {"indoor", "tempinf", "humidityin", "indoor_dewpoint", "indoor_abshum", "indoor_vpd", 0, 120},
    {"outdoor", "tempf", "humidity", "outdoor_dewpoint", "outdoor_abshum", "outdoor_vpd", 0, 121},
    {"wh45", "tf_co2", "humi_co2", "wh45_dewpoint", "wh45_abshum", "wh45_vpd", 0, 122},
    {"wh31_1", "temp1f", "humidity1", "wh31_1_dewpoint", "wh31_1_abshum", "wh31_1_vpd", 1, 22},
    {"wh31_2", "temp2f", "humidity2", "wh31_2_dewpoint", "wh31_2_abshum", "wh31_2_vpd", 1, 23},
    {"wh31_3", "temp3f", "humidity3", "wh31_3_dewpoint", "wh31_3_abshum", "wh31_3_vpd", 1, 24},
    {"wh31_4", "temp4f", "humidity4", "wh31_4_dewpoint", "wh31_4_abshum", "wh31_4_vpd", 1, 25},
    {"wh31_5", "temp5f", "humidity5", "wh31_5_dewpoint", "wh31_5_abshum", "wh31_5_vpd", 1, 26},
    {"wh31_6", "temp6f", "humidity6", "wh31_6_dewpoint", "wh31_6_abshum", "wh31_6_vpd", 1, 27},
    {"wh31_7", "temp7f", "humidity7", "wh31_7_dewpoint", "wh31_7_abshum", "wh31_7_vpd", 1, 28},
    {"wh31_8", "temp8f", "humidity8", "wh31_8_dewpoint", "wh31_8_abshum", "wh31_8_vpd", 1, 29},
};

constexpr uint8_t  ECO_SUB_CH_PER_GW    = 3;
constexpr uint32_t ECO_BYTES_PER_SUB_CH = 6317;

inline const EcoSlotInfo* getEcoSlots() {
    static const EcoSlotInfo slots[] = {
        {80, ECO80_KoOffset, ECO80_ParamBlockOffset, 667, 4951},
        {81, ECO81_KoOffset, ECO81_ParamBlockOffset, 728, 5965},
        {82, ECO82_KoOffset, ECO82_ParamBlockOffset, 832, 6317},
    };
    return slots;
}
