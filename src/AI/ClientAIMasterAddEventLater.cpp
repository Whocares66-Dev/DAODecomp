#include "ClientAIMaster.h"
#include "CAIEvent.h"
#include "EC/WorldTimer.h"
#include "CClientExoApp.h"
#include "ECStack.h"

typedef ECBase::ECList<CAIEvent *>::Cursor EventCursor;

// The list's out-of-line template members this unit instantiates; their bodies
// must be visible to AddEventLater (SAMEUNIT), as for AddEventNow.

template <> inline __declspec(noinline) std::pair<std::list<CAIEvent *>::iterator, bool>::pair() : first(), second()
{
}

template <> inline __declspec(noinline) void std::list<CAIEvent *>::push_front(CAIEvent *const &value)
{
    _Insert(begin(), value);
}

template <> inline __declspec(noinline) CAIEvent **ECStack<CAIEvent *>::Top(Cursor *cursor)
{
    if (!this->empty())
    {
        cursor->first = --this->end();
        cursor->second = true;
        return &*cursor->first;
    }
    cursor->second = false;
    return &this->unkC;
}

template <> inline __declspec(noinline) CAIEvent **ECBase::ECList<CAIEvent *>::GetPrev(Cursor *cursor)
{
    if (cursor->second)
    {
        if (cursor->first == this->begin())
            cursor->second = false;
        else
        {
            --cursor->first;
            return &*cursor->first;
        }
    }
    return &unkC;
}

template <>
inline __declspec(noinline) EventCursor ClientAIMaster::InsertListElementAfter<CAIEvent *>(CAIEvent *const &value,
                                                                                           const EventCursor &position)
{
    ECBase::ECList<CAIEvent *> *list = reinterpret_cast<ECBase::ECList<CAIEvent *> *>(this);
    EventCursor result;
    if (position.second)
    {
        std::list<CAIEvent *>::iterator next = position.first;
        ++next;
        result.first = list->insert(next, value);
    }
    else
    {
        list->push_front(value);
        result.first = list->begin();
    }
    result.second = true;
    return result;
}

// FUNCTION: 0x00649FA0
int ClientAIMaster::AddEventLater(int day, int time, int caller, int target, int kind, void *state)
{
    EventCursor pos;
    CAIEvent *ev = new CAIEvent();
    ev->dueDay = day;
    ev->dueMilliseconds = time;
    ev->callerId = caller;
    ev->targetId = target;
    ev->kind = kind;
    ev->data = state;
    int inserted = 0;
    // Top and InsertListElementAfter both receive the queue as their this pointer.
    reinterpret_cast<ECStack<CAIEvent *> &>(delayedEvents).Top(&pos);
    while (pos.second && !inserted)
    {
        CAIEvent *const &cur = pos.second ? *pos.first : delayedEvents.unkC;
        int curMs = cur->dueMilliseconds;
        int curDay = cur->dueDay;
        EC::WorldTimer *timer = g_clientExoApp->worldTimer;
        if (timer->CompareTimes(curDay, curMs, day, time) == -1)
        {
            reinterpret_cast<ClientAIMaster &>(delayedEvents).InsertListElementAfter(ev, pos);
            inserted = 1;
        }
        else
        {
            delayedEvents.GetPrev(&pos);
        }
    }
    if (!inserted)
        delayedEvents.push_front(ev);
    return 1;
}
