#pragma once
#include "CAIEvent.h"
#include "CClientExoApp.h"
#include "EC/WorldTimer.h"

namespace AIEventQueue
{
static inline void SetTime(CAIEvent *event, int day, int ms)
{
    event->dueDay = day;
    event->dueMilliseconds = ms;
}

static inline void SetPayload(CAIEvent *event, ObjectId caller, ObjectId target, int kind, void *data)
{
    event->callerId = caller;
    event->targetId = target;
    event->kind = kind;
    event->payload.data = data;
}

static inline int CompareTime(const CAIEvent *event, int day, int ms)
{
    const int queuedMs = event->dueMilliseconds;
    const int queuedDay = event->dueDay;
    EC::WorldTimer *timer = g_clientExoApp->worldTimer;
    return timer->CompareTimes(queuedDay, queuedMs, day, ms);
}
} // namespace AIEventQueue
