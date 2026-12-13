#include "PCH/AIPCH.h"
#include "ClientAIMaster.h"
#include "CVirtualMachine.h"
#include "ObjectTimer.h"
#include "CAIEvent.h"
#include "EC/WorldTimer.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CCPlaceable.h"
#include "CProjectileManager.h"
#include "VfxManager.h"
#include "Animation/AnimationManager.h"
#include "ECBase/ECListFront.h"

extern template void ECBase::ECDynArray<unsigned int>::Clear(bool);
extern template ECBase::ECDynArray<unsigned int>::ECDynArray(unsigned int);
extern template __declspec(nothrow) ECBase::ECDynArray<unsigned int>::~ECDynArray();
extern template void std::vector<unsigned int>::push_back(const unsigned int &);

// The exe calls these list members out of line.
template __declspec(noinline) std::pair<std::list<unsigned int>::iterator, bool>::pair(); // 0x005389F0

template __declspec(noinline) void std::list<unsigned int>::push_back(const unsigned int &value); // 0x00698C30

typedef ECBase::ECList<CAIEvent *>::Cursor EventCursor;

// Keep the out-of-line queue helpers visible to VC8 so its register and
// cursor-slot choices match in both event insertion methods.

template __declspec(noinline) std::pair<std::list<CAIEvent *>::iterator, bool>::pair();
template __declspec(noinline) void std::list<CAIEvent *>::push_back(CAIEvent *const &);
template __declspec(noinline) void std::list<CAIEvent *>::push_front(CAIEvent *const &);

// FUNCTION: 0x00649990
void ClientAIMaster::DiscardDelayedPayload(int kind, void *payload)
{
    if (payload)
    {
        switch (kind)
        {
        case 1:
            g_VirtualMachine->DeleteScript(static_cast<CVirtualMachineScript *>(payload));
            break;
        }
    }
}

// The queue uses the standard list's out-of-line sentinel allocation.
// FUNCTION: 0x006499B0 std::list<void *>::_Buynode
template __declspec(noinline) std::list<void *>::_Nodeptr std::list<void *>::_Buynode();

static inline int CompareDelayedEventTime(const CAIEvent *event, int day, int ms)
{
    int queuedMs = event->dueMilliseconds;
    int queuedDay = event->dueDay;
    EC::WorldTimer *timer = g_clientExoApp->worldTimer;
    return timer->CompareTimes(queuedDay, queuedMs, day, ms);
}

// FUNCTION: 0x006499D0
int ClientAIMaster::IsFrontEventDue(int day, int time)
{
    if (delayedEvents.size() == 0)
        return 0;
    return CompareDelayedEventTime(delayedEvents.front(), day, time) <= 0;
}

// FUNCTION: 0x00649A20
CAIEvent *ClientAIMaster::PopFrontEvent()
{
    if (delayedEvents.size() == 0)
        return 0;
    return delayedEvents.PopFront();
}

// FUNCTION: 0x00649A40
ClientAIMaster::~ClientAIMaster()
{
    if (timer)
    {
        delete timer;
        timer = 0;
    }
}

// FUNCTION: 0x00649B30
ClientAIMaster::ClientAIMaster() : objectIds(-1), deferredRemovals(0), delayedEvents(0)
{
    walking = 0;
    timer = new ObjectTimer();
}

// FUNCTION: 0x00649BE0
int ClientAIMaster::AddObject(CGameObject *object)
{
    int n = 0;
    if (object != 0)
    {
        SmartData::Attribute<unsigned int> *attr = &object->CGameObject_data;
        if (attr->Get() == static_cast<unsigned int>(-1))
        {
        }
        else
        {
            int id = attr->Get();
            objectIds.push_back(id);
            n = n + 1;
        }
    }
    return n;
}

// FUNCTION: 0x00649C30
int ClientAIMaster::UnregisterObject(CGameObject *object)
{
    unsigned int id = object->CGameObject_data.Get();
    if (walking != 0)
    {
        deferredRemovals.push_back(id);
        return 1;
    }
    objectIds.ListRemoveValue(&id);
    return 1;
}

// FUNCTION: 0x00649C80
void ClientAIMaster::FlushDeferredRemovals()
{
    for (unsigned i = 0; i < deferredRemovals.InlineSize(); ++i)
    {
        objectIds.ListRemoveValue(&deferredRemovals[i]);
    }
    deferredRemovals.Clear(false);
}

// FUNCTION: 0x00649CF0
template <>
Core::ListQueue<CAIEvent *>::Cursor Core::ListQueue<CAIEvent *>::InsertListElementAfter(CAIEvent *const &value,
                                                                                        const Cursor &position)
{
    Cursor result;
    if (position.second)
    {
        result.first = position.first;
        ++result.first;
        result.first = insert(result.first, value);
        goto done;
    }
    push_back(value);
    result.first = end();
    --result.first;
done:
    result.second = true;
    return result;
}

