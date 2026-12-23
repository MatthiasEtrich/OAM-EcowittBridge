// AUTO-GENERATED FILE by EcowittBridge-Generator - DO NOT EDIT DIRECTLY
#pragma once
#include <stdint.h>

constexpr uint8_t  ECO_MAX_GATEWAYS     = 4;
constexpr uint8_t  ECO_SLOT_COUNT       = 3;
constexpr uint16_t ECO_DEVICE_COUNT     = 65;
constexpr uint16_t ECO_SENSOR_COUNT     = 176;
constexpr uint16_t ECO_LUX_ENABLE_OFF   = 203;
constexpr uint16_t ECO_LUX_FACTOR_OFF   = 204;
constexpr uint8_t  ECO_LDS_SLOT_IDX     = 1;
struct EcoLdsVolParam { uint16_t enableOff; uint16_t factorOff; };
constexpr EcoLdsVolParam ECO_LDS_VOL_PARAMS[4] = {
    {94, 95},
    {99, 100},
    {104, 105},
    {109, 110},
};
constexpr uint16_t ECO_LOOPDELAY_MS        = 250;  // reduce loops/s to 4

constexpr uint8_t  ECOIOT_SLOT             = 85;
constexpr uint16_t ECOIOT_KO_OFFSET        = 13000;
constexpr uint8_t  ECOIOT_MAX_GATEWAYS     = 8;
constexpr uint8_t  ECOIOT_DEVS_PER_GW      = 16;
constexpr uint8_t  ECOIOT_KOS_PER_DEV      = 18;
constexpr uint8_t  ECOIOT_BASE_KOS_PER_GW  = 6;
constexpr uint16_t ECOIOT_KO_SINGLE_OFFSET = 300;
constexpr uint16_t ECOIOT_GW_HEADER_BYTES  = 42;
constexpr uint16_t ECOIOT_DEV_STRIDE_BYTES = 76;
constexpr uint16_t ECOIOT_BYTES_PER_GW     = 1258;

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
    KO_SW2_LOCK   = 4,
    KO_EMA        = 5,
    KO_AVG        = 6,
    KO_PARAM_MIN  = 7,
    KO_PARAM_MAX  = 8,
    KO_PARAM_RATE = 9,
    KO_PARAM_RWIN = 10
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

struct EcoDeviceEntry {
    const char* deviceId;
    const char* name;
    const char* battKey;
    const char* watchKey;
    uint16_t    relMemOffset;
    uint16_t    koBatt;
    uint16_t    koTimeout;
    bool        hasCapVolt;
    uint16_t    koCapVolt;
    uint8_t     slotIdx;
};

