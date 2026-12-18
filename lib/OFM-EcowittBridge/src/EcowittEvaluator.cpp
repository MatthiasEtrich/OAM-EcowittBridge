#include "EcowittEvaluator.h"
#include "EcowittKnxQueue.h"
#include <OpenKNX.h>
#include <math.h>

// Berechnet die globale KNX-KO-Nummer für Gateway (0..3), Sensor und KO-Typ (0..4) unter Beruecksichtigung des Slots
uint16_t EcowittEvaluator::getKoNumber(uint8_t slotIdx, uint8_t gwIdx, uint16_t relBaseKo, uint8_t koOffset)
{
    const EcoSlotInfo& slot = getEcoSlots()[slotIdx];
    return slot.koOffset + (gwIdx * slot.kosPerGw) + relBaseKo + koOffset;
}

static float readFloatFromKo(GroupObject& ko, EcoDptType dptType)
{
    switch (dptType)
    {
        case ECO_DPT_1:
            return static_cast<bool>(ko.value(DPT_Switch)) ? 1.0f : 0.0f;
        case ECO_DPT_5:
            return static_cast<float>(static_cast<uint8_t>(ko.value(DPT_Value_1_Ucount)));
        case ECO_DPT_12:
            return static_cast<float>(static_cast<uint32_t>(ko.value(DPT_Value_4_Ucount)));
        case ECO_DPT_14:
            return static_cast<float>(ko.value(DPT_Value_Electric_Current));
        case ECO_DPT_9:
        default:
            return static_cast<float>(ko.value(DPT_Value_Temp));
    }
}

void EcowittEvaluator::initParamKos(uint8_t gwIdx,
                                    const EcoSensorEntry& entry,
                                    const EcoSensorConfig& cfg)
{
    if (entry.dptType == ECO_DPT_19 || cfg.funcMode == 0)
        return;

    if (cfg.funcMode == 1)
    {
        // Modus 1: Min/Max- & Gradienten-Alarme
        if (cfg.busParamMinEn && (cfg.almMode == 1 || cfg.almMode == 3))
            updateValueNoSend(getKoNumber(entry.slotIdx, gwIdx, entry.relBaseKo, KO_PARAM_MIN), entry.dptType, cfg.minVal);

        if (cfg.busParamMaxEn && (cfg.almMode == 2 || cfg.almMode == 3))
            updateValueNoSend(getKoNumber(entry.slotIdx, gwIdx, entry.relBaseKo, KO_PARAM_MAX), entry.dptType, cfg.maxVal);

        if (cfg.rateMode != 0)
        {
            if (cfg.busParamRateEn)
                updateValueNoSend(getKoNumber(entry.slotIdx, gwIdx, entry.relBaseKo, KO_PARAM_RATE), entry.dptType, cfg.rateThr);

            if (cfg.busParamRWinEn)
            {
                uint16_t winKo = getKoNumber(entry.slotIdx, gwIdx, entry.relBaseKo, KO_PARAM_RWIN);
                knx.getGroupObject(winKo).valueNoSend(cfg.rateWinMin, DPT_Value_2_Ucount);
            }
        }
    }
    else if (cfg.funcMode == 2)
    {
        // Modus 2: 2 Schwellwerte (MDT-Logik)
        if (cfg.busParamMinEn && cfg.sw1.enabled)
            updateValueNoSend(getKoNumber(entry.slotIdx, gwIdx, entry.relBaseKo, KO_PARAM_MIN), entry.dptType, cfg.sw1.threshold);

        if (cfg.busParamMaxEn && cfg.sw2.enabled)
            updateValueNoSend(getKoNumber(entry.slotIdx, gwIdx, entry.relBaseKo, KO_PARAM_MAX), entry.dptType, cfg.sw2.threshold);
    }
}

