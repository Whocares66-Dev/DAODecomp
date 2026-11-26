#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "Command.h"
#include "CommandPool.h"
#include "AIMaster.h"
#include "CClientExoApp.h"
#include "CSCommandHandler.h"
#include <windows.h>
#include "ECBase/ECString.h"
#include "EclipseGame.h"
#include "SmartData/Attribute.h"
#include "DetachRuneFromItemMessage.h" // verified class header (tools/adopt.py)
#include "ScriptVariableTable.h"
#include "ScriptVariableKey.h" // verified class header (tools/adopt.py)
#include "Stub.h"
#include "CGameObject.h" // verified class header (tools/adopt.py)
#include <new>
#include "ItemMove.h" // verified class header (tools/adopt.py)
#include "GameModeDialogData.h" // verified class header (tools/adopt.py)
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include "CCParty.h"
#include "CRules.h" // verified class header (tools/adopt.py)
#include <LocString.h>

class AIMaster;

class CCObject
{
public:
    virtual void vf00() { }
    virtual void vf01() { }
    virtual void vf02() { }
    virtual void vf03() { }
    virtual void vf04() { }
    virtual void vf05() { }
    virtual void vf06() { }
    virtual void vf07() { }
    virtual void vf08() { }
    virtual void vf09() { }
    virtual void vf10() { }
    virtual void vf11() { }
    virtual void vf12() { }
    virtual void vf13() { }
    virtual void vf14() { }
    virtual void vf15() { }
    virtual void vf16() { }
    virtual void vf17() { }
    virtual void vf18() { }
    virtual void vf19() { }
    virtual void vf20() { }
    virtual void vf21() { }
    virtual void vf22() { }
    virtual void vf23() { }
    virtual void vf24() { }
    virtual void vf25() { }
    virtual void vf26() { }
    virtual void vf27() { }
    virtual void vf28() { }
    virtual void vf29() { }
    virtual void vf30() { }
    virtual void vf31() { }
    virtual void vf32() { }
    virtual void vf33() { }
    virtual void vf34() { }
    virtual void vf35() { }
    virtual void vf36() { }
    virtual void vf37() { }
    virtual void vf38() { }
    virtual void vf39() { }
    virtual void vf40() { }
    virtual void vf41() { }
    virtual void vf42() { }
    virtual void vf43() { }
    virtual void vf44() { }
    virtual void vf45() { }
    virtual void vf46() { }
    virtual void vf47() { }
    virtual void vf48() { }
    virtual void vf49() { }
    virtual void vf50() { }
    virtual void vf51() { }
    virtual void vf52() { }
    virtual void vf53() { }
    virtual void vf54() { }
    virtual void vf55() { }
    virtual void vf56() { }
    virtual void vf57() { }
    virtual void vf58() { }
    virtual void vf59() { }
    virtual void vf60() { }
    virtual void vf61() { }
    virtual void vf62() { }
    virtual void vf63() { }
    virtual void vf64() { }
    virtual void vf65() { }
    virtual void vf66() { }
    virtual void vf67() { }
    virtual void vf68() { }
    virtual void vf69() { }
    virtual void vf70() { }
    virtual void vf71() { }
    virtual void vf72() { }
    virtual void vf73() { }
    virtual void vf74() { }
    virtual void vf75() { }
    virtual void vf76() { }
    virtual void vf77() { }
    virtual void vf78() { }
    virtual void vf79() { }
    virtual void vf80() { }
    virtual void vf81() { }
    virtual void vf82() { }
    virtual void vf83() { }
    virtual void vf84() { }
    virtual void vf85() { }
    char pad0[0x2b4 - 4];
    int unk2B4;
};

class CCModule
{
public:
    int unk0;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        attr;
};

extern CClientExoApp* g_clientExoApp;

class CCCreatureStats;

class CCCreature;

class CCCreatureStats
{
public:
    int ForScript_CanUseConditionedAbility(int a, int b, int c);
};
extern CClientExoApp* g_clientExoApp;

extern CClientExoApp* g_clientExoApp;

class CreatureProperties
{
public:
    int ForScript_GetCreaturePropertyType(int prop);
};

namespace Console
{
class Console
{
public:
    static void* Get();
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual ECBase::ECString* vf10(ECBase::ECString* out, int flag);
};
}

class OnlineFeatures
{
public:
    unsigned char HasAchievementByIndex(unsigned int index);
    unsigned char HasAchievementByName(ECBase::ECString* name);
};

