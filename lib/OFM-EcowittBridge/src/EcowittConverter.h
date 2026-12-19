#pragma once
#include <Arduino.h>
#include <math.h>
#include <string.h>

class EcowittConverter
{
  public:
    // Wandelt einen rohen Ecowitt-Key/Value in den metrischen KNX-Zielwert um
    static float convertToMetric(const char* key, float rawVal)
    {
        // 1. Temperaturen (°F -> °C): tempinf, tempf, temp1f..8f, bgt, wbgt, tf_co2, soil_ec_temp1..16
        if (strcmp(key, "tempinf") == 0 ||
            strcmp(key, "tempf") == 0 ||
            strcmp(key, "bgt") == 0 ||
            strcmp(key, "wbgt") == 0 ||
            strcmp(key, "tf_co2") == 0 ||
            (strncmp(key, "temp", 4) == 0 && key[strlen(key) - 1] == 'f') ||
            strncmp(key, "soil_ec_temp", 12) == 0)
        {
            return (rawVal - 32.0f) * (5.0f / 9.0f);
        }

        // 2. Luftdruck (inHg -> hPa): baromrelin, baromabsin
        if (strcmp(key, "baromrelin") == 0 || strcmp(key, "baromabsin") == 0)
        {
            return rawVal * 33.863886f;
        }

        // 3. Windgeschwindigkeit (mph -> m/s): windspeedmph, windgustmph, maxdailygust
        if (strcmp(key, "windspeedmph") == 0 ||
            strcmp(key, "windgustmph") == 0 ||
            strcmp(key, "maxdailygust") == 0)
        {
            return rawVal * 0.44704f;
        }

        // 4. Regenmengen & Regenraten (inch -> mm bzw. mm/h)
        // Alle *rainin und *_piezo AUSSER srain_piezo (Regenstatus 0/1)
        size_t len = strlen(key);
        if ((len > 6 && strcmp(key + len - 6, "rainin") == 0) ||
            (len > 6 && strcmp(key + len - 6, "_piezo") == 0 && strcmp(key, "srain_piezo") != 0))
        {
            return rawVal * 25.4f;
        }

        // 5. Laser-Distanz LDS01 (mm -> m für KNX DPST-14-39)
        if (strncmp(key, "depth_ch", 8) == 0 || strncmp(key, "air_ch", 8) == 0)
        {
            return rawVal / 1000.0f;
        }

        // Alle übrigen Werte (Luftfeuchte %, Windrichtung °, UV, Solar W/m², CO2 ppm, PM µg/m³,
        // Bodenfeuchte %, EC µS/cm, Blitzanzahl, LDS01 mm, srain_piezo 0/1) sind bereits direkt nutzbar
        return rawVal;
    }

    // Berechnet Taupunkt (°C), Absolute Feuchte (g/m³) und VPD (hPa) nach Magnus-Tetens
    static void calcClimateValues(float tempC, float relHumPct, float& outDewPointC, float& outAbsHumGm3, float& outVpdHpa)
    {
        // Feuchte auf sinnvollen Bereich begrenzen (verhindert log(0))
        float rh = constrain(relHumPct, 0.1f, 100.0f);

        // Magnus-Koeffizienten über Wasser
        constexpr float a = 17.62f;
        constexpr float b = 243.12f;

        // Sättigungsdampfdruck es in hPa
        float es = 6.112f * expf((a * tempC) / (b + tempC));
        // Aktueller Dampfdruck e in hPa
        float e = es * (rh / 100.0f);

        // 1. Taupunkt in °C
        float alpha = logf(e / 6.112f);
        outDewPointC = (b * alpha) / (a - alpha);

        // 2. Absolute Feuchte in g/m³
        outAbsHumGm3 = 216.7f * (e / (tempC + 273.15f));

        // 3. Vapor Pressure Deficit (VPD) in hPa (passend zu DPST-9-6)
        outVpdHpa = max(0.0f, es - e);
    }

    // Berechnet die Beleuchtungsstärke in Lux aus der Solarstrahlung (W/m²)
    static float calcLuxFromSolar(float solarWm2, float luxFactor)
    {
        if (solarWm2 <= 0.0f || luxFactor <= 0.0f)
            return 0.0f;
        return solarWm2 * luxFactor;
    }
    
};