void EcowittEvaluator::handleParamKo(uint8_t gwIdx,
                                     const EcoSensorEntry& entry,
                                     const EcoSensorConfig& cfg,
                                     EcoSensorState& state,
                                     uint8_t sensorSub,
                                     GroupObject& inKo,
                                     uint32_t nowMs,
                                     bool muteKnx)
{
    if (entry.dptType == ECO_DPT_19 || cfg.funcMode == 0)
        return;

    if (state.overrides == nullptr)
        state.overrides = new (std::nothrow) EcoRuntimeOverrides();
    if (state.overrides == nullptr)
        return;

    EcoRuntimeOverrides& ov = *state.overrides;

    if (sensorSub == KO_PARAM_MIN && cfg.busParamMinEn)
    {
        ov.minOrSw1Val    = readFloatFromKo(inKo, entry.dptType);
        ov.hasMinOverride = true;
    }
    else if (sensorSub == KO_PARAM_MAX && cfg.busParamMaxEn)
    {
        ov.maxOrSw2Val    = readFloatFromKo(inKo, entry.dptType);
        ov.hasMaxOverride = true;
    }
    else if (sensorSub == KO_PARAM_RATE && cfg.busParamRateEn && cfg.funcMode == 1)
    {
        float rVal = readFloatFromKo(inKo, entry.dptType);
        ov.rateThrVal      = (rVal > 0.0f) ? rVal : 0.01f;
        ov.hasRateOverride = true;
    }
    else if (sensorSub == KO_PARAM_RWIN && cfg.busParamRWinEn && cfg.funcMode == 1)
    {
        uint16_t rawWin = static_cast<uint16_t>(inKo.value(DPT_Value_2_Ucount));
        ov.rateWinMinVal   = constrain(rawWin, static_cast<uint16_t>(1), static_cast<uint16_t>(1440));
        ov.hasRWinOverride = true;
    }
    else
    {
        return;
    }

    // Bei bereits vorhandenem Messwert sofort mit dem neuen Schwellwert neu auswerten
    if (state.hasValue)
    {
        if (cfg.funcMode == 1)
        {
            evaluateMinMax(gwIdx, entry, cfg, state, state.currentValue, muteKnx);
            evaluateRate(gwIdx, entry, cfg, state, state.currentValue, nowMs, muteKnx);
        }
        else if (cfg.funcMode == 2)
        {
            evaluateThreshold(entry.slotIdx, gwIdx, entry.relBaseKo + KO_MIN_ALM,
                              cfg.sw1, getEffSw1Thr(cfg, state), state.sw1State,
                              state.currentValue, true, nowMs, muteKnx);
            evaluateThreshold(entry.slotIdx, gwIdx, entry.relBaseKo + KO_MAX_ALM,
                              cfg.sw2, getEffSw2Thr(cfg, state), state.sw2State,
                              state.currentValue, true, nowMs, muteKnx);
        }
    }
}

/*
void EcowittEvaluator::sendValueToKnx(uint16_t koNum, EcoDptType dptType, float value)
{
    GroupObject& ko = knx.getGroupObject(koNum);
    switch (dptType)
    {
        case ECO_DPT_1:
            ko.value(value >= 0.5f, DPT_Alarm);
            break;
        case ECO_DPT_5:
            ko.value(static_cast<uint8_t>(constrain(value, 0.0f, 255.0f)), DPT_Value_1_Ucount);
            break;
        case ECO_DPT_12:
            ko.value(static_cast<uint32_t>(max(0.0f, value)), DPT_Value_4_Ucount);
            break;
        case ECO_DPT_14:
            ko.value(value, DPT_Value_Electric_Current); // 4-Byte IEEE-754 Float (DPT 14.xxx)
            break;
        case ECO_DPT_9:
        default:
            ko.value(value, DPT_Value_Temp); // 2-Byte Float (DPT 9.xxx)
            break;
    }
}

void EcowittEvaluator::sendAlarmToKnx(uint16_t koNum, bool active)
{
    knx.getGroupObject(koNum).value(active, DPT_Alarm);
}
*/
// Nun mit Queue
void EcowittEvaluator::sendValueToKnx(uint16_t koNum, EcoDptType dptType, float value)
{
    EcowittKnxQueue::enqueueFloat(koNum, dptType, value, ECO_PRIO_NORMAL);
}

void EcowittEvaluator::sendAlarmToKnx(uint16_t koNum, bool alarmState)
{
    EcowittKnxQueue::enqueueBool(koNum, alarmState, ECO_PRIO_HIGH);
}