class CClientOptions
{
public:
    int pad0[0x4F0 / 4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        field_4F0;
};

extern CClientOptions* g_ClientOptions;

class CCItem
{
public:
    void HandleMessage_DetachRuneFromItemMessage(Messages::Message* msg);
};

// The verified header omits the default-construction entry.
struct LocalName {
    wchar_t storage[sizeof(ECBase::ECString) / sizeof(wchar_t)];
    void FUN_004C0D90();
    __forceinline LocalName() { FUN_004C0D90(); }
    __forceinline ~LocalName() { value().~ECString(); }
    __forceinline ECBase::ECString& value() { return *reinterpret_cast<ECBase::ECString*>(storage); }
};

class GameObject
{
public:
    virtual char* v0();
    virtual char* v1();
    virtual char* v2();
    virtual char* v3();
    virtual char* v4();
    virtual char* v5();
    virtual char* v6();
    virtual char* v7();
    char pad0[0x10];
    unsigned char type14;
};

__forceinline ScriptVariableTable* TableAt(int base, int offset)
{
    return (ScriptVariableTable*)(base + offset);
}

// The game exports the default constructor, which the shared header omits.
// On x86 this one-argument fastcall passes the object address in ECX.
extern "C" void __fastcall ConstructLocalString(ECBase::ECString*);
#pragma comment(linker, "/alternatename:@ConstructLocalString@4=??0wstring@std@@QAE@XZ")

class LocalString
{
    __declspec(align(4)) wchar_t storage[sizeof(ECBase::ECString) / sizeof(wchar_t)];

public:
    __forceinline ECBase::ECString* get() { return reinterpret_cast<ECBase::ECString*>(storage); }
    __forceinline LocalString() { ConstructLocalString(get()); }
    __forceinline ~LocalString() { get()->~ECString(); }
};

class CScriptEvent;

class EngineStructure
{
public:
    virtual void vf0(int flags);
};

class CScriptEvent
{
public:
    CScriptEvent();
    virtual void Fire(int flag);
    int pad[7];
    int unk20;
    int unk24;
    int tail[10];
};

class CResRef
{
public:
    CResRef() { }
    char pad[0x41];
    __declspec(nothrow) CResRef(ECBase::ECString* wstring);
};

class CCArea
{
public:
    bool CreatePool(CResRef* name, unsigned int size);
};

class CCItem;

class CCCreature
{
public:
    bool Equip(CCItem* item, int a, int b);
    unsigned char* Unequip(ItemMove* move, CCItem* item);
};

class GameModeController
{
public:
    void SetGameMode(int a, int b, void* dlg);
};

class PlotManager
{
public:
    ECBase::ECString GetFlagName(ECBase::ECString& guid, int flagId);
};

extern CRules* g_rules;

class TacticSub
{
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28();
    virtual void vslot2C();
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void vslot3C();
    virtual void vslot40();
    virtual void vslot44();
    virtual void vslot48();
    virtual void vslot4C();
    virtual void vslot50();
    virtual void SetState(int on);

private:
    int unk04[3];
};

class TacticFlag
{
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28();
    virtual void vslot2C();
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void vslot3C();
    virtual void vslot40();
    virtual void vslot44();
    virtual void vslot48();
    virtual void vslot4C();
    virtual void vslot50();
    virtual void SetState(bool on);

private:
    int unk04[3];
};

class PartyTacticEntry
{
public:
    char pad0[0x58];
    TacticFlag s58;
    TacticSub s68;
    char pad1[0x10];
    TacticSub s88;
    char pad2[0x10];
    TacticSub sa8;
    TacticSub sb8;
};

class PartyTactics
{
public:
    static void* __cdecl EntryOf(int id, int index);
    static bool __cdecl IsCommandValid(int creature, int target, int conditionBase, int command, int param, int item);
};

namespace GUI
{
class GUIFloatyLayer
{
public:
    void ShowFloatyIcon(void* object, ECBase::ECString* icon);
};
}

namespace FloatyLayer
{
GUI::GUIFloatyLayer* Get();
}

class Journal
{
public:
    bool IsInPlotGroups(void* resref);
    void CompletePlot(void* resref, bool fireEvent);
    void CompletePlotGroup(void* groupName, unsigned char postEvent);
};

class WorldMap
{
public:
    void ForScript_SetWorldMapGuiStatus(int value);
};

class MapLocation
{
public:
    void SetLocName(void* update);
};

class SaveGame
{
public:
    void ForScript_SetCheatUsedFlag();
};

// From src/Scripting/0x0066E710_ScriptCommand_COMMANDATTACK.cpp

// FUNCTION: 0x0066E710
int ScriptCommand::COMMANDATTACK(int, int argc)
{
    int ival;
    Command* made = 0;
    Command* cmd = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    ival = 0;
    if (argc > 1) {
        if (g_pVirtualMachine->StackPopInteger(&ival) == 0)
            return -639;
    }
    AIMaster* ai = g_clientExoApp->aiMaster;
    CSCommandHandler* handler = ai->commandHandler;
    if (handler != 0) {
        made = handler->NewCommand();
        cmd = made;
        if (made != 0) {
            CDataArrays* arr = new CDataArrays();
            arr->SetObject(0, obj);
            arr->SetInteger(2, ival);
            made->SetType(1);
            made->data = arr;
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, made) == 0)
        return -638;
    ((CommandPool*)this)->ReleaseCommand(&cmd);
    return 0;
}

// From src/Scripting/0x0064E990_ScriptCommand_CONSOLECOMMAND.cpp
// FUNCTION: 0x0064E990
int ScriptCommand::CONSOLECOMMAND(int, int)
{
    ECBase::ECString a;
    ECBase::ECString b;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return -639;
    Console::Console* c = (Console::Console*)Console::Console::Get();
    ECBase::ECString* t = c->vf10(&a, 0);
    b = *t;
    if (g_pVirtualMachine->StackPushString(&b) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x00651CF0_ScriptCommand_GetHasAchievement.cpp
// FUNCTION: 0x00651CF0
int ScriptCommand::GetHasAchievement(int cmd, int argc)
{
    bool found = false;
    ECBase::ECString name;
    int idx;
    if (cmd == 0x275) {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return -639;
        if (EclipseGame::Get() != 0) {
            if (EclipseGame::Get()->GetOnlineFeatures()->HasAchievementByName(&name) != 0)
                found = true;
        }
    } else if (cmd == 0x25b) {
        if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
            return -639;
        if (EclipseGame::Get() != 0) {
            if (EclipseGame::Get()->GetOnlineFeatures()->HasAchievementByIndex(idx) != 0)
                found = true;
        }
    }
    if (g_pVirtualMachine->StackPushInteger(found) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x00654CE0_ScriptCommand_GETGRAPHICSDETAILLEVEL.cpp
// FUNCTION: 0x00654CE0
int ScriptCommand::GETGRAPHICSDETAILLEVEL(int, int)
{
    int v = g_ClientOptions->field_4F0.Get();
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : -638;
}

// From src/Scripting/0x00654F30_ScriptCommand_REMOVEITEMSUBITEM.cpp
// FUNCTION: 0x00654F30
int ScriptCommand::REMOVEITEMSUBITEM(int, int)
{
    int itemId;
    int rune;
    if (g_pVirtualMachine->StackPopObject(&itemId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&rune) == 0)
        return -639;
    CCItem* item = (CCItem*)((CClientExoApp*)g_clientExoApp)->GetItemById(itemId);
    if (item != 0) {
        DetachRuneFromItemMessage msg;
        msg.slotIndex = rune;
        item->HandleMessage_DetachRuneFromItemMessage(&msg);
    }
    return 0;
}

// From src/Scripting/0x00656120_ScriptCommand_SETLOCALINT.cpp
// FUNCTION: 0x00656120
int ScriptCommand::SETLOCALINT(int, int)
{
    LocalName name;
    int obj;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0) {
        return -639;
    }
    if (g_pVirtualMachine->StackPopString(&name.value()) == 0) {
        return -639;
    }
    if (g_pVirtualMachine->StackPopInteger(&value) == 0) {
        return -639;
    }
    GameObject* go = (GameObject*)g_clientExoApp->GetGameObjectById(obj);
    if (go != 0) {
        ScriptVariableTable* b = 0;
        if (go->type14 == 4) {
            char* p = go->v2();
            b = (ScriptVariableTable*)(p + 0x260);
        } else if (go->type14 == 3) {
            char* p = go->v7();
            b = (ScriptVariableTable*)(p + 0x394);
        } else if (go->v6() != 0) {
            char* p = go->v6();
            b = (ScriptVariableTable*)(p + 0x2e0);
        }
        if (b != 0) {
            unsigned keyStorage[sizeof(ScriptVariableKey) / sizeof(unsigned)];
            ScriptVariableKey& key = *reinterpret_cast<ScriptVariableKey*>(keyStorage);
            key.ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), &name.value(), 1);
            b->ForScript_SetLocalInt(&key, value, 0, true);
        }
    }
    return 0;
}

// From src/Scripting/0x00656750_ScriptCommand_SETLOCALSTRING.cpp
// FUNCTION: 0x00656750
int ScriptCommand::SETLOCALSTRING(int, int)
{
    LocalString name;
    LocalString value;
    int id;
    struct {
        ScriptVariableNames* table;
        unsigned mode;
    } keyStorage;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(name.get()) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(value.get()) == 0)
        return -639;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetGameObjectById(id);
    if (obj != 0) {
        ScriptVariableTable* backend;
        if (obj->objectType == 4) {
            backend = TableAt(obj->vf08(), 0x260);
        } else if (obj->objectType == 3) {
            backend = TableAt(obj->vf1C(), 0x394);
        } else {
            if (obj->vf18() == 0)
                return 0;
            backend = TableAt(obj->vf18(), 0x2e0);
        }
        if (backend != 0) {

            reinterpret_cast<ScriptVariableKey*>(&keyStorage)
                ->ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), name.get(), 1);
            backend->ForScript_SetLocalString((const ScriptVariableKey*)&keyStorage, value.get(), 0, true);
        }
    }
    return 0;
}

