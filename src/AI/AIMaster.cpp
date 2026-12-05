// The original translation unit of the object 0x0064A500..0x0064B570 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "AIMaster.h"
#include "AIMaster/LevelList.h"
#include "AIEventList.h"
#include "CClientExoApp.h"
#include "CGameObject.h"
#include "CCObject.h"
#include "CCArea.h"
#include "CCModule.h"
#include "CAIEvent.h"
#include "CVirtualMachine.h"
#include "EC/WorldTimer.h"
#include "PooledList.h"
#include "CSCommandHandler.h"
#include "CSSubActionHandler.h"
#include "EffectsManager.h"
#include "Gff4/BlockRef.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"

class CVirtualMachineScript;

extern CVirtualMachine *g_pVirtualMachine;

class DeletableObject
{
  public:
    virtual void Release(int freeMemory);
};

class AIEvent;

class AIEvent
{
  public:
    virtual void Release(int freeMemory);
    int dueDay;
    int dueMilliseconds;
    int callerId;
    int objectId;
    int type;
    void **data;
};

namespace Clock
{
unsigned __int64 Microseconds();

}

inline Container12::~Container12()
{
    reinterpret_cast<PooledList *>(this)->~PooledList();
}

__forceinline AIEventList::~AIEventList()
{
}

namespace World_Update
{
extern const int s_phaseBudgetsMicroseconds[5];

}

typedef void(__thiscall *VF)(void *);

// Container12 holds the pooled list's three-word storage.
static __forceinline PooledList *AsPooledList(Inner *storage)
{
    return reinterpret_cast<PooledList *>(storage);
}

extern "C" void __cdecl _invalid_parameter_noinfo();

extern CClientExoApp *g_clientExoApp;

// From src/Game/0x0064A500_Commands_Start.cpp
class CommandTarget
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual int Slot2(void *a, void *b);
    virtual void Slot3(int a);
};

class Commands
{
  public:
    char pad0[0x6c];
    CommandTarget *target;

    int Start(void *a, void *b);
    void End(int a);
};

// FUNCTION: 0x0064A500
int Commands::Start(void *a, void *b)
{
    return target->Slot2(a, b);
}

// From src/Game/0x0064A510_Commands_End.cpp
// FUNCTION: 0x0064A510
void Commands::End(int a)
{
    target->Slot3(a);
}

// From src/AI/0x0064A520_AIMaster_DeleteEventData.cpp
// FUNCTION: 0x0064A520
void AIMaster::DeleteEventData(int type, void *data)
{
    if (data != 0)
    {
        switch (type)
        {
        case 1:
            g_pVirtualMachine->DeleteScript((CVirtualMachineScript *)data);
            return;
        case 8:
        case 10:
        case 0x13:
        case 0x18:
            ((DeletableObject *)data)->Release(1);
        }
    }
}

// FUNCTION: 0x0064A580
inline __declspec(noinline) void AIEventList::PushFront(void *value)
{
    AsPooledList(data)->PushFront(value);
}

// FUNCTION: 0x0064A590
inline __declspec(noinline) void AIEventList::PushBack(void *value)
{
    AsPooledList(data)->PushBack(value);
}

// FUNCTION: 0x0064A5A0
inline __declspec(noinline) void *AIEventList::InsertAfter(void *value, void *afterNode)
{
    return AsPooledList(data)->InsertAfter(value, afterNode);
}

// FUNCTION: 0x0064A5B0
inline __declspec(noinline) void *AIEventList::InsertBefore(void *value, void *beforeNode)
{
    return AsPooledList(data)->InsertBefore(value, beforeNode);
}

// FUNCTION: 0x0064A5C0
inline __declspec(noinline) int AIEventList::GetCount()
{
    return AsPooledList(data)->count;
}

// FUNCTION: 0x0064A5D0
inline __declspec(noinline) void *AIEventList::GetNodeValue(void *node)
{
    return AsPooledList(data)->GetNodeValue(node);
}