void EcowittEvaluator::updateValueNoSend(uint16_t koNum, EcoDptType dptType, float value)
{
    GroupObject& ko = knx.getGroupObject(koNum);
    switch (dptType)
    {
        case ECO_DPT_1:
            ko.valueNoSend(value >= 0.5f, DPT_Alarm);
            break;
        case ECO_DPT_5:
            ko.valueNoSend(static_cast<uint8_t>(constrain(value, 0.0f, 255.0f)), DPT_Value_1_Ucount);
            break;
        case ECO_DPT_12:
            ko.valueNoSend(static_cast<uint32_t>(max(0.0f, value)), DPT_Value_4_Ucount);
            break;
        case ECO_DPT_14:
            ko.valueNoSend(value, DPT_Value_Electric_Current);
            break;
        case ECO_DPT_9:
        default:
            ko.valueNoSend(value, DPT_Value_Temp);
            break;
    }
}


void EcowittEvaluator::processValue(uint8_t gwIdx,
                                    const EcoSensorEntry& entry,
                                    const EcoSensorConfig& cfg,
                                    EcoSensorState& state,
                                    float value,
                                    uint32_t nowMs, 
                                    bool muteKnx)
{
    state.currentValue = value;
    state.lastRxMs     = nowMs;
    state.hasValue     = true;

    // 1. Falls ein Sensor-Timeout aktiv war -> sofort Entwarnung senden
    if (state.timeoutActive)
    {
        state.timeoutActive = false;
        if (cfg.timeoutMin > 0)
        {
            if (!muteKnx)
                sendAlarmToKnx(getKoNumber(entry.slotIdx, gwIdx, entry.relBaseKo, KO_TIMEOUT), false);
        }
    }

    // 2. Messwert auf den Bus senden? (sendMode: 0=Aus, 1=Zyklisch, 2=Änderung, 3=Beides, 4=nur hören)
    if (cfg.sendMode == 4)
    {
        updateValueNoSend(getKoNumber(entry.slotIdx, gwIdx, entry.relBaseKo, KO_VALUE), entry.dptType, value);
    }
    else if (cfg.sendMode != 0)
    {
        bool shouldSend = false;

        if (!state.hasSent)
        {
            // Erster Wert nach Start wird immer gesendet
            shouldSend = true;
        }
        else if (cfg.sendMode == 2 || cfg.sendMode == 3)
        {
            float diffAbs = fabsf(value - state.lastSentValue);

            // Absolute Änderung prüfen
            if (cfg.absChange > 0.0f && diffAbs >= cfg.absChange)
            {
                shouldSend = true;
            }

            // Relative Änderung (%) prüfen
            if (!shouldSend && cfg.relChange > 0)
            {
                float baseRef = fabsf(state.lastSentValue);
                if (baseRef > 0.0001f)
                {
                    float diffPct = (diffAbs / baseRef) * 100.0f;
                    if (diffPct >= static_cast<float>(cfg.relChange))
                    {
                        shouldSend = true;
                    }
                }
                else if (diffAbs > 0.0001f)
                {
                    shouldSend = true;
                }
            }

            // Falls weder Absolut- noch Relativ-Schwelle > 0 konfiguriert ist: bei jeder Änderung senden
            if (!shouldSend && cfg.absChange <= 0.0f && cfg.relChange == 0 && diffAbs > 0.0001f)
            {
                shouldSend = true;
            }
        }

        if (shouldSend)
        {
            if (!muteKnx)
                sendValueToKnx(getKoNumber(entry.slotIdx, gwIdx, entry.relBaseKo, KO_VALUE), entry.dptType, value);
            state.lastSentValue = value;
            state.lastSentMs    = nowMs;
            state.hasSent       = true;
        }
    }

    // 3. Funktions-Auswertung: Alarme (1) ODER 2 Schwellwerte (2)
    if (cfg.funcMode == 1)
    {
        evaluateMinMax(gwIdx, entry, cfg, state, value, muteKnx);
        evaluateRate(gwIdx, entry, cfg, state, value, nowMs, muteKnx);
    }
    else if (cfg.funcMode == 2)
    {
        evaluateThreshold(entry.slotIdx, gwIdx, entry.relBaseKo + KO_MIN_ALM, cfg.sw1, getEffSw1Thr(cfg, state), state.sw1State, value, true, nowMs, muteKnx);
        evaluateThreshold(entry.slotIdx, gwIdx, entry.relBaseKo + KO_MAX_ALM, cfg.sw2, getEffSw2Thr(cfg, state), state.sw2State, value, true, nowMs, muteKnx);
    }
    evaluateStats(entry, gwIdx, cfg, state, value, true, nowMs, muteKnx);

}

