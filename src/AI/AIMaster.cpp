#include "AIMaster.h"
#include "CVirtualMachine.h"
#include "EC/WorldTimer.h"  // verified class header (tools/adopt.py)
#include "AIEventList.h"
#include "CClientExoApp.h"
#include "CCArea.h"
#include "CCModule.h"
#include "CAIEvent.h"
#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#include "PooledList.h"  // verified class header (tools/adopt.py)
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "CSCommandHandler.h"
#include "CSSubActionHandler.h"
#include "EffectsManager.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"

class CVirtualMachineScript;

extern CVirtualMachine* g_pVirtualMachine;

class DeletableObject {
public:
    virtual void Release(int freeMemory);
};

class AIEvent;

class GameObject;

class CCArea;

class CCModule;

class AIEvent {
public:
    virtual void Release(int freeMemory);
    int unk4;
    int unk8;
    int unkC;
    int objectId;
    int type;
    void** data;
};

class GameObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual CCArea* vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual GameObject* vf18();
    virtual CCModule* vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9c();
    virtual void vfa0();
    virtual void vfa4();
    virtual void vfa8();
    virtual void vfac();
    virtual void vfb0();
    virtual void vfb4();
    virtual void vfb8();
    virtual void vfbc();
    virtual void vfc0();
    virtual void vfc4();
    virtual void vf0c8(int type, int a2, void** p, int a4, int a5);
    char pad0[0x10];
    unsigned char kind;
};

namespace Clock {
unsigned __int64 Microseconds();
}

__forceinline AIEventList::~AIEventList()
{
    reinterpret_cast<PooledList*>(this)->~PooledList();
}

extern int DAT_00b06afc[5];

class LevelList {
public:
    void* NextObject();
    char pad0[0x14];
};

typedef void (__thiscall *VF)(void*);


// From src/AI/0x0064A520_AIMaster_DeleteEventData.cpp
// FUNCTION: 0x0064A520
void AIMaster::DeleteEventData(int type, void* data)
{
    if (data != 0) {
        switch (type) {
        case 1:
            g_pVirtualMachine->DeleteScript((CVirtualMachineScript*)data);
            return;
        case 8:
        case 10:
        case 0x13:
        case 0x18:
            ((DeletableObject*)data)->Release(1);
        }
    }
}

// From src/AI/0x0064A850_AIMaster_EventPending.cpp
// FUNCTION: 0x0064A850
int AIMaster::EventPending(int param_1, int param_2)
{
    if (eventQueue.IsEmpty() == 1) {
        return 0;
    }
    int* pv = (int*)eventQueue.GetFrontValue();
    int b = pv[2];
    int a = pv[1];
    EC::WorldTimer* wt = g_clientExoApp->worldTimer;
    int r = wt->CompareTimes(a, b, param_1, param_2);
    return r <= 0;
}

// From src/AI/0x0064A8A0_AIMaster_PopEvent.cpp
// FUNCTION: 0x0064A8A0
void* AIMaster::PopEvent() {
    if (eventQueue.IsEmpty() == 1) {
        return 0;
    }
    return eventQueue.PopFront();
}

// From src/AI/0x0064A8C0_AIMaster_ProcessEvent.cpp
// FUNCTION: 0x0064A8C0
void AIMaster::ProcessEvent(AIEvent** ev)
{
    AIEvent* e = *ev;
    if (e == 0) {
        return;
    }
    int a4 = e->unk4;
    int a2 = e->unk8;
    int y = e->unkC;
    int type = e->type;
    int objectId = e->objectId;
    void** p = e->data;
    e->Release(1);
    *ev = 0;
    GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(objectId);
    if (obj != 0) {
        if (obj->vf18() != 0) {
            GameObject* h = obj->vf18();
            if (h == 0) {
                return;
            }
            h->vf0c8(type, y, p, a4, a2);
            return;
        }
        if (obj->kind == 4) {
            obj->vf08()->HandleEvent(type, y, p, a4, a2);
            return;
        }
        if (obj->kind == 3) {
            obj->vf1c()->EventHandler(type, y, p, a4, a2);
            return;
        }
    }
    if (p != 0) {
        DeleteEventData(type, p);
    }
}

// From src/AI/0x0064AAD0_AIMaster_Load.cpp
// FUNCTION: 0x0064AAD0
int AIMaster::Load(Gff4::BlockRef* save)
{
    int elem[2];
    int elemOut[2];
    Gff4::Handle handle;
    Gff4::BlockRef list;

    save->GetGenericListField(&list, 0x40f6);
    elem[0] = 0;
    handle.block = 0;
    handle.unk4 = 0;
    handle.typeWord = 0;
    unsigned int count = list.GetListCount();
    unsigned int index = 0;
    if (count > 0) {
        do {
            int* p = (int*)list.GetGenericListElement(elemOut, index);
            elem[0] = p[0];
            elem[1] = p[1];
            if (elem[0] != 0) {
                handle = ((Gff4::BlockRef*)elem)->ResolveStruct();
                if (handle.block != 0) {
                    CAIEvent* ev = new CAIEvent();
                    int ok = ev->ReadFromSave((Gff4::BlockRef*)&handle);
                    if (ok == 0) {
                        delete ev;
                    } else {
                        eventQueue.PushBack(ev);
                    }
                }
            }
            index = index + 1;
        } while (index < count);
    }
    return 1;
}