// FUNCTION: 0x00649DB0 ECBase::ECList<CAIEvent *>::Insert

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
    ev->payload.data = state;
    int inserted = 0;
    delayedEvents.GetFirst(&pos);
    while (pos.second && !inserted)
    {
        CAIEvent *const &cur = pos.second ? *pos.first : delayedEvents.defaultValue;
        if (CompareDelayedEventTime(cur, day, time) == 1)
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
    ev->payload.data = state;
    int inserted = 0;
    delayedEvents.Top(&pos);
    while (pos.second && !inserted)
    {
        CAIEvent *const &cur = pos.second ? *pos.first : delayedEvents.defaultValue;
        if (CompareDelayedEventTime(cur, day, time) == -1)
        {
            delayedEvents.InsertListElementAfter(ev, pos);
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

// FUNCTION: 0x0064A100
void ClientAIMaster::UpdateObjectsPaused()
{
    walking = 1;
    unsigned int first = *objectIds.GetFirst(&walkCursor);
    CCObject *obj = g_clientExoApp->GetObjectById(first);
    ECBase::ECDynArray<void *> events(0);
    while (obj != 0)
    {
        if (obj->GetCreature() != 0)
        {
            obj->GetCreature()->UpdateModelOnScreen();
            obj->GetCreature()->UpdateSelectionRing(false);
            obj->GetCreature()->ApplyFade(false);
        }
        if (obj->AsPlaceable() != 0)
        {
            obj->AsPlaceable()->ApplyFade(false);
        }
        obj->UpdateFade();
        unsigned int id = *objectIds.GetNext_0xC(&walkCursor);
        obj = g_clientExoApp->GetObjectById(id);
    }
    walking = 0;
    FlushDeferredRemovals();
    float dt = 0.0f;
    VfxManager::Get()->Update(dt, false);
}

// FUNCTION: 0x0064A230
int ClientAIMaster::AddEventDeltaTime(int days, int ms, int caller, int target, int kind, void *state)
{
    int curDay;
    int curMs;
    int dueDay;
    int dueMs;
    g_clientExoApp->worldTimer->WorldTime(&curDay, &curMs);
    EC::WorldTimer *timer = g_clientExoApp->worldTimer;
    if (timer->AddTime(curDay, curMs, days, ms, &dueDay, &dueMs) == 0)
    {
        if (ms > 0u)
        {
            return AddEventLater(dueDay, dueMs, caller, target, kind, state);
        }
        return AddEventNow(dueDay, dueMs, caller, target, kind, state);
    }
    return 0;
}

// FUNCTION: 0x0064A2D0
void ClientAIMaster::Update()
{
    timer->Update();
    float dt = static_cast<unsigned int>(timer->deltaMilliseconds) * 0.001f;
    if (g_clientExoApp->worldClocksStopped)
    {
        UpdateObjectsPaused();
        return;
    }
    ECBase::ECList<unsigned int>::Cursor *cursor;
    int day;
    int ms;
    g_clientExoApp->worldTimer->WorldTime(&day, &ms);
    while (IsFrontEventDue(day, ms) == 1)
    {
        CAIEvent *ev = PopFrontEvent();
        if (ev)
        {
            int dueDay = ev->dueDay;
            int dueMs = ev->dueMilliseconds;
            ObjectId caller = ev->callerId;
            int kind = ev->kind;
            ObjectId target = ev->targetId;
            AIEventPayload payload = ev->payload;
            delete ev;
            CGameObject *obj = g_clientExoApp->GetGameObjectById(target);
            // CGameObject slot 6: the object as a CCObject (CCObject's is the
            // folded return-this 0x0079AF30)
            if (obj && obj->AsObject())
            {
                CCObject *p = obj->AsObject();
                if (p)
                {
                    p->EventHandler(kind, caller, payload, dueDay, dueMs);
                    continue;
                }
            }
            else if (target == ~0u && kind == 1 && payload.data != 0)
            {
                g_VirtualMachine->RunScriptSituation(payload.Situation(), -1, 0);
                continue;
            }
            DiscardDelayedPayload(kind, payload.data);
        }
    }
    walking = 1;
    cursor = &walkCursor;
    unsigned int first = *objectIds.GetFirst(cursor);
    unsigned int id;
    CCObject *obj = g_clientExoApp->GetObjectById(first);
    while (obj)
    {
        id = *objectIds.GetNext_0xC(cursor);
        obj->UpdateFade();
        obj->AIUpdate(dt);
        obj = g_clientExoApp->GetObjectById(id);
    }
    walking = 0;
    FlushDeferredRemovals();
    VfxManager::Get()->Update(dt, false);
    Animation::AnimationManager::Get()->ClearEvents(true);
    if (g_clientExoApp->projectileManager != 0)
    {
        float d = g_clientExoApp->worldTimer->GetDeltaSeconds();
        if (d > 0.0f)
            g_clientExoApp->projectileManager->Update(d);
    }
}