void EcowittEvaluator::processLoop(uint8_t gwIdx,
                                   const EcoSensorEntry& entry,
                                   const EcoSensorConfig& cfg,
                                   EcoSensorState& state,
                                   uint32_t nowMs, 
                                   bool muteKnx)
{
    if (!state.hasValue)
        return;

    // 1. Zyklisches Senden (sendMode 1 = Nur zyklisch, 3 = Zyklisch und bei Änderung)
    if ((cfg.sendMode == 1 || cfg.sendMode == 3) && cfg.cycleSec >= 5)
    {
        uint32_t cycleMs = cfg.cycleSec * 1000UL;
        if (nowMs - state.lastSentMs >= cycleMs)
        {
            if (!muteKnx)
                sendValueToKnx(getKoNumber(entry.slotIdx, gwIdx, entry.relBaseKo, KO_VALUE), entry.dptType, state.currentValue);
            state.lastSentValue = state.currentValue;
            state.lastSentMs    = nowMs;
            state.hasSent       = true;
        }
    }

    // 2. Sensor-Ausfall-Überwachung (Timeout in Minuten)
    if (cfg.timeoutMin > 0 && !state.timeoutActive)
    {
        uint32_t timeoutMs = static_cast<uint32_t>(cfg.timeoutMin) * 60000UL;
        if (nowMs - state.lastRxMs >= timeoutMs)
        {
            state.timeoutActive = true;
            if (!muteKnx)
                sendAlarmToKnx(getKoNumber(entry.slotIdx, gwIdx, entry.relBaseKo, KO_TIMEOUT), true);
        }
    }
    
    // 3. Verzögerungstimer & zyklisches Senden der Schwellwerte (Modus 2)
    if (cfg.funcMode == 2)
    {
        evaluateThreshold(entry.slotIdx, gwIdx, entry.relBaseKo + KO_MIN_ALM, cfg.sw1, getEffSw1Thr(cfg, state), state.sw1State, state.currentValue, state.hasValue, nowMs, muteKnx);
        evaluateThreshold(entry.slotIdx, gwIdx, entry.relBaseKo + KO_MAX_ALM, cfg.sw2, getEffSw2Thr(cfg, state), state.sw2State, state.currentValue, state.hasValue, nowMs, muteKnx);
    }
    evaluateStats(entry, gwIdx, cfg, state, state.currentValue, false, nowMs, muteKnx);

}

void EcowittEvaluator::evaluateMinMax(uint8_t gwIdx,
                                      const EcoSensorEntry& entry,
                                      const EcoSensorConfig& cfg,
                                      EcoSensorState& state,
                                      float value, 
                                      bool muteKnx)
{
    // Min-Alarm (almMode 1 = Min, 3 = Min+Max)
    if (cfg.almMode == 1 || cfg.almMode == 3)
    {
        bool nextMin = state.minAlarmActive;
        if (!state.minAlarmActive && value <= cfg.minVal)
        {
            nextMin = true;
        }
        else if (state.minAlarmActive && value >= (cfg.minVal + cfg.hystVal))
        {
            nextMin = false;
        }

        if (nextMin != state.minAlarmActive)
        {
            state.minAlarmActive = nextMin;
            if (!muteKnx)
                sendAlarmToKnx(getKoNumber(entry.slotIdx, gwIdx, entry.relBaseKo, KO_MIN_ALM), nextMin);
        }
    }

    // Max-Alarm (almMode 2 = Max, 3 = Min+Max)
    if (cfg.almMode == 2 || cfg.almMode == 3)
    {
        bool nextMax = state.maxAlarmActive;
        if (!state.maxAlarmActive && value >= cfg.maxVal)
        {
            nextMax = true;
        }
        else if (state.maxAlarmActive && value <= (cfg.maxVal - cfg.hystVal))
        {
            nextMax = false;
        }

        if (nextMax != state.maxAlarmActive)
        {
            state.maxAlarmActive = nextMax;
            if (!muteKnx)
                sendAlarmToKnx(getKoNumber(entry.slotIdx, gwIdx, entry.relBaseKo, KO_MAX_ALM), nextMax);
        }
    }
}