// FUNCTION: 0x0064A5E0
inline __declspec(noinline) void *AIEventList::GetFrontValue()
{
    PooledList *list = AsPooledList(data);
    if (list->head == 0)
    {
        return 0;
    }
    return static_cast<void **>(list->head)[2];
}

// FUNCTION: 0x0064A5F0
inline __declspec(noinline) void *AIEventList::StepBack(void **iterator)
{
    return AsPooledList(data)->StepBack(iterator);
}

// FUNCTION: 0x0064A600
inline __declspec(noinline) void *AIEventList::GetBackNode()
{
    return AsPooledList(data)->tail;
}

// FUNCTION: 0x0064A610
inline __declspec(noinline) int AIEventList::IsEmpty()
{
    return AsPooledList(data)->head == 0;
}

// FUNCTION: 0x0064A620
inline __declspec(noinline) void *AIEventList::PopFront()
{
    return AsPooledList(data)->PopFront();
}

// FUNCTION: 0x0064A630
int AIMaster::AddEventNow(int param_1, int param_2, int param_3, int param_4, int param_5, void *param_6)
{
    CAIEvent *node = new CAIEvent();
    node->dueDay = param_1;
    node->dueMilliseconds = param_2;
    node->callerId = param_3;
    node->targetId = param_4;
    node->kind = param_5;
    node->data = param_6;
    int found = 0;
    void *it = eventQueue.GetFrontNode();
    while (it != 0 && !found)
    {
        int *pv = (int *)eventQueue.GetNodeValue(it);
        int b = pv[2];
        int a = pv[1];
        EC::WorldTimer *wt = g_clientExoApp->worldTimer;
        if (wt->CompareTimes(a, b, param_1, param_2) == 1)
        {
            eventQueue.InsertBefore(node, it);
            found = 1;
        }
        else
        {
            eventQueue.StepForward(&it);
        }
    }
    if (!found)
        eventQueue.PushBack(node);
    return 1;
}

// FUNCTION: 0x0064A740
int AIMaster::AddEventLater(int day, int time, int param_3, int param_4, int param_5, void *param_6)
{
    int inserted;
    CAIEvent *node = new CAIEvent();
    inserted = 0;
    node->dueDay = day;
    node->dueMilliseconds = time;
    node->callerId = param_3;
    node->targetId = param_4;
    node->kind = param_5;
    node->data = param_6;
    void *back = eventQueue.GetBackNode();
    if (back != 0)
    {
        do
        {
            if (inserted)
                break;
            CAIEvent *ev = (CAIEvent *)eventQueue.GetNodeValue(back);
            int ms1 = ev->dueMilliseconds;
            int day1 = ev->dueDay;
            EC::WorldTimer *wt = g_clientExoApp->worldTimer;
            if (wt->CompareTimes(day1, ms1, day, time) == -1)
            {
                eventQueue.InsertAfter(node, back);
                inserted = 1;
            }
            else
            {
                eventQueue.StepBack(&back);
            }
        } while (back != 0);
    }
    if (!inserted)
    {
        eventQueue.PushFront(node);
    }
    return 1;
}

// From src/AI/0x0064A850_AIMaster_EventPending.cpp
// FUNCTION: 0x0064A850
int AIMaster::EventPending(int param_1, int param_2)
{
    if (eventQueue.IsEmpty() == 1)
    {
        return 0;
    }
    int *pv = (int *)eventQueue.GetFrontValue();
    int b = pv[2];
    int a = pv[1];
    EC::WorldTimer *wt = g_clientExoApp->worldTimer;
    int r = wt->CompareTimes(a, b, param_1, param_2);
    return r <= 0;
}

// From src/AI/0x0064A8A0_AIMaster_PopEvent.cpp
// FUNCTION: 0x0064A8A0
void *AIMaster::PopEvent()
{
    if (eventQueue.IsEmpty() == 1)
    {
        return 0;
    }
    return eventQueue.PopFront();
}

