#include "ClientAIMaster.h"
#include "CAIEvent.h"
#include "EC/WorldTimer.h"
#include "CClientExoApp.h"

typedef ECBase::ECList<CAIEvent *>::Cursor EventCursor;

// The list's out-of-line template members this unit instantiates. Their bodies
// must be visible to AddEventNow (SAMEUNIT): with the cursor constructor,
// GetFirst and GetNext_0xC in the file, VC8 knows what each call does to the
// cursor and the registers, which fixes the register and stack-slot choices.

template <> inline __declspec(noinline) std::pair<std::list<CAIEvent *>::iterator, bool>::pair() : first(), second()
{
}

template <> inline __declspec(noinline) void std::list<CAIEvent *>::push_back(CAIEvent *const &value)
{
    _Insert(end(), value);
}

template <>
inline __declspec(noinline) ECBase::ECList<CAIEvent *>::Cursor ECBase::ECList<CAIEvent *>::Insert(
    CAIEvent *const &value, const Cursor &position)
{
    Cursor result;
    if (position.second)
    {
        result.first = insert(position.first, value);
    }
    else
    {
        push_back(value);
        result.first = end();
        --result.first;
    }
    result.second = true;
    return result;
}

template <> inline __declspec(noinline) CAIEvent **ECBase::ECList<CAIEvent *>::GetFirst(Cursor *cursor)
{
    if (!this->empty())
    {
        cursor->first = this->begin();
        cursor->second = true;
        return &*cursor->first;
    }
    cursor->second = false;
    return &unkC;
}

template <> inline __declspec(noinline) CAIEvent **ECBase::ECList<CAIEvent *>::GetNext_0xC(Cursor *cursor)
{
    if (cursor->second)
    {
        ++cursor->first;
        if (cursor->first == this->end())
            cursor->second = false;
        else
            return &*cursor->first;
    }
    return &unkC;
}

// FUNCTION: 0x00649E40
int ClientAIMaster::AddEventNow(int day, int time, int caller, int target, int kind, void *state)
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
    delayedEvents.GetFirst(&pos);
    while (pos.second && !inserted)
    {
        CAIEvent *const &cur = pos.second ? *pos.first : delayedEvents.unkC;
        int curMs = cur->dueMilliseconds;
        int curDay = cur->dueDay;
        EC::WorldTimer *timer = g_clientExoApp->worldTimer;
        if (timer->CompareTimes(curDay, curMs, day, time) == 1)
        {
            delayedEvents.Insert(ev, pos);
            inserted = 1;
        }
        else
        {
            delayedEvents.GetNext_0xC(&pos);
        }
    }
    if (!inserted)
        delayedEvents.push_back(ev);
    return 1;
}