// From src/Scripting/0x00657380_ScriptCommand_SETLOCALEVENT.cpp
// FUNCTION: 0x00657380
int ScriptCommand::SETLOCALEVENT(int, int)
{
    ECBase::ECString name;
    int objId;
    EngineStructure* st;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void**)&st) == 0)
        return -639;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0) {
        ScriptVariableTable* backend;
        if (obj->objectType == 4) {
            int base = obj->vf08();
            backend = (ScriptVariableTable*)(base + 0x260);
        } else if (obj->objectType == 3) {
            int base = obj->vf1C();
            backend = (ScriptVariableTable*)(base + 0x394);
        } else {
            if (obj->vf18() == 0) {
                backend = 0;
            } else {
                int base = obj->vf18();
                backend = (ScriptVariableTable*)(base + 0x2e0);
            }
        }
        if (backend != 0) {
            unsigned int keyStorage[2];
            ScriptVariableKey& key = *(ScriptVariableKey*)keyStorage;
            key.ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalEvent(&key, (CScriptEvent*)(const CScriptEvent*)st, 0, true);
        }
    }
    if (st != 0) {
        st->vf0(1);
    }
    return 0;
}

// From src/Scripting/0x006580D0_ScriptCommand_EVENT.cpp
// FUNCTION: 0x006580D0
int ScriptCommand::EVENT(int, int)
{
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CScriptEvent* ev = new CScriptEvent();
    ev->unk20 = value;
    ev->unk24 = this->selfId;
    if (g_pVirtualMachine->StackPushEngineStructure(0, (void*)(int)ev) == 0)
        return -638;
    ev->Fire(1);
    return 0;
}