// From src/AI/0x0064A8C0_AIMaster_ProcessEvent.cpp
// FUNCTION: 0x0064A8C0
void AIMaster::ProcessEvent(AIEvent **ev)
{
    AIEvent *e = *ev;
    if (e == 0)
    {
        return;
    }
    int a4 = e->dueDay;
    int a2 = e->dueMilliseconds;
    int y = e->callerId;
    int type = e->type;
    int objectId = e->objectId;
    void **p = e->data;
    e->Release(1);
    *ev = 0;
    CGameObject *obj = (CGameObject *)g_clientExoApp->GetGameObjectById(objectId);
    if (obj != 0)
    {
        if (obj->AsObject() != 0)
        {
            CCObject *h = obj->AsObject();
            if (h == 0)
            {
                return;
            }
            h->EventHandler(type, y, p, a4, a2);
            return;
        }
        if (obj->objectType == 4)
        {
            ((CCArea *)obj->AsArea())->HandleEvent(type, y, p, a4, a2);
            return;
        }
        if (obj->objectType == 3)
        {
            ((CCModule *)obj->AsModule())->EventHandler(type, y, p, a4, a2);
            return;
        }
    }
    if (p != 0)
    {
        DeleteEventData(type, p);
    }
}

// FUNCTION: 0x0064A9D0
void AIMaster::WriteEventQueue(void *saveRef)
{
    void *node;
    int elem[2];
    int out[2];
    Gff4::Handle rec;
    Gff4::BlockRef list;
    Gff4::Handle handle;
    unsigned int index;
    ((Gff4::BlockRef *)saveRef)->GetGenericListField(&list, 0x40f6);
    index = 0;
    elem[0] = 0;
    if (list.block != 0)
    {
        AIEventList *q = &eventQueue;
        rec.block = 0;
        rec.blockOffset = 0;
        rec.typeWord = 0;
        unsigned int n = q->GetCount();
        list.ResizeList(n);
        node = q->GetFrontNode();
        while (node != 0)
        {
            CAIEvent *ev = (CAIEvent *)q->GetNodeValue(node);
            int *ep = (int *)list.GetGenericListElement(out, index);
            elem[0] = ep[0];
            elem[1] = ep[1];
            if (elem[0] != 0)
            {
                unsigned int t = ev->GetSaveStructType();
                ((Gff4::BlockRef *)&elem)->NewStructBlock(t);
                Gff4::Handle resolved;
                rec = *((Gff4::BlockRef *)&elem)->ResolveStruct(&resolved);
                if (rec.block != 0)
                {
                    ev->WriteToSave(&rec);
                }
            }
            q->StepForward(&node);
            index = index + 1;
        }
    }
}

// From src/AI/0x0064AAD0_AIMaster_Load.cpp
// FUNCTION: 0x0064AAD0
int AIMaster::Load(Gff4::BlockRef *save)
{
    int elem[2];
    int elemOut[2];
    Gff4::Handle handle;
    Gff4::BlockRef list;

    save->GetGenericListField(&list, 0x40f6);
    elem[0] = 0;
    handle.block = 0;
    handle.blockOffset = 0;
    handle.typeWord = 0;
    unsigned int count = list.GetListCount();
    unsigned int index = 0;
    if (count > 0)
    {
        do
        {
            int *p = (int *)list.GetGenericListElement(elemOut, index);
            elem[0] = p[0];
            elem[1] = p[1];
            if (elem[0] != 0)
            {
                Gff4::Handle resolved;
                handle = *((Gff4::BlockRef *)elem)->ResolveStruct(&resolved);
                if (handle.block != 0)
                {
                    CAIEvent *ev = new CAIEvent();
                    int ok = ev->ReadFromSave((Gff4::BlockRef *)&handle);
                    if (ok == 0)
                    {
                        delete ev;
                    }
                    else
                    {
                        eventQueue.PushBack(ev);
                    }
                }
            }
            index = index + 1;
        } while (index < count);
    }
    return 1;
}