constexpr EcoDeviceEntry ECO_DEVICES[] = {
    {"gw_base", "Basisstation / Gateway (WH25)", "wh25batt", "tempinf", 104, 3, 4, false, 0, 0},
    {"arr_ws90", "WS90 Sensor-Array", "wh90batt", "windspeedmph", 108, 5, 6, true, 7, 0},
    {"arr_ws80", "WS80 Sensor-Array", "wh80batt", "windspeedmph", 112, 8, 9, false, 0, 0},
    {"arr_ws85", "WS85 Sensor-Array", "wh85batt", "windspeedmph", 116, 10, 11, false, 0, 0},
    {"arr_ws69", "WS69 Sensor-Array", "wh69batt", "windspeedmph", 120, 12, 13, false, 0, 0},
    {"arr_ws68", "WS68 Anemometer", "wh68batt", "windspeedmph", 124, 14, 15, false, 0, 0},
    {"arr_wn64", "WN64 Sensor-Array", "wn64batt", "tempf", 128, 16, 17, false, 0, 0},
    {"dev_wh32", "WH32 Außensensor", "wh32batt", "tempf", 132, 18, 19, false, 0, 0},
    {"dev_wh40", "WH40 Regenmesser", "wh40batt", "rainratein", 136, 20, 21, false, 0, 0},
    {"dev_wh45", "WH45/46 Luftqualität", "co2_batt", "co2", 140, 22, 23, false, 0, 0},
    {"dev_wh57", "WH57 Blitzsensor", "wh57batt", "lightning_num", 144, 24, 25, false, 0, 0},
    {"dev_wn38", "WN38 Hitzestress-Sensor", "wn38batt", "bgt", 148, 26, 27, false, 0, 0},
    {"dev_wqt01", "WQT01 Wassergüte-Sensor", "wqtbatt", "wqt_tempf", 152, 28, 29, false, 0, 0},
    {"dev_wh55_1", "WH55 K1 Leckagesensor", "leakbatt1", "leak_ch1", 156, 30, 31, false, 0, 0},
    {"dev_wh55_2", "WH55 K2 Leckagesensor", "leakbatt2", "leak_ch2", 160, 32, 33, false, 0, 0},
    {"dev_wh55_3", "WH55 K3 Leckagesensor", "leakbatt3", "leak_ch3", 164, 34, 35, false, 0, 0},
    {"dev_wh55_4", "WH55 K4 Leckagesensor", "leakbatt4", "leak_ch4", 168, 36, 37, false, 0, 0},
    {"dev_wh31_1", "WH31 K1 Sensor", "batt1", "temp1f", 0, 0, 1, false, 0, 1},
    {"dev_wh31_2", "WH31 K2 Sensor", "batt2", "temp2f", 4, 2, 3, false, 0, 1},
    {"dev_wh31_3", "WH31 K3 Sensor", "batt3", "temp3f", 8, 4, 5, false, 0, 1},
    {"dev_wh31_4", "WH31 K4 Sensor", "batt4", "temp4f", 12, 6, 7, false, 0, 1},
    {"dev_wh31_5", "WH31 K5 Sensor", "batt5", "temp5f", 16, 8, 9, false, 0, 1},
    {"dev_wh31_6", "WH31 K6 Sensor", "batt6", "temp6f", 20, 10, 11, false, 0, 1},
    {"dev_wh31_7", "WH31 K7 Sensor", "batt7", "temp7f", 24, 12, 13, false, 0, 1},
    {"dev_wh31_8", "WH31 K8 Sensor", "batt8", "temp8f", 28, 14, 15, false, 0, 1},
    {"dev_wh41_1", "WH41/43 K1 Feinstaub", "pm25batt1", "pm25_ch1", 32, 16, 17, false, 0, 1},
    {"dev_wh41_2", "WH41/43 K2 Feinstaub", "pm25batt2", "pm25_ch2", 36, 18, 19, false, 0, 1},
    {"dev_wh41_3", "WH41/43 K3 Feinstaub", "pm25batt3", "pm25_ch3", 40, 20, 21, false, 0, 1},
    {"dev_wh41_4", "WH41/43 K4 Feinstaub", "pm25batt4", "pm25_ch4", 44, 22, 23, false, 0, 1},
    {"dev_lds_1", "LDS01 K1 Distanzsensor", "ldsbatt1", "air_ch1", 48, 24, 25, false, 0, 1},
    {"dev_lds_2", "LDS01 K2 Distanzsensor", "ldsbatt2", "air_ch2", 52, 26, 27, false, 0, 1},
    {"dev_lds_3", "LDS01 K3 Distanzsensor", "ldsbatt3", "air_ch3", 56, 28, 29, false, 0, 1},
    {"dev_lds_4", "LDS01 K4 Distanzsensor", "ldsbatt4", "air_ch4", 60, 30, 31, false, 0, 1},
    {"dev_soil_1", "Boden K1 Sensor", "soilbatt1", "soilmoisture1", 0, 0, 1, false, 0, 2},
    {"dev_soil_2", "Boden K2 Sensor", "soilbatt2", "soilmoisture2", 4, 2, 3, false, 0, 2},
    {"dev_soil_3", "Boden K3 Sensor", "soilbatt3", "soilmoisture3", 8, 4, 5, false, 0, 2},
    {"dev_soil_4", "Boden K4 Sensor", "soilbatt4", "soilmoisture4", 12, 6, 7, false, 0, 2},
    {"dev_soil_5", "Boden K5 Sensor", "soilbatt5", "soilmoisture5", 16, 8, 9, false, 0, 2},
    {"dev_soil_6", "Boden K6 Sensor", "soilbatt6", "soilmoisture6", 20, 10, 11, false, 0, 2},
    {"dev_soil_7", "Boden K7 Sensor", "soilbatt7", "soilmoisture7", 24, 12, 13, false, 0, 2},
    {"dev_soil_8", "Boden K8 Sensor", "soilbatt8", "soilmoisture8", 28, 14, 15, false, 0, 2},
    {"dev_soil_9", "Boden K9 Sensor", "soilbatt9", "soilmoisture9", 32, 16, 17, false, 0, 2},
    {"dev_soil_10", "Boden K10 Sensor", "soilbatt10", "soilmoisture10", 36, 18, 19, false, 0, 2},
    {"dev_soil_11", "Boden K11 Sensor", "soilbatt11", "soilmoisture11", 40, 20, 21, false, 0, 2},
    {"dev_soil_12", "Boden K12 Sensor", "soilbatt12", "soilmoisture12", 44, 22, 23, false, 0, 2},
    {"dev_soil_13", "Boden K13 Sensor", "soilbatt13", "soilmoisture13", 48, 24, 25, false, 0, 2},
    {"dev_soil_14", "Boden K14 Sensor", "soilbatt14", "soilmoisture14", 52, 26, 27, false, 0, 2},
    {"dev_soil_15", "Boden K15 Sensor", "soilbatt15", "soilmoisture15", 56, 28, 29, false, 0, 2},
    {"dev_soil_16", "Boden K16 Sensor", "soilbatt16", "soilmoisture16", 60, 30, 31, false, 0, 2},
    {"dev_wn34_1", "WN34 K1 Temperaturfühler", "tf_batt1", "tf_ch1", 64, 32, 33, false, 0, 2},
    {"dev_wn34_2", "WN34 K2 Temperaturfühler", "tf_batt2", "tf_ch2", 68, 34, 35, false, 0, 2},
    {"dev_wn34_3", "WN34 K3 Temperaturfühler", "tf_batt3", "tf_ch3", 72, 36, 37, false, 0, 2},
    {"dev_wn34_4", "WN34 K4 Temperaturfühler", "tf_batt4", "tf_ch4", 76, 38, 39, false, 0, 2},
    {"dev_wn34_5", "WN34 K5 Temperaturfühler", "tf_batt5", "tf_ch5", 80, 40, 41, false, 0, 2},
    {"dev_wn34_6", "WN34 K6 Temperaturfühler", "tf_batt6", "tf_ch6", 84, 42, 43, false, 0, 2},
    {"dev_wn34_7", "WN34 K7 Temperaturfühler", "tf_batt7", "tf_ch7", 88, 44, 45, false, 0, 2},
    {"dev_wn34_8", "WN34 K8 Temperaturfühler", "tf_batt8", "tf_ch8", 92, 46, 47, false, 0, 2},
    {"dev_wn35_1", "WN35 K1 Blattfeuchtesensor", "leaf_batt1", "leafwetness_ch1", 96, 48, 49, false, 0, 2},
    {"dev_wn35_2", "WN35 K2 Blattfeuchtesensor", "leaf_batt2", "leafwetness_ch2", 100, 50, 51, false, 0, 2},
    {"dev_wn35_3", "WN35 K3 Blattfeuchtesensor", "leaf_batt3", "leafwetness_ch3", 104, 52, 53, false, 0, 2},
    {"dev_wn35_4", "WN35 K4 Blattfeuchtesensor", "leaf_batt4", "leafwetness_ch4", 108, 54, 55, false, 0, 2},
    {"dev_wn35_5", "WN35 K5 Blattfeuchtesensor", "leaf_batt5", "leafwetness_ch5", 112, 56, 57, false, 0, 2},
    {"dev_wn35_6", "WN35 K6 Blattfeuchtesensor", "leaf_batt6", "leafwetness_ch6", 116, 58, 59, false, 0, 2},
    {"dev_wn35_7", "WN35 K7 Blattfeuchtesensor", "leaf_batt7", "leafwetness_ch7", 120, 60, 61, false, 0, 2},
    {"dev_wn35_8", "WN35 K8 Blattfeuchtesensor", "leaf_batt8", "leafwetness_ch8", 124, 62, 63, false, 0, 2},
};

