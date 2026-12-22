#include "EcowittKnxQueue.h"
#include <string.h>

namespace
{
    enum EcoQueueItemKind : uint8_t
    {
        KIND_FLOAT = 0,
        KIND_BOOL  = 1,
        KIND_STR14 = 2,
        KIND_TIME  = 3
    };

    struct EcoQueueEntry
    {
        uint16_t         koNum;
        EcoQueueItemKind kind;
        EcoDptType       dptType;
        union
        {
            float     fVal;
            bool      bVal;
            char      sVal[15];
            struct tm tVal;
        } data;
    };

    constexpr uint8_t HIGH_QUEUE_CAP   = 32;
    constexpr uint8_t NORMAL_QUEUE_CAP = 96;

    EcoQueueEntry _highQueue[HIGH_QUEUE_CAP];
    uint8_t       _highHead  = 0;
    uint8_t       _highTail  = 0;
    uint8_t       _highCount = 0;

    EcoQueueEntry _normQueue[NORMAL_QUEUE_CAP];
    uint8_t       _normHead  = 0;
    uint8_t       _normTail  = 0;
    uint8_t       _normCount = 0;

    uint32_t _bootMs         = 0;
    uint32_t _startupDelayMs = 0;
    uint32_t _minIntervalMs  = 0;
    uint32_t _lastSendMs     = 0;
    uint32_t _droppedCount   = 0;

    void writeToStackNoSend(const EcoQueueEntry& e)
    {
        GroupObject& ko = knx.getGroupObject(e.koNum);
        switch (e.kind)
        {
            case KIND_BOOL:
                ko.valueNoSend(e.data.bVal, DPT_Alarm);
                break;
            case KIND_STR14:
                ko.valueNoSend(e.data.sVal, DPT_String_ASCII);
                break;
            case KIND_TIME:
                ko.valueNoSend(e.data.tVal, DPT_DateTime);
                break;
            case KIND_FLOAT:
            default:
                switch (e.dptType)
                {
                    case ECO_DPT_1:  ko.valueNoSend(e.data.fVal >= 0.5f, DPT_Alarm); break;
                    case ECO_DPT_5:  ko.valueNoSend(static_cast<uint8_t>(constrain(e.data.fVal, 0.0f, 255.0f)), DPT_Value_1_Ucount); break;
                    case ECO_DPT_12: ko.valueNoSend(static_cast<uint32_t>(max(0.0f, e.data.fVal)), DPT_Value_4_Ucount); break;
                    case ECO_DPT_14: ko.valueNoSend(e.data.fVal, DPT_Value_Electric_Current); break;
                    case ECO_DPT_9:
                    default:         ko.valueNoSend(e.data.fVal, DPT_Value_Temp); break;
                }
                break;
        }
    }

    void transmitEntry(const EcoQueueEntry& e)
    {
        GroupObject& ko = knx.getGroupObject(e.koNum);
        switch (e.kind)
        {
            case KIND_BOOL:
                ko.value(e.data.bVal, DPT_Alarm);
                break;
            case KIND_STR14:
                ko.value(e.data.sVal, DPT_String_ASCII);
                break;
            case KIND_TIME:
                ko.value(e.data.tVal, DPT_DateTime);
                break;
            case KIND_FLOAT:
            default:
                switch (e.dptType)
                {
                    case ECO_DPT_1:  ko.value(e.data.fVal >= 0.5f, DPT_Alarm); break;
                    case ECO_DPT_5:  ko.value(static_cast<uint8_t>(constrain(e.data.fVal, 0.0f, 255.0f)), DPT_Value_1_Ucount); break;
                    case ECO_DPT_12: ko.value(static_cast<uint32_t>(max(0.0f, e.data.fVal)), DPT_Value_4_Ucount); break;
                    case ECO_DPT_14: ko.value(e.data.fVal, DPT_Value_Electric_Current); break;
                    case ECO_DPT_9:
                    default:         ko.value(e.data.fVal, DPT_Value_Temp); break;
                }
                break;
        }
    }

    void pushToRing(EcoQueueEntry* ring, uint8_t cap, uint8_t& head, uint8_t& tail, uint8_t& count, const EcoQueueEntry& item)
    {
        // Deduplizierung: Ist dasselbe KO bereits in der Queue, nur Wert aktualisieren
        for (uint8_t i = 0; i < count; i++)
        {
            uint8_t idx = (head + i) % cap;
            if (ring[idx].koNum == item.koNum)
            {
                ring[idx] = item;
                return;
            }
        }

        if (count >= cap)
        {
            // Ältesten Eintrag verwerfen, damit immer der aktuellste Messwert durchkommt
            head = (head + 1) % cap;
            count--;
            _droppedCount++;
        }

        ring[tail] = item;
        tail = (tail + 1) % cap;
        count++;
    }