// From src/AI/0x0064AC10_AIMaster_LevelList_NextObject.cpp
// FUNCTION: 0x0064AC10 AIMaster::LevelList::NextObject
CCObject *AIMaster::LevelList::NextObject()
{
    int count = objectIds.InlineSize();
    if (count != 0)
    {
        ++cursor;
        if (cursor >= static_cast<int>(objectIds.InlineSize()))
        {
            cursor = 0;
        }
        unsigned int id = objectIds[cursor];
        CClientExoApp *app = g_clientExoApp;
        CGameObject *obj = app->GetGameObjectById(id);
        if (obj && obj->AsObject())
        {
            return obj->AsObject();
        }
    }
    return 0;
}

// From src/AI/0x0064AC80_AIMaster_ClearEvents.cpp
// FUNCTION: 0x0064AC80
void AIMaster::ClearEvents()
{
    AIEventList *q = &eventQueue;
    while (!q->IsEmpty())
    {
        AIEvent *e = (AIEvent *)q->PopFront();
        int type = e->type;
        AIEvent *ev = e;
        if (type == 0xb)
        {
            ProcessEvent(&ev);
        }
        else
        {
            DeleteEventData(type, e->data);
            e->Release(1);
        }
    }
}

// From src/AI/0x0064ACE0_AIMaster_AddEventDeltaTime.cpp
// FUNCTION: 0x0064ACE0
int AIMaster::AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, void *a6)
{
    int outMs;
    int outDay;
    unsigned int curMs;
    int curDay;
    g_clientExoApp->worldTimer->WorldTime(&curDay, &curMs);
    EC::WorldTimer *wt = g_clientExoApp->worldTimer;
    if (wt->AddTime(curDay, curMs, days, ms, &outDay, &outMs) == 0)
    {
        if ((unsigned)ms > 0u)
        {
            return AddEventLater(outDay, outMs, a3, a4, a5, a6);
        }
        return AddEventNow(outDay, outMs, a3, a4, a5, a6);
    }
    return 0;
}

static __forceinline CAIEvent *InitNewEvent(CAIEvent *ev, ObjectId callerId, ObjectId targetId, int kind)
{
    volatile CAIEvent *fields = ev;
    fields->dueDay = 0;
    fields->dueMilliseconds = 0;
    fields->callerId = callerId;
    fields->targetId = targetId;
    fields->kind = kind;
    return ev;
}

static __forceinline void SendNewEvent(AIMaster *self, CAIEvent *ev, void *data)
{
    ev->data = data;
    self->ProcessEvent((AIEvent **)&ev);
}

// FUNCTION: 0x0064AD80
int AIMaster::DeliverNow(ObjectId callerId, ObjectId targetId, int kind, void *data)
{
    SendNewEvent(this, InitNewEvent(new CAIEvent(), callerId, targetId, kind), data);
    return 1;
}

// From src/AI/0x0064AE30_AIMaster_UpdateState.cpp
// FUNCTION: 0x0064AE30
void AIMaster::UpdateState(int param_1, int param_2, unsigned char param_3)
{
    static unsigned int s_unboundedQueueLength = 500;
    static unsigned int s_eventsPerBudgetStep = 10;
    static int s_budgetMicrosecondsPerStep = 100;
    bool bVar1 = true;
    if (param_3 == 0 || (unsigned int)eventQueue.GetCount() > s_unboundedQueueLength)
    {
        param_3 = bVar1;
    }
    else
    {
        param_3 = 0;
    }
    unsigned __int64 budget = (eventQueue.GetCount() / s_eventsPerBudgetStep) * s_budgetMicrosecondsPerStep + 1000U;
    unsigned __int64 start = Clock::Microseconds();
    int iVar4 = EventPending(param_1, param_2);
    if (iVar4 == 0)
    {
        return;
    }
    do
    {
        if (!param_3 && !bVar1)
        {
            unsigned __int64 elapsed = Clock::Microseconds() - start;
            if (elapsed > budget)
            {
                return;
            }
        }
        void *ev = PopEvent();
        ProcessEvent((AIEvent **)&ev);
        bVar1 = false;
        iVar4 = EventPending(param_1, param_2);
    } while (iVar4 != 0);
}

