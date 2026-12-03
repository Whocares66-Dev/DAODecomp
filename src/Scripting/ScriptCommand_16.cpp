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
#include "CCParty.h"
#include "ArmyControl.h"
#include "CCItem.h"
#include "CCCreature.h"
#include "Inventory.h"
#include "Money.h"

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

extern CClientExoApp *g_clientExoApp;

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
    ::operator delete(structure);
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
    party->partyPickerGuiStatus.Set(status);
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
        value = c->inventory.Get()->money.Get()->total.Get();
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