void EcowittEvaluator::evaluateRate(uint8_t gwIdx,
                                    const EcoSensorEntry& entry,
                                    const EcoSensorConfig& cfg,
                                    EcoSensorState& state,
                                    float value,
                                    uint32_t nowMs, 
                                    bool muteKnx)
{
    if (cfg.rateMode == 0 || cfg.rateWinMin == 0 || cfg.rateThr <= 0.0f)
        return;

    uint32_t nowSec = nowMs / 1000UL;
    uint32_t winSec = static_cast<uint32_t>(cfg.rateWinMin) * 60UL;

    // Sample in Ringpuffer schreiben (mindestens alle winSec/8 Sekunden ein neues Sample)
    uint32_t minStepSec = max(1UL, winSec / ECO_RATE_HISTORY_LEN);
    if (state.historyCount == 0 ||
        (nowSec - state.history[(state.historyHead + ECO_RATE_HISTORY_LEN - 1) % ECO_RATE_HISTORY_LEN].timestampSec) >= minStepSec)
    {
        state.history[state.historyHead] = {nowSec, value};
        state.historyHead                = (state.historyHead + 1) % ECO_RATE_HISTORY_LEN;
        if (state.historyCount < ECO_RATE_HISTORY_LEN)
            state.historyCount++;
    }

    // Ältestes Sample innerhalb des Zeitfensters suchen
    float refValue   = value;
    bool  foundRef   = false;
    for (uint8_t i = 0; i < state.historyCount; i++)
    {
        uint8_t idx = (state.historyHead + ECO_RATE_HISTORY_LEN - 1 - i) % ECO_RATE_HISTORY_LEN;
        if (nowSec - state.history[idx].timestampSec <= winSec)
        {
            refValue = state.history[idx].value;
            foundRef = true;
        }
        else
        {
            break;
        }
    }

    if (!foundRef)
        return;

    float delta    = value - refValue;
    bool  nextRate = false;

    // 1 = Schneller Anstieg (+), 2 = Schneller Abfall (-), 3 = Beides (+/-)
    if ((cfg.rateMode == 1 || cfg.rateMode == 3) && delta >= cfg.rateThr)
        nextRate = true;
    if ((cfg.rateMode == 2 || cfg.rateMode == 3) && delta <= -cfg.rateThr)
        nextRate = true;

    if (nextRate != state.rateAlarmActive)
    {
        state.rateAlarmActive = nextRate;
        if (!muteKnx)
            sendAlarmToKnx(getKoNumber(entry.slotIdx, gwIdx, entry.relBaseKo, KO_RATE_ALM), nextRate);
    }
}