// From src/AI/0x0064AF00_AIMaster_Update.cpp
// FUNCTION: 0x0064AF00
void AIMaster::Update(unsigned char param_1)
{
    int b = 0;
    unsigned int a = 0;
    g_clientExoApp->worldTimer->WorldTime(&b, &a);
    UpdateState(b, a, param_1);
}

// From src/AI/0x0064AF50_AIMaster_AIMaster.cpp
// FUNCTION: 0x0064AF50
AIMaster::~AIMaster()
{
    EffectsManager *em = effectsManager;
    if (em != 0)
    {
        em->~EffectsManager();
        ::operator delete(em);
        effectsManager = 0;
    }
    if (commandHandler != 0)
    {
        delete commandHandler;
        commandHandler = 0;
    }
    if (subActionHandler != 0)
    {
        delete subActionHandler;
        subActionHandler = 0;
    }
}

// From src/AI/0x0064B010_AIMaster_UpdateObjects.cpp
// FUNCTION: 0x0064B010
void AIMaster::UpdateObjects()
{
    if (g_clientExoApp->worldClocksStopped != 0)
    {
        return;
    }
    bool unlimited = g_clientExoApp->GetGameMode() == 9;
    Update(!unlimited);
    void *area = g_clientExoApp->GetControlledCreatureArea();
    if (area != 0)
    {
        ((CCArea *)area)->RebuildCreatureTree();
    }
    int first;
    int carry = 0;
    const int *bud = &World_Update::s_phaseBudgetsMicroseconds[4];
    LevelList *list = &levelLists[4];
    int done;
    void *firstObj;
    do
    {
        unsigned __int64 start = Clock::Microseconds();
        __int64 budget = (__int64)(*bud - carry);
        if (budget <= 0)
        {
            budget = 0;
        }
        first = 1;
        done = 0;
        firstObj = 0;
        unsigned __int64 now;
        do
        {
            now = Clock::Microseconds();
            if (first == 1 || unlimited || (__int64)(now - start) <= budget)
            {
                void *obj = list->NextObject();
                if (first == 1)
                {
                    firstObj = obj;
                }
                scriptNames.Assign(L"");
                recordScriptNames = 0;
                unk94 = 0;
                unk98 = 0;
                unk9C = -1;
                if (obj == 0 || (obj == firstObj && first != 1))
                {
                    done = 1;
                }
                else if (*((char *)obj + 0x2c5) != 0)
                {
                    ((VF)(*(void ***)obj)[0x15c / 4])(obj);
                    ((VF)(*(void ***)obj)[0x64 / 4])(obj);
                }
                first = 0;
                if (done)
                {
                    break;
                }
            }
        } while (unlimited || (__int64)(now - start) <= budget);
        int elapsed = (int)Clock::Microseconds() - (int)start;
        int used = elapsed - *bud;
        carry += (used < 0) ? 0 : used;
        list = list - 1;
        bud = bud - 1;
    } while ((int)bud >= (int)&World_Update::s_phaseBudgetsMicroseconds[0]);
    if (g_clientExoApp->GetModule() != 0)
    {
        g_clientExoApp->GetModule()->UpdateAreaList();
    }
}

// From src/AI/0x0064B210_AIMaster_LevelList_Remove.cpp
// FUNCTION: 0x0064B210
int AIMaster::LevelList::Remove(unsigned int objectId)
{
    if (objectIds.VectorContains(objectId) == true)
    {
        objectIds.RemoveValue(objectId);
    }
    return 1;
}

