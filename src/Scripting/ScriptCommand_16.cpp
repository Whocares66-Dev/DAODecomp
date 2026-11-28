#include "ScriptVariableTable.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "ScriptVariableKey.h"
#include "Stub.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "SmartData/Attribute.h"
#include "CommandPool.h" // verified class header (tools/adopt.py)

class GameObject
{
  public:
    virtual void *Slot0();
    virtual void *Slot1();
    virtual void *Slot2();
    virtual void *Slot3();
    virtual void *Slot4();
    virtual void *Slot5();
    virtual void *Slot6();
    virtual void *Slot7();
    int pad0[4];
    unsigned char type;
};

void __cdecl Free(void *p);

class PartyPickerGuiStatus
{
  public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void SetStatus(int status);
};

class CCParty
{
  public:
    char pad0[0x74];
    PartyPickerGuiStatus partyPickerGuiStatus;
};

class ArmyControl
{
  public:
    void ForScript_SetPlotActionCount(unsigned int id, unsigned int count);
};

class CCItem
{
  public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void ForScript_DestroyObject(int);
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void SetStackSize(int);
    char pad0[0x5f0 - 4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        stackSize;
    int GetMaxStackSize();
    bool IsStackable();
};

extern CClientExoApp *g_clientExoApp;

struct Inventory;
struct Money;

namespace SmartData
{
class AttributeInventory
{
  public:
    Inventory &Get();
};
class AttributeMoney
{
  public:
    Money &Get();
};
class AttributeInt
{
  public:
    int Get();
};
} // namespace SmartData

struct Inventory
{
    char pad0[0x28];
    SmartData::AttributeMoney money;
};

struct Money
{
    char pad0[0x90];
    SmartData::AttributeInt total;
};

struct CCCreature
{
    char pad0[0xbf0];
    SmartData::AttributeInventory inventory;
};

class EngineStructure
{
  public:
    int unk0;
    CDataArrays *data;
};

// From src/Scripting/0x00657070_ScriptCommand_SETLOCALPLAYER.cpp
// FUNCTION: 0x00657070
int ScriptCommand::SETLOCALPLAYER(int, int)
{
    ECBase::ECString name;
    int objectId;
    int *structure;
    unsigned int keyStorage[2];
    ScriptVariableKey &key = *(ScriptVariableKey *)keyStorage;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(5, (void **)(int *)&structure) == 0)
        return -639;
    GameObject *go = (GameObject *)g_clientExoApp->GetGameObjectById(objectId);
    if (go != 0)
    {
        ScriptVariableTable *sb;
        if (go->type == 4)
        {
            char *p = (char *)go->Slot2();
            p += 0x260;
            sb = (ScriptVariableTable *)p;
        }
        else if (go->type == 3)
        {
            char *p = (char *)go->Slot7();
            p += 0x394;
            sb = (ScriptVariableTable *)p;
        }
        else
        {
            if (go->Slot6() == 0)
                sb = 0;
            else
            {
                char *p = (char *)go->Slot6();
                p += 0x2e0;
                sb = (ScriptVariableTable *)p;
            }
        }
        if (sb != 0)
        {
            key.ScriptVariableKey_wstring((void *)((Stub *)g_pVirtualMachine)->GetDword_0x0(), &name, 1);
            sb->ForScript_SetLocalPlayer(&key, *structure, 0, true);
        }
    }
    Free(structure);
    return 0;
}

// From src/Scripting/0x00663660_ScriptCommand_SETPARTYPICKERGUISTATUS.cpp
// FUNCTION: 0x00663660
int ScriptCommand::SETPARTYPICKERGUISTATUS(int, int)
{
    int status = 0;
    if (g_pVirtualMachine->StackPopInteger(&status) == 0)
        return -639;
    CCParty *party = g_clientExoApp->GetParty();
    party->partyPickerGuiStatus.SetStatus(status);
    return 0;
}

// From src/Scripting/0x00665A50_ScriptCommand_SETPLOTACTIONCOUNT.cpp
// FUNCTION: 0x00665A50
int ScriptCommand::SETPLOTACTIONCOUNT(int, int)
{
    int a;
    int b;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    CCModule *m = g_clientExoApp->GetModule();
    if (m->armyControl != 0)
    {
        m->armyControl->ForScript_SetPlotActionCount(a, b);
    }
    return 0;
}

// From src/Scripting/0x0066A8A0_ScriptCommand_SETITEMSTACKSIZE.cpp
// FUNCTION: 0x0066A8A0
int ScriptCommand::SETITEMSTACKSIZE(int, int)
{
    int n = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&n) == 0)
        return -639;
    CCItem *item = g_clientExoApp->GetItemById(obj);
    if (item != 0 && item->IsStackable())
    {
        int m = item->GetMaxStackSize();
        int v;
        if (n < m)
            v = n;
        else
            v = item->GetMaxStackSize();
        int r;
        if (v < 0)
        {
            n = 0;
        }
        else
        {
            if (n >= item->GetMaxStackSize())
                n = item->GetMaxStackSize();
        }
        r = n;
        int cur = item->stackSize.Get();
        if (r != cur)
        {
            item->SetStackSize(r);
            if (n <= 0)
                item->ForScript_DestroyObject(0);
        }
    }
    return 0;
}

// From src/Scripting/0x0066A980_ScriptCommand_GETGOLD.cpp
// FUNCTION: 0x0066A980
int ScriptCommand::GETGOLD(int, int)
{
    int obj;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
    {
        value = c->inventory.Get().money.Get().total.Get();
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}

// From src/Scripting/0x0066EE60_ScriptCommand_SETCOMMANDFLOAT.cpp
// FUNCTION: 0x0066EE60
int ScriptCommand::SETCOMMANDFLOAT(int, int)
{
    EngineStructure *cs;
    float f;
    int idx;
    f = 0.0f;
    cs = 0;
    idx = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void **)&cs) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    if (cs != 0)
        cs->data->SetFloat(idx, f);
    if (g_pVirtualMachine->StackPushEngineStructure(2, cs) == 0)
        return -638;
    reinterpret_cast<CommandPool *>(this)->ReleaseCommand(&cs);
    return 0;
}