void EcowittEvaluator::evaluateThreshold(uint8_t slotIdx, 
                                         uint8_t gwIdx, 
                                         uint16_t relKo,
                                         const EcoThresholdConfig& swCfg,
                                         float effThr, 
                                         EcoThresholdState& swState,
                                         float value, 
                                         bool hasValue, 
                                         uint32_t nowMs, 
                                         bool muteKnx)
{
    if (!swCfg.enabled || !hasValue)
        return;

    // Wenn gesperrt oder zwangsgeführt: Schwellwert-Auswertung pausieren (nur ggf. zyklisch senden)
    if (swState.isLocked || swState.forceState >= 2)
    {
        if (swCfg.cycleSec > 0 && (nowMs - swState.lastSentMs >= static_cast<uint32_t>(swCfg.cycleSec) * 1000UL))
        {
            swState.lastSentMs = nowMs;
            if (!muteKnx)
                sendAlarmToKnx(getKoNumber(slotIdx, gwIdx, relKo, KO_VALUE), swState.outputActive);
        }
        return;
    }

    // 1. Roh-Zielzustand anhand Schwellwert, Hysterese und Wirkrichtung bestimmen
    bool targetState = swState.outputActive;
    if (swCfg.direction == 0)
    {
        // Überschreitung = 1 / Unterschreitung = 0
        if (!swState.outputActive && value >= effThr)
            targetState = true;
        else if (swState.outputActive && value <= (effThr - swCfg.hysteresis))
            targetState = false;
    }
    else
    {
        // Unterschreitung = 1 / Überschreitung = 0
        if (!swState.outputActive && value <= effThr)
            targetState = true;
        else if (swState.outputActive && value >= (effThr + swCfg.hysteresis))
            targetState = false;
    }

    // 2. Ein- / Ausschaltverzögerung prüfen
    if (targetState != swState.outputActive)
    {
        uint32_t delayMs = static_cast<uint32_t>(targetState ? swCfg.delayOnSec : swCfg.delayOffSec) * 1000UL;
        if (delayMs == 0)
        {
            swState.outputActive = targetState;
            swState.timerRunning = false;
            swState.lastSentMs   = nowMs;
            swState.hasSent      = true;
            if (!muteKnx)
                sendAlarmToKnx(getKoNumber(slotIdx, gwIdx, relKo, KO_VALUE), swState.outputActive);
        }
        else if (!swState.timerRunning || swState.pendingActive != targetState)
        {
            swState.timerRunning  = true;
            swState.pendingActive = targetState;
            swState.timerStartMs  = nowMs;
        }
        else if (nowMs - swState.timerStartMs >= delayMs)
        {
            swState.outputActive = targetState;
            swState.timerRunning = false;
            swState.lastSentMs   = nowMs;
            swState.hasSent      = true;
            if (!muteKnx)
                sendAlarmToKnx(getKoNumber(slotIdx, gwIdx, relKo, KO_VALUE), swState.outputActive);
        }
    }
    else
    {
        // Wert ist wieder in den sicheren Bereich zurückgekehrt -> laufenden Verzögerungstimer abbrechen
        swState.timerRunning = false;
    }

    // 3. Initiales Senden (falls beim ersten Paket noch 0) oder zyklisches Nachsenden
    if (!swState.hasSent)
    {
        swState.lastSentMs = nowMs;
        swState.hasSent    = true;
        if (!muteKnx)
            sendAlarmToKnx(getKoNumber(slotIdx, gwIdx, relKo, KO_VALUE), swState.outputActive);
    }
    else if (swCfg.cycleSec > 0 && (nowMs - swState.lastSentMs >= static_cast<uint32_t>(swCfg.cycleSec) * 1000UL))
    {
        swState.lastSentMs = nowMs;
        if (!muteKnx)
            sendAlarmToKnx(getKoNumber(slotIdx, gwIdx, relKo, KO_VALUE), swState.outputActive);
    }
}