// FUNCTION: 0x0064B240
int AIMaster::ClearAILevel(void *object)
{
    CCObject *obj = (CCObject *)object;
    unsigned int level = obj->aiLevel;
    if (level <= 4)
    {
        unsigned int objectId = obj->CGameObject_data.Get();
        int r = levelLists[level].Remove(objectId);
        if (r == 1)
        {
            obj->SetAILevel(-1);
        }
        return r;
    }
    return 0;
}

// From src/AI/0x0064B290_AIMaster_LevelList_LevelList.cpp
// FUNCTION: 0x0064B290
AIMaster::LevelList::LevelList() : objectIds(0), cursor(0)
{
}

// From src/AI/0x0064B2B0_AIMaster_LevelList_AddUnique.cpp
// FUNCTION: 0x0064B2B0
int AIMaster::LevelList::AddUnique(unsigned int objectId)
{
    if (objectIds.IndexOf(objectId) == -1)
    {
        objectIds.push_back(objectId);
    }
    return 1;
}

// From src/AI/0x0064B2E0_AIMaster_AIMaster.cpp
// FUNCTION: 0x0064B2E0
AIMaster::AIMaster() : recordScriptNames(0)
{
    effectsManager = new EffectsManager();
    effectsManager->InitHandlerTables();
    commandHandler = new CSCommandHandler();
    commandHandler->Initialize();
    subActionHandler = new CSSubActionHandler();
    subActionHandler->Initialize();
}

// FUNCTION: 0x0064B400
int AIMaster::SetAILevel(CCObject *object, unsigned int level)
{
    if (level > 4 || object == 0)
        return 0;
    CCObject *obj = object;
    if (obj->aiLevel != -1)
        ClearAILevel(obj);
    int r = ((int)level == -1) ? 1 : levelLists[level].AddUnique(obj->CGameObject_data.Get());
    if (r)
        obj->SetAILevel(level);
    return r;
}

static __forceinline void AddTemplateField(Gff4::Template &t, unsigned int id, unsigned int type)
{
    t.AddField(id, Gff4::FieldType(type));
}

// FUNCTION: 0x0064B480
int AIMaster::ForScript_SetAILevel(CCObject *object, unsigned int level)
{
    if (object->aiLevelLock == 0)
    {
        if (object->aiLevel == level)
            return 1;
        if (level == 0xffffffff)
            return ClearAILevel(object);
        if (level <= 4)
            return SetAILevel(object, level);
    }
    return 0;
}

// FUNCTION: 0x0064B4D0
int AIMaster::DefineSaveStruct(void *gffSchema)
{
    CAIEvent::RegisterSaveStructs((Gff4::RootedFile *)gffSchema);
    Gff4::Template local(0x534d4941);
    AddTemplateField(local, 0x40f6, 0xa000ffff);
    return ((Gff4::RootedFile *)gffSchema)->AddTemplate(&local);
}

// From src/AI/0x0064B750_AIMaster_RefreshPerceptionForGroupChange.cpp

// the element access as the exe inlines it here: the null-start count test,
// then the vector's checked operator[] through a copied iterator

namespace
{
struct CreatureIdIterator
{
    const void *container;
    unsigned int *ptr;
    __forceinline CreatureIdIterator(unsigned int *p, const void *v) : ptr(p), container(v)
    {
    }
    __forceinline CreatureIdIterator &operator+=(int n)
    {
        ptr += n;
        return *this;
    }
    __forceinline CreatureIdIterator operator+(int n) const
    {
        CreatureIdIterator t = *this;
        return t += n;
    }
};

} // namespace

static __forceinline unsigned int &CreatureIdAt(ECBase::ECDynArray<unsigned int> *v, unsigned int i)
{
    if (i < v->InlineSize())
    {
        if (!(i < v->InlineSize()))
            _invalid_parameter_noinfo();
        return *(CreatureIdIterator(v->RawFirst(), v) + i).ptr;
    }
    return ECBase::ECDynArray<unsigned int>::s_default;
}

namespace World_Update
{
extern const int s_phaseBudgetsMicroseconds[5] = {128, 192, 480, 1200, 3000};
}