    void enqueueInternal(const EcoQueueEntry& item, EcoSendPrio prio)
    {
        // Während Startverzögerung zumindest internen KO-Puffer aktuell halten
        if (EcowittKnxQueue::isStartupHoldActive(millis()))
            writeToStackNoSend(item);

        if (prio == ECO_PRIO_HIGH)
            pushToRing(_highQueue, HIGH_QUEUE_CAP, _highHead, _highTail, _highCount, item);
        else
            pushToRing(_normQueue, NORMAL_QUEUE_CAP, _normHead, _normTail, _normCount, item);
    }
} // namespace

void EcowittKnxQueue::init(uint32_t startupDelayMs, uint8_t maxTelegramsPerSec)
{
    _bootMs         = millis();
    _startupDelayMs = startupDelayMs;
    _minIntervalMs  = (maxTelegramsPerSec > 0) ? (1000UL / maxTelegramsPerSec) : 0;
    _lastSendMs     = 0;
    _highHead = _highTail = _highCount = 0;
    _normHead = _normTail = _normCount = 0;
    _droppedCount = 0;
}

bool EcowittKnxQueue::isStartupHoldActive(uint32_t nowMs)
{
    return (_startupDelayMs > 0 && (nowMs - _bootMs) < _startupDelayMs);
}

void EcowittKnxQueue::loop(uint32_t nowMs)
{
    if (isStartupHoldActive(nowMs))
        return;

    while (_highCount > 0 || _normCount > 0)
    {
        if (_minIntervalMs > 0 && _lastSendMs != 0 && (nowMs - _lastSendMs) < _minIntervalMs)
            return;

        if (_highCount > 0)
        {
            EcoQueueEntry e = _highQueue[_highHead];
            _highHead = (_highHead + 1) % HIGH_QUEUE_CAP;
            _highCount--;
            transmitEntry(e);
            _lastSendMs = nowMs;
        }
        else if (_normCount > 0)
        {
            EcoQueueEntry e = _normQueue[_normHead];
            _normHead = (_normHead + 1) % NORMAL_QUEUE_CAP;
            _normCount--;
            transmitEntry(e);
            _lastSendMs = nowMs;
        }

        // Bei Rate-Limit > 0 pro loop()-Durchlauf maximal 1 Telegramm absetzen
        if (_minIntervalMs > 0)
            return;
    }
}

void EcowittKnxQueue::enqueueFloat(uint16_t koNum, EcoDptType dptType, float value, EcoSendPrio prio)
{
    EcoQueueEntry e{};
    e.koNum     = koNum;
    e.kind      = KIND_FLOAT;
    e.dptType   = dptType;
    e.data.fVal = value;
    enqueueInternal(e, prio);
}

void EcowittKnxQueue::enqueueBool(uint16_t koNum, bool value, EcoSendPrio prio)
{
    EcoQueueEntry e{};
    e.koNum     = koNum;
    e.kind      = KIND_BOOL;
    e.dptType   = ECO_DPT_1;
    e.data.bVal = value;
    enqueueInternal(e, prio);
}

void EcowittKnxQueue::enqueueString14(uint16_t koNum, const char* text, EcoSendPrio prio)
{
    EcoQueueEntry e{};
    e.koNum   = koNum;
    e.kind    = KIND_STR14;
    e.dptType = ECO_DPT_16;
    strncpy(e.data.sVal, text, 14);
    e.data.sVal[14] = '\0';
    enqueueInternal(e, prio);
}

void EcowittKnxQueue::enqueueDateTime(uint16_t koNum, const struct tm& timeinfo, EcoSendPrio prio)
{
    EcoQueueEntry e{};
    e.koNum     = koNum;
    e.kind      = KIND_TIME;
    e.dptType   = ECO_DPT_19;
    e.data.tVal = timeinfo;
    enqueueInternal(e, prio);
}

uint16_t EcowittKnxQueue::getHighQueueCount()   { return _highCount; }
uint16_t EcowittKnxQueue::getNormalQueueCount() { return _normCount; }
uint32_t EcowittKnxQueue::getDroppedCount()     { return _droppedCount; }