struct EcoSensorEntry {
    const char* key;
    int16_t     deviceIdx;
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
    {"tempinf", 0, 0, 38, 208, 183, 0, ECO_DPT_9, false, false, 0, 0},
    {"humidityin", 0, 0, 49, 296, 183, 0, ECO_DPT_9, false, false, 0, 0},
    {"indoor_dewpoint", -1, 0, 60, 384, 183, 201, ECO_DPT_9, true, false, 0, 0},
    {"indoor_abshum", -1, 0, 71, 472, 183, 201, ECO_DPT_9, true, false, 0, 0},
    {"indoor_vpd", -1, 0, 82, 560, 183, 201, ECO_DPT_9, true, false, 0, 0},
    {"baromrelin", 0, 0, 93, 648, 183, 0, ECO_DPT_9, false, false, 0, 0},
    {"baromabsin", 0, 0, 104, 736, 183, 0, ECO_DPT_9, false, false, 0, 0},
    {"tempf", -1, 0, 115, 824, 184, 0, ECO_DPT_9, false, false, 0, 0},
    {"humidity", -1, 0, 126, 912, 184, 0, ECO_DPT_9, false, false, 0, 0},
    {"outdoor_dewpoint", -1, 0, 137, 1000, 184, 200, ECO_DPT_9, true, false, 0, 0},
    {"outdoor_abshum", -1, 0, 148, 1088, 184, 200, ECO_DPT_9, true, false, 0, 0},
    {"outdoor_vpd", -1, 0, 159, 1176, 184, 200, ECO_DPT_9, true, false, 0, 0},
    {"winddir", -1, 0, 170, 1264, 185, 0, ECO_DPT_5, false, false, 0, 0},
    {"windspeedmph", -1, 0, 181, 1352, 186, 0, ECO_DPT_9, false, false, 0, 0},
    {"windgustmph", -1, 0, 192, 1440, 186, 0, ECO_DPT_9, false, false, 0, 0},
    {"maxdailygust", -1, 0, 203, 1528, 185, 0, ECO_DPT_9, false, false, 0, 0},
    {"solarradiation", -1, 0, 214, 1616, 187, 0, ECO_DPT_9, false, false, 0, 0},
    {"solar_lux", -1, 0, 225, 1704, 187, 0, ECO_DPT_9, true, true, 0, 0},
    {"uv", -1, 0, 236, 1792, 187, 0, ECO_DPT_9, false, false, 0, 0},
    {"rainratein", -1, 0, 247, 1880, 188, 0, ECO_DPT_9, false, false, 0, 0},
    {"eventrainin", -1, 0, 258, 1968, 188, 0, ECO_DPT_14, false, false, 0, 0},
    {"hourlyrainin", -1, 0, 269, 2056, 188, 0, ECO_DPT_14, false, false, 0, 0},
    {"dailyrainin", -1, 0, 280, 2144, 188, 0, ECO_DPT_14, false, false, 0, 0},
    {"weeklyrainin", -1, 0, 291, 2232, 188, 0, ECO_DPT_14, false, false, 0, 0},
    {"monthlyrainin", -1, 0, 302, 2320, 188, 0, ECO_DPT_14, false, false, 0, 0},
    {"yearlyrainin", -1, 0, 313, 2408, 188, 0, ECO_DPT_14, false, false, 0, 0},
    {"totalrainin", -1, 0, 324, 2496, 188, 0, ECO_DPT_14, false, false, 0, 0},
    {"srain_piezo", -1, 0, 335, 2584, 189, 0, ECO_DPT_1, false, false, 0, 0},
    {"rrain_piezo", -1, 0, 346, 2672, 190, 0, ECO_DPT_9, false, false, 0, 0},
    {"erain_piezo", -1, 0, 357, 2760, 190, 0, ECO_DPT_14, false, false, 0, 0},
    {"hrain_piezo", -1, 0, 368, 2848, 190, 0, ECO_DPT_14, false, false, 0, 0},
    {"drain_piezo", -1, 0, 379, 2936, 190, 0, ECO_DPT_14, false, false, 0, 0},
    {"wrain_piezo", -1, 0, 390, 3024, 190, 0, ECO_DPT_14, false, false, 0, 0},
    {"mrain_piezo", -1, 0, 401, 3112, 190, 0, ECO_DPT_14, false, false, 0, 0},
    {"yrain_piezo", -1, 0, 412, 3200, 190, 0, ECO_DPT_14, false, false, 0, 0},
    {"bgt", 11, 0, 423, 3288, 191, 0, ECO_DPT_9, false, false, 0, 0},
    {"wbgt", 11, 0, 434, 3376, 191, 0, ECO_DPT_9, false, false, 0, 0},
    {"lightning_num", 10, 0, 445, 3464, 192, 0, ECO_DPT_12, false, false, 0, 0},
    {"lightning", 10, 0, 456, 3552, 192, 0, ECO_DPT_9, false, false, 0, 0},
    {"lightning_time", 10, 0, 467, 3640, 192, 0, ECO_DPT_19, false, false, 0, 0},
    {"tf_co2", 9, 0, 468, 3728, 193, 0, ECO_DPT_9, false, false, 0, 0},
    {"humi_co2", 9, 0, 479, 3816, 193, 0, ECO_DPT_9, false, false, 0, 0},
    {"co2_dewpoint", -1, 0, 490, 3904, 193, 202, ECO_DPT_9, true, false, 0, 0},
    {"co2_abshum", -1, 0, 501, 3992, 193, 202, ECO_DPT_9, true, false, 0, 0},
    {"co2_vpd", -1, 0, 512, 4080, 193, 202, ECO_DPT_9, true, false, 0, 0},
    {"co2", 9, 0, 523, 4168, 193, 0, ECO_DPT_9, false, false, 0, 0},
    {"pm25_co2", 9, 0, 534, 4256, 193, 0, ECO_DPT_9, false, false, 0, 0},
    {"pm10_co2", 9, 0, 545, 4344, 193, 0, ECO_DPT_9, false, false, 0, 0},
    {"wqt_tempf", 12, 0, 556, 4432, 194, 0, ECO_DPT_9, false, false, 0, 0},
    {"wqt_ph", 12, 0, 567, 4520, 194, 0, ECO_DPT_9, false, false, 0, 0},
    {"wqt_tds", 12, 0, 578, 4608, 194, 0, ECO_DPT_14, false, false, 0, 0},
    {"wqt_orp", 12, 0, 589, 4696, 194, 0, ECO_DPT_9, false, false, 0, 0},
    {"leak_ch1", 13, 0, 600, 4784, 195, 0, ECO_DPT_1, false, false, 172, 5136},
    {"leak_ch2", 14, 0, 611, 4872, 195, 0, ECO_DPT_1, false, false, 172, 5136},
    {"leak_ch3", 15, 0, 622, 4960, 195, 0, ECO_DPT_1, false, false, 172, 5136},
    {"leak_ch4", 16, 0, 633, 5048, 195, 0, ECO_DPT_1, false, false, 172, 5136},
    {"temp1f", 17, 1, 32, 114, 67, 0, ECO_DPT_9, false, false, 64, 5042},
    {"humidity1", 17, 1, 43, 202, 67, 0, ECO_DPT_9, false, false, 64, 5130},
    {"ch1_dewpoint", -1, 1, 54, 290, 67, 86, ECO_DPT_9, true, false, 64, 5218},
    {"ch1_abshum", -1, 1, 65, 378, 67, 86, ECO_DPT_9, true, false, 64, 5306},
    {"ch1_vpd", -1, 1, 76, 466, 67, 86, ECO_DPT_9, true, false, 64, 5394},
    {"temp2f", 18, 1, 87, 554, 67, 0, ECO_DPT_9, false, false, 64, 5042},
    {"humidity2", 18, 1, 98, 642, 67, 0, ECO_DPT_9, false, false, 64, 5130},
    {"ch2_dewpoint", -1, 1, 109, 730, 67, 87, ECO_DPT_9, true, false, 64, 5218},
    {"ch2_abshum", -1, 1, 120, 818, 67, 87, ECO_DPT_9, true, false, 64, 5306},
    {"ch2_vpd", -1, 1, 131, 906, 67, 87, ECO_DPT_9, true, false, 64, 5394},
    {"temp3f", 19, 1, 142, 994, 67, 0, ECO_DPT_9, false, false, 64, 5042},
    {"humidity3", 19, 1, 153, 1082, 67, 0, ECO_DPT_9, false, false, 64, 5130},
    {"ch3_dewpoint", -1, 1, 164, 1170, 67, 88, ECO_DPT_9, true, false, 64, 5218},
    {"ch3_abshum", -1, 1, 175, 1258, 67, 88, ECO_DPT_9, true, false, 64, 5306},
    {"ch3_vpd", -1, 1, 186, 1346, 67, 88, ECO_DPT_9, true, false, 64, 5394},
    {"temp4f", 20, 1, 197, 1434, 67, 0, ECO_DPT_9, false, false, 64, 5042},
    {"humidity4", 20, 1, 208, 1522, 67, 0, ECO_DPT_9, false, false, 64, 5130},
    {"ch4_dewpoint", -1, 1, 219, 1610, 67, 89, ECO_DPT_9, true, false, 64, 5218},
    {"ch4_abshum", -1, 1, 230, 1698, 67, 89, ECO_DPT_9, true, false, 64, 5306},
    {"ch4_vpd", -1, 1, 241, 1786, 67, 89, ECO_DPT_9, true, false, 64, 5394},
    {"temp5f", 21, 1, 252, 1874, 67, 0, ECO_DPT_9, false, false, 64, 5042},
    {"humidity5", 21, 1, 263, 1962, 67, 0, ECO_DPT_9, false, false, 64, 5130},
    {"ch5_dewpoint", -1, 1, 274, 2050, 67, 90, ECO_DPT_9, true, false, 64, 5218},
    {"ch5_abshum", -1, 1, 285, 2138, 67, 90, ECO_DPT_9, true, false, 64, 5306},
    {"ch5_vpd", -1, 1, 296, 2226, 67, 90, ECO_DPT_9, true, false, 64, 5394},
    {"temp6f", 22, 1, 307, 2314, 67, 0, ECO_DPT_9, false, false, 64, 5042},
    {"humidity6", 22, 1, 318, 2402, 67, 0, ECO_DPT_9, false, false, 64, 5130},
    {"ch6_dewpoint", -1, 1, 329, 2490, 67, 91, ECO_DPT_9, true, false, 64, 5218},
    {"ch6_abshum", -1, 1, 340, 2578, 67, 91, ECO_DPT_9, true, false, 64, 5306},
    {"ch6_vpd", -1, 1, 351, 2666, 67, 91, ECO_DPT_9, true, false, 64, 5394},
    {"temp7f", 23, 1, 362, 2754, 67, 0, ECO_DPT_9, false, false, 64, 5042},
    {"humidity7", 23, 1, 373, 2842, 67, 0, ECO_DPT_9, false, false, 64, 5130},
    {"ch7_dewpoint", -1, 1, 384, 2930, 67, 92, ECO_DPT_9, true, false, 64, 5218},
    {"ch7_abshum", -1, 1, 395, 3018, 67, 92, ECO_DPT_9, true, false, 64, 5306},
    {"ch7_vpd", -1, 1, 406, 3106, 67, 92, ECO_DPT_9, true, false, 64, 5394},
    {"temp8f", 24, 1, 417, 3194, 67, 0, ECO_DPT_9, false, false, 64, 5042},
    {"humidity8", 24, 1, 428, 3282, 67, 0, ECO_DPT_9, false, false, 64, 5130},
    {"ch8_dewpoint", -1, 1, 439, 3370, 67, 93, ECO_DPT_9, true, false, 64, 5218},
    {"ch8_abshum", -1, 1, 450, 3458, 67, 93, ECO_DPT_9, true, false, 64, 5306},
    {"ch8_vpd", -1, 1, 461, 3546, 67, 93, ECO_DPT_9, true, false, 64, 5394},
    {"pm25_ch1", 25, 1, 472, 3634, 76, 0, ECO_DPT_9, false, false, 65, 5482},
    {"pm25_ch2", 26, 1, 483, 3722, 76, 0, ECO_DPT_9, false, false, 65, 5482},
    {"pm25_ch3", 27, 1, 494, 3810, 76, 0, ECO_DPT_9, false, false, 65, 5482},
    {"pm25_ch4", 28, 1, 505, 3898, 76, 0, ECO_DPT_9, false, false, 65, 5482},
    {"air_ch1", 29, 1, 516, 3986, 81, 0, ECO_DPT_14, false, false, 66, 5570},
    {"depth_ch1", 29, 1, 527, 4074, 81, 0, ECO_DPT_14, false, false, 66, 5658},
    {"lds_vol_ch1", -1, 1, 538, 4162, 81, 0, ECO_DPT_14, true, false, 66, 5746},
    {"air_ch2", 30, 1, 549, 4250, 81, 0, ECO_DPT_14, false, false, 66, 5570},
    {"depth_ch2", 30, 1, 560, 4338, 81, 0, ECO_DPT_14, false, false, 66, 5658},
    {"lds_vol_ch2", -1, 1, 571, 4426, 81, 0, ECO_DPT_14, true, false, 66, 5746},
    {"air_ch3", 31, 1, 582, 4514, 81, 0, ECO_DPT_14, false, false, 66, 5570},
    {"depth_ch3", 31, 1, 593, 4602, 81, 0, ECO_DPT_14, false, false, 66, 5658},
    {"lds_vol_ch3", -1, 1, 604, 4690, 81, 0, ECO_DPT_14, true, false, 66, 5746},
    {"air_ch4", 32, 1, 615, 4778, 81, 0, ECO_DPT_14, false, false, 66, 5570},
    {"depth_ch4", 32, 1, 626, 4866, 81, 0, ECO_DPT_14, false, false, 66, 5658},
    {"lds_vol_ch4", -1, 1, 637, 4954, 81, 0, ECO_DPT_14, true, false, 66, 5746},
    {"soilmoisture1", 33, 2, 64, 166, 131, 0, ECO_DPT_9, false, false, 128, 5798},
    {"soil_ec_temp1", 33, 2, 75, 254, 131, 0, ECO_DPT_9, false, false, 128, 5886},
    {"soil_ec1", 33, 2, 86, 342, 131, 0, ECO_DPT_14, false, false, 128, 5974},
    {"soilmoisture2", 34, 2, 97, 430, 131, 0, ECO_DPT_9, false, false, 128, 5798},
    {"soil_ec_temp2", 34, 2, 108, 518, 131, 0, ECO_DPT_9, false, false, 128, 5886},
    {"soil_ec2", 34, 2, 119, 606, 131, 0, ECO_DPT_14, false, false, 128, 5974},
    {"soilmoisture3", 35, 2, 130, 694, 131, 0, ECO_DPT_9, false, false, 128, 5798},
    {"soil_ec_temp3", 35, 2, 141, 782, 131, 0, ECO_DPT_9, false, false, 128, 5886},
    {"soil_ec3", 35, 2, 152, 870, 131, 0, ECO_DPT_14, false, false, 128, 5974},
    {"soilmoisture4", 36, 2, 163, 958, 131, 0, ECO_DPT_9, false, false, 128, 5798},
    {"soil_ec_temp4", 36, 2, 174, 1046, 131, 0, ECO_DPT_9, false, false, 128, 5886},
    {"soil_ec4", 36, 2, 185, 1134, 131, 0, ECO_DPT_14, false, false, 128, 5974},
    {"soilmoisture5", 37, 2, 196, 1222, 131, 0, ECO_DPT_9, false, false, 128, 5798},
    {"soil_ec_temp5", 37, 2, 207, 1310, 131, 0, ECO_DPT_9, false, false, 128, 5886},
    {"soil_ec5", 37, 2, 218, 1398, 131, 0, ECO_DPT_14, false, false, 128, 5974},
    {"soilmoisture6", 38, 2, 229, 1486, 131, 0, ECO_DPT_9, false, false, 128, 5798},
    {"soil_ec_temp6", 38, 2, 240, 1574, 131, 0, ECO_DPT_9, false, false, 128, 5886},
    {"soil_ec6", 38, 2, 251, 1662, 131, 0, ECO_DPT_14, false, false, 128, 5974},
    {"soilmoisture7", 39, 2, 262, 1750, 131, 0, ECO_DPT_9, false, false, 128, 5798},
    {"soil_ec_temp7", 39, 2, 273, 1838, 131, 0, ECO_DPT_9, false, false, 128, 5886},
    {"soil_ec7", 39, 2, 284, 1926, 131, 0, ECO_DPT_14, false, false, 128, 5974},
    {"soilmoisture8", 40, 2, 295, 2014, 131, 0, ECO_DPT_9, false, false, 128, 5798},
    {"soil_ec_temp8", 40, 2, 306, 2102, 131, 0, ECO_DPT_9, false, false, 128, 5886},
    {"soil_ec8", 40, 2, 317, 2190, 131, 0, ECO_DPT_14, false, false, 128, 5974},
    {"soilmoisture9", 41, 2, 328, 2278, 131, 0, ECO_DPT_9, false, false, 128, 5798},
    {"soil_ec_temp9", 41, 2, 339, 2366, 131, 0, ECO_DPT_9, false, false, 128, 5886},
    {"soil_ec9", 41, 2, 350, 2454, 131, 0, ECO_DPT_14, false, false, 128, 5974},
    {"soilmoisture10", 42, 2, 361, 2542, 131, 0, ECO_DPT_9, false, false, 128, 5798},
    {"soil_ec_temp10", 42, 2, 372, 2630, 131, 0, ECO_DPT_9, false, false, 128, 5886},
    {"soil_ec10", 42, 2, 383, 2718, 131, 0, ECO_DPT_14, false, false, 128, 5974},
    {"soilmoisture11", 43, 2, 394, 2806, 131, 0, ECO_DPT_9, false, false, 128, 5798},
    {"soil_ec_temp11", 43, 2, 405, 2894, 131, 0, ECO_DPT_9, false, false, 128, 5886},
    {"soil_ec11", 43, 2, 416, 2982, 131, 0, ECO_DPT_14, false, false, 128, 5974},
    {"soilmoisture12", 44, 2, 427, 3070, 131, 0, ECO_DPT_9, false, false, 128, 5798},
    {"soil_ec_temp12", 44, 2, 438, 3158, 131, 0, ECO_DPT_9, false, false, 128, 5886},
    {"soil_ec12", 44, 2, 449, 3246, 131, 0, ECO_DPT_14, false, false, 128, 5974},
    {"soilmoisture13", 45, 2, 460, 3334, 131, 0, ECO_DPT_9, false, false, 128, 5798},
    {"soil_ec_temp13", 45, 2, 471, 3422, 131, 0, ECO_DPT_9, false, false, 128, 5886},
    {"soil_ec13", 45, 2, 482, 3510, 131, 0, ECO_DPT_14, false, false, 128, 5974},
    {"soilmoisture14", 46, 2, 493, 3598, 131, 0, ECO_DPT_9, false, false, 128, 5798},
    {"soil_ec_temp14", 46, 2, 504, 3686, 131, 0, ECO_DPT_9, false, false, 128, 5886},
    {"soil_ec14", 46, 2, 515, 3774, 131, 0, ECO_DPT_14, false, false, 128, 5974},
    {"soilmoisture15", 47, 2, 526, 3862, 131, 0, ECO_DPT_9, false, false, 128, 5798},
    {"soil_ec_temp15", 47, 2, 537, 3950, 131, 0, ECO_DPT_9, false, false, 128, 5886},
    {"soil_ec15", 47, 2, 548, 4038, 131, 0, ECO_DPT_14, false, false, 128, 5974},
    {"soilmoisture16", 48, 2, 559, 4126, 131, 0, ECO_DPT_9, false, false, 128, 5798},
    {"soil_ec_temp16", 48, 2, 570, 4214, 131, 0, ECO_DPT_9, false, false, 128, 5886},
    {"soil_ec16", 48, 2, 581, 4302, 131, 0, ECO_DPT_14, false, false, 128, 5974},
    {"tf_ch1", 49, 2, 592, 4390, 148, 0, ECO_DPT_9, false, false, 129, 6062},
    {"tf_ch2", 50, 2, 603, 4478, 148, 0, ECO_DPT_9, false, false, 129, 6062},
    {"tf_ch3", 51, 2, 614, 4566, 148, 0, ECO_DPT_9, false, false, 129, 6062},
    {"tf_ch4", 52, 2, 625, 4654, 148, 0, ECO_DPT_9, false, false, 129, 6062},
    {"tf_ch5", 53, 2, 636, 4742, 148, 0, ECO_DPT_9, false, false, 129, 6062},
    {"tf_ch6", 54, 2, 647, 4830, 148, 0, ECO_DPT_9, false, false, 129, 6062},
    {"tf_ch7", 55, 2, 658, 4918, 148, 0, ECO_DPT_9, false, false, 129, 6062},
    {"tf_ch8", 56, 2, 669, 5006, 148, 0, ECO_DPT_9, false, false, 129, 6062},
    {"leafwetness_ch1", 57, 2, 680, 5094, 157, 0, ECO_DPT_9, false, false, 130, 6150},
    {"leafwetness_ch2", 58, 2, 691, 5182, 157, 0, ECO_DPT_9, false, false, 130, 6150},
    {"leafwetness_ch3", 59, 2, 702, 5270, 157, 0, ECO_DPT_9, false, false, 130, 6150},
    {"leafwetness_ch4", 60, 2, 713, 5358, 157, 0, ECO_DPT_9, false, false, 130, 6150},
    {"leafwetness_ch5", 61, 2, 724, 5446, 157, 0, ECO_DPT_9, false, false, 130, 6150},
    {"leafwetness_ch6", 62, 2, 735, 5534, 157, 0, ECO_DPT_9, false, false, 130, 6150},
    {"leafwetness_ch7", 63, 2, 746, 5622, 157, 0, ECO_DPT_9, false, false, 130, 6150},
    {"leafwetness_ch8", 64, 2, 757, 5710, 157, 0, ECO_DPT_9, false, false, 130, 6150},
};