// From src/Scripting/0x006598D0_ScriptCommand_CREATEPOOL.cpp
// FUNCTION: 0x006598D0
int ScriptCommand::CREATEPOOL(int, int)
{
    struct {
        char pad[3];
        char name[0x41];
        ECBase::ECString s;
    } locals;
    bool created = false;
    if (g_pVirtualMachine->StackPopResource(&locals.s) == 0)
        return -639;
    int size = 0;
    if (g_pVirtualMachine->StackPopInteger(&size) == 0)
        return -639;
    CCArea* area = g_clientExoApp->GetControlledCreatureArea();
    if (area != 0) {
        new (locals.name) CResRef(&locals.s);
        created = area->CreatePool((CResRef*)locals.name, size);
    }
    if (g_pVirtualMachine->StackPushInteger(created) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x0065CDA0_ScriptCommand_EquipOrUnequipItem.cpp
// FUNCTION: 0x0065CDA0
int ScriptCommand::EquipOrUnequipItem(int param_2, int param_1)
{
    int local_70;
    int local_6c;
    int local_68;
    int local_64;
    int local_60[0x18];
    unsigned int uVar5 = 0;
    local_6c = 0;
    local_70 = -1;
    if (g_pVirtualMachine->StackPopObject(&local_68) == 0)
        return -0x27f;
    if (g_pVirtualMachine->StackPopObject(&local_64) == 0)
        return -0x27f;
    if (param_2 == 0x188) {
        if (!PopEquipSlotAndWeaponSet(&local_6c, &local_70))
            return -0x27f;
    }
    CCCreature* self = g_clientExoApp->GetCreatureById(local_68);
    if (self != 0) {
        CCItem* item = g_clientExoApp->GetItemById(local_64);
        if (item != 0) {
            if (param_2 == 0x188) {
                uVar5 = self->Equip(item, local_6c, local_70) & 0xff;
            } else {
                unsigned char* p = self->Unequip((ItemMove*)local_60, item);
                uVar5 = *p;
                ((ItemMove*)local_60)->~ItemMove();
            }
        }
    }
    int r = g_pVirtualMachine->StackPushInteger(uVar5);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x0065DC30_ScriptCommand_BEGINSLIDESHOW.cpp
// FUNCTION: 0x0065DC30
int ScriptCommand::BEGINSLIDESHOW(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopResource(&s) == 0)
        return -639;
    ECBase::ECString name(s);
    name = ((ECBase::ECString*)&name)->Left(name.find(0x2e, 0));
    void* dlg = GameModeDialogData::Create(0xffffffff, 0xffffffff, &name, 1);
    if (dlg != 0)
        g_clientExoApp->gameModeController->SetGameMode(4, 1, dlg);
    return 0;
}

// From src/Scripting/0x0065FFB0_ScriptCommand_GETPLOTFLAGNAME.cpp
// FUNCTION: 0x0065FFB0
int ScriptCommand::GETPLOTFLAGNAME(int, int)
{
    ECBase::ECString name;
    int flag;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    ECBase::ECString out;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0 && party->plotManager != 0)
        out = party->plotManager->GetFlagName(name, flag);
    if (g_pVirtualMachine->StackPushString(&out) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x006615F0_ScriptCommand_SETTACTICENTRY.cpp
// FUNCTION: 0x006615F0
int ScriptCommand::SETTACTICENTRY(int, int)
{
    struct {
        int a0, idx, v08, v0c, v10, a14, a18, a1c, a20, obj, v28;
        C2DASource* t8d;
        int v30;
    } x;
    if (g_pVirtualMachine->StackPopObject(&x.obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&x.idx) == 0)
        return -639;
    x.idx = x.idx - 1;
    if (g_pVirtualMachine->StackPopInteger(&x.v30) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&x.v08) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&x.v0c) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&x.v10) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&x.v28) == 0)
        return -639;
    x.a18 = 0;
    x.a1c = 0;
    x.a20 = 0;
    x.a0 = 0;
    x.a14 = 0;
    C2DASource* t89 = g_rules->gdaStore->FindTable(0x89);
    C2DASource* t8b = g_rules->gdaStore->FindTable(0x8b);
    C2DASource* t8c = g_rules->gdaStore->FindTable(0x8c);
    x.t8d = g_rules->gdaStore->FindTable(0x8d);
    if (t89 != 0) {
        t89->GetIntByRowId(x.v0c, 0x2a1af533, &x.a18);
        t89->GetIntByRowId(x.v0c, 0x56bb2ec7, &x.a14);
        if (t8b != 0 && x.a14 >= 0)
            t8b->GetIntByRowId(x.a14, 0x2a1af533, &x.a0);
    }
    if (t8c != 0)
        t8c->GetIntByRowId(x.v08, 0x2a1af533, &x.a1c);
    if (x.t8d != 0)
        x.t8d->GetIntByRowId(x.v10, 0x2a1af533, &x.a20);
    bool ok = PartyTactics::IsCommandValid(x.obj, x.v08, x.a0, x.v10, x.v28, -1);
    if (x.a18 != 0 && x.a1c != 0 && x.a20 != 0 && x.a0 != 0 && ok) {
        PartyTacticEntry* p = (PartyTacticEntry*)PartyTactics::EntryOf(x.obj, x.idx);
        if (p != 0) {
            p->s58.SetState(x.v30 != 0);
            p->s68.SetState(x.v08);
            p->s88.SetState(x.v0c);
            p->sa8.SetState(x.v10);
            p->sb8.SetState(x.v28);
        }
    }
    return 0;
}