void EcowittEvaluator::evaluateStats(const EcoSensorEntry& entry,
                                     uint8_t gwIdx,
                                     const EcoSensorConfig& cfg,
                                     EcoSensorState& state,
                                     float value,
                                     bool hasNewSample,
                                     uint32_t nowMs,
                                     bool muteKnx)
{
    if (!cfg.emaEnabled && cfg.avgMode == 0)
        return;

    if (state.stats == nullptr)
        state.stats = new (std::nothrow) EcoSensorStatsState();
    if (state.stats == nullptr)
        return;

    EcoSensorStatsState& st = *state.stats;

    // 1. Geglätteter Wert (EMA)
    if (cfg.emaEnabled)
    {
        if (hasNewSample)
        {
            uint8_t n = (cfg.emaSamples >= 2) ? cfg.emaSamples : 2;
            float alpha = 2.0f / (static_cast<float>(n) + 1.0f);
            st.emaValue = st.hasEma ? (alpha * value + (1.0f - alpha) * st.emaValue) : value;
            st.hasEma = true;
        }

        if (st.hasEma)
        {
            uint16_t emaKo = getKoNumber(entry.slotIdx, gwIdx, entry.relBaseKo, KO_EMA);
            bool sendEma = false;
            if (cfg.emaCycleSec == 0)
            {
                if (hasNewSample && (st.lastEmaSentMs == 0 || fabsf(st.emaValue - st.lastSentEma) >= 0.01f))
                    sendEma = true;
            }
            else if (st.lastEmaSentMs == 0 || (nowMs - st.lastEmaSentMs >= static_cast<uint32_t>(cfg.emaCycleSec) * 1000UL))
            {
                sendEma = true;
            }

            if (sendEma)
            {
                if (muteKnx)
                    updateValueNoSend(emaKo, entry.dptType, st.emaValue);
                else
                    sendValueToKnx(emaKo, entry.dptType, st.emaValue);
                st.lastSentEma   = st.emaValue;
                st.lastEmaSentMs = nowMs;
            }
        }
    }

    // 2. Zeitgewichteter Durchschnitt pro Zeitfenster
    if (cfg.avgMode != 0)
    {
        uint32_t winMs = static_cast<uint32_t>(cfg.avgWinMin > 0 ? cfg.avgWinMin : 10) * 60000UL;
        uint16_t avgKo = getKoNumber(entry.slotIdx, gwIdx, entry.relBaseKo, KO_AVG);

        if (hasNewSample)
        {
            if (!st.hasAvg)
            {
                st.hasAvg        = true;
                st.windowStartMs = nowMs;
                st.lastSampleMs  = nowMs;
                st.lastSampleVal = value;
                st.weightedSum   = 0.0;
                st.totalDurMs    = 0;
            }
            else
            {
                uint32_t dt = nowMs - st.lastSampleMs;
                st.weightedSum  += static_cast<double>(st.lastSampleVal) * static_cast<double>(dt);
                st.totalDurMs   += dt;
                st.lastSampleMs  = nowMs;
                st.lastSampleVal = value;
            }
        }

        if (st.hasAvg)
        {
            // Aktuelles Teilintervall bis nowMs mit einbeziehen
            uint32_t pendingDt = nowMs - st.lastSampleMs;
            double curSum = st.weightedSum + static_cast<double>(st.lastSampleVal) * static_cast<double>(pendingDt);
            uint32_t curDur = st.totalDurMs + pendingDt;
            float avgVal = (curDur > 0) ? static_cast<float>(curSum / static_cast<double>(curDur)) : st.lastSampleVal;

            bool windowElapsed = (nowMs - st.windowStartMs >= winMs);

            if (cfg.avgMode == 1)
            {
                // Laufender Mittelwert (stetig aktualisiert)
                bool sendAvg = false;
                if (cfg.avgCycleSec == 0)
                {
                    if (hasNewSample && (st.lastAvgSentMs == 0 || fabsf(avgVal - st.lastSentAvg) >= 0.01f))
                        sendAvg = true;
                }
                else if (st.lastAvgSentMs == 0 || (nowMs - st.lastAvgSentMs >= static_cast<uint32_t>(cfg.avgCycleSec) * 1000UL))
                {
                    sendAvg = true;
                }

                if (sendAvg)
                {
                    if (muteKnx)
                        updateValueNoSend(avgKo, entry.dptType, avgVal);
                    else
                        sendValueToKnx(avgKo, entry.dptType, avgVal);
                    st.lastSentAvg   = avgVal;
                    st.lastAvgSentMs = nowMs;
                }

                if (windowElapsed)
                {
                    // Gleitender Übergang in neues Fenster mit aktuellem Mittelwert als Basis
                    st.windowStartMs = nowMs;
                    st.lastSampleMs  = nowMs;
                    st.weightedSum   = 0.0;
                    st.totalDurMs    = 0;
                }
            }
            else if (cfg.avgMode == 2 && windowElapsed)
            {
                // Intervall-Mittelwert: genau am Fensterende senden und neu starten
                if (muteKnx)
                    updateValueNoSend(avgKo, entry.dptType, avgVal);
                else
                    sendValueToKnx(avgKo, entry.dptType, avgVal);

                st.lastSentAvg   = avgVal;
                st.lastAvgSentMs = nowMs;
                st.windowStartMs = nowMs;
                st.lastSampleMs  = nowMs;
                st.weightedSum   = 0.0;
                st.totalDurMs    = 0;
            }
        }
    }
}

