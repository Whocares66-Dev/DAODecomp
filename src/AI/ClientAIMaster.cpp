#include "ClientAIMaster.h"
#include "CVirtualMachine.h"
#include <list>
#include <string>
#include <vector>
#include <windows.h>
#include "Stub.h"
#include "SmartData/Attribute.h"
#include "ObjectTimer.h"
#include "CAIEvent.h"
#include "EC/WorldTimer.h"
#include "CClientExoApp.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CCPlaceable.h"
#include "CProjectileManager.h"
#include "VfxManager.h"
#include "Animation/AnimationManager.h"
#include "ECBase/ECString.h"

extern CVirtualMachine *g_VirtualMachine;
extern CClientExoApp *g_clientExoApp;

// The exe calls these list members out of line.
namespace std
{
template <> pair<list<unsigned int>::iterator, bool>::pair(); // 0x005389F0
template <> pair<list<void *>::iterator, bool>::pair();       // 0x005389F0
template <> CAIEvent *&list<CAIEvent *>::front();             // 0x00697BF0
template <> list<void *>::iterator list<void *>::insert(iterator where,
                                                        void *const &value); // 0x00649AD0
template <> void list<unsigned int>::push_back(const unsigned int &value);   // 0x00698C30
template <> void list<void *>::push_back(void *const &value);                // 0x00698C30
} // namespace std

// FUNCTION: 0x00649990
void ClientAIMaster::DiscardDelayedPayload(int kind, void *payload)
{
    if (payload)
    {
        switch (kind)
        {
        case 1:
            g_VirtualMachine->DeleteScript((CVirtualMachineScript *)(payload));
            break;
        }
    }
}

// FUNCTION: 0x006499D0
int ClientAIMaster::IsFrontEventDue(int day, int time)
{
    if (delayedEvents.size() == 0)
        return 0;
    CAIEvent *e = delayedEvents.front();
    int ms = e->dueMilliseconds;
    int d = e->dueDay;
    EC::WorldTimer *w = g_clientExoApp->worldTimer;
    int r = w->CompareTimes(d, ms, day, time);
    return r <= 0;
}

// FUNCTION: 0x00649A20
void *ClientAIMaster::PopFrontEvent()
{
    if (delayedEvents.size() == 0)
        return 0;
    return delayedEvents.PopFront();
}

// FUNCTION: 0x00649A40
ClientAIMaster::~ClientAIMaster()
{
    Stub *t = (Stub *)(timer);
    if (t)
    {
        t->NoOp();
        ::operator delete(t);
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
int ClientAIMaster::AddObject(void *object)
{
    int n = 0;
    if (object != 0)
    {
        SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification> *attr =
            (SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                  SmartData::ObserverNotification> *)((char *)object + 4);
        if (attr->Get() == -1)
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
int ClientAIMaster::UnregisterObject(void *object)
{
    unsigned int id =
        (unsigned int)((SmartData::Attribute<void *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                             SmartData::ObserverNotification> *)((char *)object + 4))
            ->Get();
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
ECBase::ECList<void *>::Cursor ClientAIMaster::InsertListElementAfter<void *>(
    void *const &value, const ECBase::ECList<void *>::Cursor &position)
{
    ECBase::ECList<void *> &list = *(ECBase::ECList<void *> *)this;
    ECBase::ECList<void *>::Cursor result;
    if (position.second)
    {
        result.first = position.first;
        ++result.first;
        result.first = list.insert(result.first, value);
        goto done;
    }
    list.push_back(value);
    result.first = list.end();
    --result.first;
done:
    result.second = true;
    return result;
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
    int local_4;
    unsigned int local_8;
    int local_c;
    int local_10;
    g_clientExoApp->worldTimer->WorldTime(&local_4, &local_8);
    EC::WorldTimer *timer = g_clientExoApp->worldTimer;
    int iVar1 = timer->AddTime(local_4, local_8, days, ms, &local_c, &local_10);
    if (iVar1 == 0)
    {
        if ((unsigned)ms > 0)
        {
            return AddEventLater(local_c, local_10, caller, target, kind, state);
        }
        return AddEventNow(local_c, local_10, caller, target, kind, state);
    }
    return 0;
}

// FUNCTION: 0x0064A2D0
void ClientAIMaster::Update()
{
    int a4, a8, target, kind, t;
    void **payload;
    timer->Update();
    float dt = (float)(unsigned int)timer->unk8 * 0.001f;
    if (g_clientExoApp->worldClocksStopped)
    {
        UpdateObjectsPaused();
        return;
    }
    ECBase::ECList<unsigned int>::Cursor *cursor;
    int day;
    unsigned int ms;
    g_clientExoApp->worldTimer->WorldTime(&day, &ms);
    if (IsFrontEventDue(day, ms) == 1)
        do
        {
            CAIEvent *ev = (CAIEvent *)PopFrontEvent();
            if (ev)
            {
                a4 = ev->dueDay;
                a8 = ev->dueMilliseconds;
                t = ev->callerId;
                kind = ev->kind;
                target = ev->targetId;
                payload = (void **)ev->data;
                delete ev;
                CGameObject *obj = g_clientExoApp->GetGameObjectById(target);
                // CGameObject slot 6: the object as a CCObject (CCObject's is the
                // folded return-this 0x0079AF30)
                if (obj && obj->AsObject())
                {
                    CCObject *p = (CCObject *)obj->AsObject();
                    if (p)
                    {
                        p->EventHandler(kind, t, payload, a4, a8);
                        continue;
                    }
                }
                else if (target == -1 && kind == 1 && payload != 0)
                {
                    g_VirtualMachine->RunScriptSituation((void **)payload, -1, 0);
                    continue;
                }
                DiscardDelayedPayload(kind, payload);
            }
        } while (IsFrontEventDue(day, ms) == 1);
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
        obj = (CCObject *)g_clientExoApp->GetObjectById(id);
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

// FUNCTION: 0x006D3970
void ClientAIMaster::AppendCommaText(void *text)
{
    scriptNames = (scriptNames + *(ECBase::ECString *)text) + L",";
}