// From src/AI/0x0064AC80_AIMaster_ClearEvents.cpp
// FUNCTION: 0x0064AC80
void AIMaster::ClearEvents()
{
    AIEventList* q = &eventQueue;
    while (!q->IsEmpty()) {
        AIEvent* e = (AIEvent*)q->PopFront();
        int type = e->type;
        AIEvent* ev = e;
        if (type == 0xb) {
            ProcessEvent(&ev);
        } else {
            DeleteEventData(type, e->data);
            e->Release(1);
        }
    }
}

// From src/AI/0x0064ACE0_AIMaster_AddEventDeltaTime.cpp
// FUNCTION: 0x0064ACE0
int AIMaster::AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6)
{
    int outMs;
    int outDay;
    unsigned int curMs;
    int curDay;
    g_clientExoApp->worldTimer->WorldTime(&curDay, &curMs);
    EC::WorldTimer* wt = g_clientExoApp->worldTimer;
    if (wt->AddTime(curDay, curMs, days, ms, &outDay, &outMs) == 0) {
        if ((unsigned)ms > 0u) {
            return AddEventLater(outDay, outMs, a3, a4, a5, a6);
        }
        return AddEventNow(outDay, outMs, a3, a4, a5, a6);
    }
    return 0;
}

// From src/AI/0x0064AE30_AIMaster_UpdateState.cpp
// FUNCTION: 0x0064AE30
void AIMaster::UpdateState(int param_1, int param_2, unsigned char param_3)
{
    static unsigned int s_unboundedQueueLength;
    static unsigned int s_eventsPerBudgetStep;
    static int s_budgetMicrosecondsPerStep;
    bool bVar1 = true;
    if (param_3 != 0) {
        unsigned int c = eventQueue.GetCount();
        param_3 = 0;
        if (c > s_unboundedQueueLength) {
            param_3 = bVar1;
        }
    } else {
        param_3 = bVar1;
    }
    unsigned __int64 budget = (eventQueue.GetCount() / s_eventsPerBudgetStep) * s_budgetMicrosecondsPerStep + 1000U;
    unsigned __int64 start = Clock::Microseconds();
    int iVar4 = EventPending(param_1, param_2);
    if (iVar4 == 0) {
        return;
    }
    do {
        if (!param_3 && !bVar1) {
            unsigned __int64 elapsed = Clock::Microseconds() - start;
            if (elapsed > budget) {
                return;
            }
        }
        void* ev = PopEvent();
        ProcessEvent((AIEvent**)&ev);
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
    EffectsManager* em = effectsManager;
    if (em != 0) {
        em->~EffectsManager();
        ::operator delete(em);
        effectsManager = 0;
    }
    if (commandHandler != 0) {
        delete commandHandler;
        commandHandler = 0;
    }
    if (subActionHandler != 0) {
        delete subActionHandler;
        subActionHandler = 0;
    }
}

// From src/AI/0x0064B010_AIMaster_UpdateObjects.cpp
// FUNCTION: 0x0064B010
void AIMaster::UpdateObjects()
{
    if (g_clientExoApp->worldClocksStopped != 0) {
        return;
    }
    bool unlimited = g_clientExoApp->GetGameMode() == 9;
    Update(!unlimited);
    void* area = g_clientExoApp->GetControlledCreatureArea();
    if (area != 0) {
        ((CCArea*)area)->RebuildCreatureTree();
    }
    int first;
    int carry = 0;
    int* bud = &DAT_00b06afc[4];
    LevelList* list = &levelLists[4];
    int done;
    void* firstObj;
    do {
        unsigned __int64 start = Clock::Microseconds();
        __int64 budget = (__int64)(*bud - carry);
        if (budget <= 0) {
            budget = 0;
        }
        first = 1;
        done = 0;
        firstObj = 0;
        unsigned __int64 now;
        do {
            now = Clock::Microseconds();
            if (first == 1 || unlimited || (__int64)(now - start) <= budget) {
                void* obj = list->NextObject();
                if (first == 1) {
                    firstObj = obj;
                }
                scriptNames.Assign(L"");
                recordScriptNames = 0;
                unk94 = 0;
                unk98 = 0;
                unk9C = -1;
                if (obj == 0 || (obj == firstObj && first != 1)) {
                    done = 1;
                } else if (*((char*)obj + 0x2c5) != 0) {
                    ((VF)(*(void***)obj)[0x15c / 4])(obj);
                    ((VF)(*(void***)obj)[0x64 / 4])(obj);
                }
                first = 0;
                if (done) {
                    break;
                }
            }
        } while (unlimited || (__int64)(now - start) <= budget);
        int elapsed = (int)Clock::Microseconds() - (int)start;
        int used = elapsed - *bud;
        carry += (used < 0) ? 0 : used;
        list = list - 1;
        bud = bud - 1;
    } while ((int)bud >= (int)&DAT_00b06afc[0]);
    if (g_clientExoApp->GetModule() != 0) {
        g_clientExoApp->GetModule()->UpdateAreaList();
    }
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

// From src/AI/0x006705F0_AIMaster_AppendCommaText.cpp
// FUNCTION: 0x006705F0
void AIMaster::AppendCommaText(const wchar_t* text)
{
    if (recordScriptNames != 0) {
        scriptNames = (scriptNames + text) + L',';
    }
}