// From src/Scripting/0x00662DB0_ScriptCommand_SHOWFLOATYICON.cpp
// FUNCTION: 0x00662DB0
int ScriptCommand::SHOWFLOATYICON(int, int)
{
    int object = -1;
    ECBase::ECString icon;
    if (g_pVirtualMachine->StackPopObject(&object) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&icon) == 0)
        return -639;
    void* creature = (void*)g_clientExoApp->GetCreatureById(object);
    if (creature != 0)
        FloatyLayer::Get()->ShowFloatyIcon(creature, &icon);
    return 0;
}

// From src/Scripting/0x00663F00_ScriptCommand_CLOSEQUESTGROUP.cpp
// FUNCTION: 0x00663F00
int ScriptCommand::CLOSEQUESTGROUP(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    Journal* j = g_clientExoApp->GetJournal();
    if (j != 0) {
        if (j->IsInPlotGroups(&s))
            j->CompletePlotGroup(&s, 0);
        else
            j->CompletePlot(&s, false);
    }
    return 0;
}

// From src/Scripting/0x00664EB0_ScriptCommand_SETWORLDMAPGUISTATUS.cpp
// FUNCTION: 0x00664EB0
int ScriptCommand::SETWORLDMAPGUISTATUS(int, int)
{
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    WorldMap* wm = g_clientExoApp->GetWorldMap();
    if (wm != 0)
        wm->ForScript_SetWorldMapGuiStatus(value);
    return 0;
}