constexpr uint16_t ECO_CLIMATE_COUNT = 11;
constexpr EcoClimatePair ECO_CLIMATE_PAIRS[] = {
    {"outdoor", "tempf", "humidity", "outdoor_dewpoint", "outdoor_abshum", "outdoor_vpd", 0, 200},
    {"indoor", "tempinf", "humidityin", "indoor_dewpoint", "indoor_abshum", "indoor_vpd", 0, 201},
    {"co2", "tf_co2", "humi_co2", "co2_dewpoint", "co2_abshum", "co2_vpd", 0, 202},
    {"ch1", "temp1f", "humidity1", "ch1_dewpoint", "ch1_abshum", "ch1_vpd", 1, 86},
    {"ch2", "temp2f", "humidity2", "ch2_dewpoint", "ch2_abshum", "ch2_vpd", 1, 87},
    {"ch3", "temp3f", "humidity3", "ch3_dewpoint", "ch3_abshum", "ch3_vpd", 1, 88},
    {"ch4", "temp4f", "humidity4", "ch4_dewpoint", "ch4_abshum", "ch4_vpd", 1, 89},
    {"ch5", "temp5f", "humidity5", "ch5_dewpoint", "ch5_abshum", "ch5_vpd", 1, 90},
    {"ch6", "temp6f", "humidity6", "ch6_dewpoint", "ch6_abshum", "ch6_vpd", 1, 91},
    {"ch7", "temp7f", "humidity7", "ch7_dewpoint", "ch7_abshum", "ch7_vpd", 1, 92},
    {"ch8", "temp8f", "humidity8", "ch8_dewpoint", "ch8_abshum", "ch8_vpd", 1, 93},
};

inline const EcoSlotInfo* getEcoSlots() {
    static const EcoSlotInfo slots[] = {
        {80, ECO80_KoOffset, ECO80_ParamBlockOffset, 644, 5224},
        {81, ECO81_KoOffset, ECO81_ParamBlockOffset, 648, 5834},
        {82, ECO82_KoOffset, ECO82_ParamBlockOffset, 768, 6238},
    };
    return slots;
}