void EcowittEvaluator::handleLockKo(uint8_t slotIdx, 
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
                                    bool muteKnx)
{
    if (!swCfg.enabled || lockCfg.lockMode == 0)
        return;

    bool wasLockedOrForced = (swState.isLocked || swState.forceState >= 2);
    bool applyUnlockAction = false;

    if (!isForceKo && lockCfg.lockMode == 1)
    {
        // 1-Bit Sperrobjekt (DPST-1-1: 1 = Sperren, 0 = Entsperren)
        bool lockCmd = static_cast<bool>(inKo.value(DPT_Switch));
        if (lockCmd && !swState.isLocked)
        {
            swState.isLocked     = true;
            swState.timerRunning = false;

            // Verhalten bei Sperre: 0=Unverändert, 1=Aus(0), 2=Ein(1)
            if (lockCfg.onLockAct == 1 || lockCfg.onLockAct == 2)
            {
                swState.outputActive = (lockCfg.onLockAct == 2);
                swState.lastSentMs   = millis();
                swState.hasSent      = true;
                if (!muteKnx)
                    sendAlarmToKnx(getKoNumber(slotIdx, gwIdx, outRelKo, KO_VALUE), swState.outputActive);
            }
        }
        else if (!lockCmd && swState.isLocked)
        {
            swState.isLocked  = false;
            applyUnlockAction = true;
        }
    }
    else if (isForceKo && lockCfg.lockMode == 2)
    {
        // 2-Bit Zwangsführung (DPST-2-1: Bit 1 = Control, Bit 0 = Value)
        uint8_t raw2Bit = static_cast<uint8_t>(inKo.value(DPT_Value_1_Ucount)) & 0x03;
        if ((raw2Bit & 0x02) != 0)
        {
            // Zwangsführung aktiv: 2 (10b) = Zwangs-Aus, 3 (11b) = Zwangs-Ein
            swState.forceState   = raw2Bit;
            swState.timerRunning = false;
            swState.outputActive = ((raw2Bit & 0x01) != 0);
            swState.lastSentMs   = millis();
            swState.hasSent      = true;
            if (!muteKnx)
                sendAlarmToKnx(getKoNumber(slotIdx, gwIdx, outRelKo, KO_VALUE), swState.outputActive);
        }
        else
        {
            // Zwangsführung aufgehoben (00b oder 01b)
            swState.forceState = 0;
            if (wasLockedOrForced)
                applyUnlockAction = true;
        }
    }

    // Verhalten beim Entsperren / Aufheben der Zwangsführung ausführen
    if (applyUnlockAction)
    {
        swState.timerRunning = false;
        switch (lockCfg.onUnlockAct)
        {
            case 0: // Aktuellen Schwellwert-Zustand sofort prüfen & senden
                if (hasValue)
                {
                    bool curTarget = (swCfg.direction == 0)
                                         ? (currentValue >= effThr)
                                         : (currentValue <= effThr);
                    swState.outputActive = curTarget;
                    swState.lastSentMs   = millis();
                    swState.hasSent      = true;
                    if (!muteKnx)
                        sendAlarmToKnx(getKoNumber(slotIdx, gwIdx, outRelKo, KO_VALUE), swState.outputActive);
                }
                break;
            case 2: // Ausschalten (0 senden)
                swState.outputActive = false;
                swState.lastSentMs   = millis();
                swState.hasSent      = true;
                if (!muteKnx)
                    sendAlarmToKnx(getKoNumber(slotIdx, gwIdx, outRelKo, KO_VALUE), false);
                break;
            case 3: // Einschalten (1 senden)
                swState.outputActive = true;
                swState.lastSentMs   = millis();
                swState.hasSent      = true;
                if (!muteKnx)
                    sendAlarmToKnx(getKoNumber(slotIdx, gwIdx, outRelKo, KO_VALUE), true);
                break;
            case 1: // Unverändert (bis nächste Schwellwert-Änderung)
            default:
                break;
        }
    }
}