// From src/Scripting/0x006651C0_ScriptCommand_SETWORLDMAPLOCATIONLOCNAME.cpp
// FUNCTION: 0x006651C0
int ScriptCommand::SETWORLDMAPLOCATIONLOCNAME(int, int)
{
    int objId;
    unsigned int locId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger((int*)&locId) == 0)
        return -639;
    MapLocation* loc = (MapLocation*)g_clientExoApp->GetMapLocationById(objId);
    if (loc != 0) {
        LocString name(locId);
        loc->SetLocName(&name);
    }
    return 0;
}

// From src/Scripting/0x00665890_ScriptCommand_SETCHEATUSEDFLAG.cpp
// FUNCTION: 0x00665890
int ScriptCommand::SETCHEATUSEDFLAG(int, int)
{
    SaveGame* s = g_clientExoApp->saveGame;
    if (s != 0) {
        s->ForScript_SetCheatUsedFlag();
    }
    return 0;
}

// From src/Scripting/0x00659E40_ScriptCommand_SETAILEVEL.cpp
// FUNCTION: 0x00659E40
int ScriptCommand::SETAILEVEL(int, int)
{
    int objId;
    int level;
    CCObject* obj;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&level) == 0)
        return -639;
    obj = g_clientExoApp->GetObjectById(objId);
    if (obj != 0) {
        if (level == -1) {
            obj->unk2B4 = 0;
            obj->vf85();
            return 0;
        }
        g_clientExoApp->aiMaster->ForScript_SetAILevel(obj, level);
        obj->unk2B4 = 1;
    }
    return 0;
}

// From src/Scripting/0x00669850_ScriptCommand_GETMODULE.cpp
// FUNCTION: 0x00669850
int ScriptCommand::GETMODULE(int, int)
{
    int value = -1;
    CCModule* m = g_clientExoApp->GetModule();
    if (m != 0)
        value = m->attr.Get();
    int r = g_pVirtualMachine->StackPushObject(value);
    return (r != 0) ? 0 : -638;
}

// From src/Scripting/0x0066C1F0_ScriptCommand_CANUSECONDITIONEDABILITY.cpp
// FUNCTION: 0x0066C1F0
int ScriptCommand::CANUSECONDITIONEDABILITY(int, int)
{
    int obj;
    int b;
    int a;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById(obj);
    int value = 0;
    if (creature != 0) {
        CCCreatureStats* stats
            = ((SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage,
                   SmartData::ObserverNotification>*)((char*)creature + 0x7c4))
                  ->Get();
        value = (stats->ForScript_CanUseConditionedAbility(a, b, 0) == 1);
    }
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}

// From src/Scripting/0x0066D120_ScriptCommand_GETCREATUREPROPERTYTYPE.cpp
// FUNCTION: 0x0066D120
int ScriptCommand::GETCREATUREPROPERTYTYPE(int, int)
{
    int id;
    int prop;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&prop) == 0)
        return -639;
    int value;
    char* creature = (char*)g_clientExoApp->GetCreatureById(id);
    value = 0;
    if (creature != 0) {
        SmartData::Attribute<char*, SmartData::NoMemberLookup, SmartData::InternalStorage,
            SmartData::ObserverNotification>* a = (SmartData::Attribute<char*, SmartData::NoMemberLookup,
            SmartData::InternalStorage, SmartData::ObserverNotification>*)(creature + 0x7c4);
        if (a->Get() != 0) {
            char* p = ((SmartData::Attribute<char*, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>*)(creature + 0x7c4))
                          ->Get();
            value = ((CreatureProperties*)(p + 0x190))->ForScript_GetCreaturePropertyType(prop);
        }
    }
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}
