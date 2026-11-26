#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "ECBase/ECString.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#define LOCSTRING_ASSIGN
#include <LocString.h>
#include "CScriptEvent.h"
#include "SmartData/Attribute.h"
#include "CGameObject.h" // verified class header (tools/adopt.py)
#include "CGameEffect.h"
#include "CDataArrays.h"
#include "ScriptArray.h" // verified class header (tools/adopt.py)
#include "ScriptStackValue.h" // verified class header (tools/adopt.py)
#include "Stub.h"
#include "GameModeController.h"
#include "GUI/GUISystem.h"
#include "GUI/GUIDeath.h"
#include "CRules.h"
#include "GdaStore.h"
#include "C2DASource.h"
#include "IGUISystem.h"
#include "GUI/GUILoading.h"
#include "LocString.h"
#include <xmmintrin.h>
#include "CProjectileManager.h"
#include "CProjectile.h"
#include "CCItem.h"
#include "GUI/InvokeCallbackMessage.h" // verified class header (tools/adopt.py)
#include "DisplayFloatyMessage.h" // verified class header (tools/adopt.py)
#include "CCObject.h"
#include "FloatyLayer.h"
#include <new>
#include "SetFullScreenGUIMessage.h" // verified class header (tools/adopt.py)
#include "ShowPartyPickerMessage.h" // verified class header (tools/adopt.py)
#include "CCModule.h"
#include "ShowCraftingGUIMessage.h" // verified class header (tools/adopt.py)
#include "CCArea.h"
#include "WorldMap.h"
#include "ItemPossessor.h" // verified class header (tools/adopt.py)
#include "ItemMove.h"
#include "ItemPossessor.h"
#include "EclipseGame.h"
#include "CScriptLocation.h" // verified class header (tools/adopt.py)
#include "GUI/GoToJournalPRCTabMessage.h" // verified class header (tools/adopt.py)
#include "SaveGame.h"
#include "PartyTactics.h"
#include "AIMaster.h"
#include "CommandPool.h"
#include "CSCommandHandler.h"
#include "Command.h"
#include "ScriptVariableTable.h"
#include "ScriptVariableKey.h" // verified class header (tools/adopt.py)
#include "CommandPool.h" // verified class header (tools/adopt.py)
#include "CCCreatureStats.h"
#include "CCPlayer.h"
#include "CGameObjectArray.h"
#include "CameraControllerExplore.h"
#include "EC/ChunkManager.h"
#include "Math/Vector4f.h"
#include "ModuleResourceManager.h"
#include "Notifications.h"
#include "PlotManager.h"

class CScriptEvent;

class CGameEffect;

class CRes;

class CRes
{
public:
    char pad0[0x2a8];
    CScriptEvent* ev2a8;
    char pad2ac[0x390 - 0x2ac];
    CScriptEvent* ev390;
    char pad394[0x3c4 - 0x394];
    CScriptEvent* ev3c4;
};

class EngineStructure
{
public:
    virtual void Release(int deleting);
};

class CCParty;

extern CRules* g_rules;

extern CClientExoApp* g_clientExoApp;

class CCCreature;

typedef int(__thiscall* ItemFn)(void*);

template <> void ECBase::PoolString::reserve(ECBase::PoolString::size_type);

namespace Messages
{
bool Send(void* param_1, void* param_2);
}

bool __cdecl IsObjectNearCameraFocus(CCObject* obj);

namespace Messages
{
bool __cdecl Send(void* param_1, void* param_2);
}

unsigned char __cdecl IsObjectOnScreen(void* object, void* offset, int marginX, int marginY);

extern bool DAT_00B59409;

class Journal
{
public:
    void BuildChanterBoard(int);
};

class TutorialControl;

class TutorialControl
{
public:
    void ForScript_SetTrainingMode(int mode);
};

class ScopedCraftingMessage;

inline void* operator new(size_t, ScopedCraftingMessage* storage) throw()
{
    return storage;
}

class ScopedCraftingMessage
{
public:
    int storage[sizeof(ShowCraftingGUIMessage) / sizeof(int)];
    __forceinline ScopedCraftingMessage(const int& value)
    {
        int savedValue = value;
        ShowCraftingGUIMessage* msg = new (this) ShowCraftingGUIMessage;
        msg->unk4 = savedValue;
    }
    ~ScopedCraftingMessage() { reinterpret_cast<Messages::Message*>(storage)->Message::~Message(); }
};

class WorldMap;

class ExploredAreaMap
{
public:
    void SetAllExplored(unsigned char explored);
};

extern int g_timeBeforeDecay;

class CCItem;

class ArmyControl
{
public:
    void ForScript_SetPlotActionSet(int value);
};

extern unsigned int g_inventoryFlags;

class InventoryFlagsScope
{
public:
    unsigned int saved;
    InventoryFlagsScope()
    {
        saved = g_inventoryFlags;
        g_inventoryFlags |= 0x10;
    }
    ~InventoryFlagsScope() { g_inventoryFlags = saved; }
};

static __forceinline float Clamp01(float x)
{
    if (x > 0.0f) {
        if (x < 1.0f)
            return x;
        return 1.0f;
    }
    return 0.0f;
}

class OnlineFeatures
{
public:
    class Achievement
    {
    public:
        ~Achievement() throw();
    };
    void* GetAchievement(void* out, int index);
};

struct AchievementBuffer {
    char data[0x114];
    int count;
    char tail[12];
};

namespace LocationDestruction
{
class CScriptLocation
{
public:
    ~CScriptLocation();
};
}

class CClientCreature
{
public:
    char pad0[0x254];
    unsigned int f254;
    char pad1[0xcd0 - 0x258];
    float fcd0;
    float fcd4;
    float fcd8;
};

__forceinline void* operator new(unsigned int, void* storage, int)
{
    return storage;
}

template <class T, unsigned int Size> class LocalObject
{
    wchar_t storage[Size / sizeof(wchar_t)];

public:
    __forceinline LocalObject() { new (storage, 0) T(); }
    __forceinline ~LocalObject() { get().T::~T(); }
    __forceinline T& get() { return *reinterpret_cast<T*>(storage); }
};

struct StringAssignment {
    std::wstring& FUN_004C2AB0(const std::wstring& other);
};

struct MessageDestruction {
    void FUN_00722970();
};

template <> __forceinline LocalObject<GUI::GoToJournalPRCTabMessage, 32>::~LocalObject()
{
    reinterpret_cast<MessageDestruction*>(&get())->FUN_00722970();
}

namespace EngineServices
{
void* Get();
}

namespace EngineServices
{
void* GetLog();
}

namespace ECLog
{
void LogNoFlush(void* log, const wchar_t* file, int line, int level, const wchar_t* fmt, ...);
}

class CCCreatureStats;

int __stdcall GetCreatureProperty(float* value);

int __stdcall GetCreatureProperty(float* out);

namespace Core
{
class VectorHolder
{
public:
    template <class T> bool VectorContains(T* value);
};
}

class GameObject
{
public:
    virtual void vf00();
    virtual void vf04();
    virtual int vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual int vf18();
    virtual int vf1C();
    int pad[4];
    char type;
};

struct EngineStruct {
    char pad0[4];
    CDataArrays* arrays;
};

// From src/Scripting/0x0065FD30_ScriptCommand_GETPLOTRESREF.cpp
// FUNCTION: 0x0065FD30
int ScriptCommand::GETPLOTRESREF(int, int)
{
    ECBase::ECString key;
    if (g_pVirtualMachine->StackPopString(&key) == 0)
        return -639;
    ECBase::ECString result;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0 && party->plotManager != 0) {
        result = party->plotManager->GetPlotResRef(&key);
    }
    if (g_pVirtualMachine->StackPushString(&result) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x0065FE60_ScriptCommand_GETPLOTGUID.cpp
// FUNCTION: 0x0065FE60
int ScriptCommand::GETPLOTGUID(int, int)
{
    ECBase::ECString resRef;
    if (g_pVirtualMachine->StackPopString(&resRef) == 0)
        return -639;
    ECBase::ECString guid;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0 && party->plotManager != 0) {
        if (!party->plotManager->GetPlotGuidByResRef(&resRef, &guid)) {
            guid = "";
        }
    }
    if (g_pVirtualMachine->StackPushString(&guid) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x00660100_ScriptCommand_GETPLOTREWARDID.cpp
// FUNCTION: 0x00660100
int ScriptCommand::GETPLOTREWARDID(int, int)
{
    ECBase::ECString s;
    int v;
    int value = 0;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0 && party->plotManager != 0)
        value = party->plotManager->GetFlagRewardId(&s, v);
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x00660200_ScriptCommand_GetPartyPlotFlag.cpp
// FUNCTION: 0x00660200
int ScriptCommand::GetPartyPlotFlag(int param_1, int param_2)
{
    unsigned int value = 0;
    int a = 0;
    int b = 0;
    int obj;
    ECBase::ECString name;
    CCParty* party;
    CCCreature* creature;

    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (param_1 == 0x294) {
        if (g_pVirtualMachine->StackPopInteger(&a) == 0)
            return -639;
        if (param_2 > 3) {
            if (g_pVirtualMachine->StackPopInteger(&b) == 0)
                return -639;
        }
    }
    party = g_clientExoApp->GetParty();
    if (party == 0) {
        creature = (CCCreature*)g_clientExoApp->GetCreatureById(obj);
        if (creature != 0) {
            party = creature->GetParty();
            if (party != 0)
                goto have;
        }
    } else {
    have:
        if (party->plotManager != 0 && param_1 == 0x294) {
            value = party->plotManager->GetPlotFlag(&name, a, b != 0, this->selfId);
        }
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x00660390_ScriptCommand_GETPLOTNAME.cpp
// FUNCTION: 0x00660390
int ScriptCommand::GETPLOTNAME(int, int)
{
    ECBase::ECString name;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    LocString result;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0 && party->plotManager != 0)
        result = party->plotManager->GetPlotName(&name);
    if (g_pVirtualMachine->StackPushInteger(result.stringId) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x00660580_ScriptCommand_SETISCURRENTEFFECTVALID.cpp
// FUNCTION: 0x00660580
int ScriptCommand::SETISCURRENTEFFECTVALID(int, int)
{
    int flag = 0;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetGameObjectById(selfId);
    if (obj == 0)
        return 0;
    CScriptEvent* ev;
    if (obj->vf18() != 0) {
        CRes* r = (CRes*)obj->vf18();
        if (r == 0)
            return 0;
        ev = r->ev2a8;
    } else {
        if (obj->objectType == 4) {
            CRes* r = (CRes*)obj->vf08();
            if (r == 0)
                return 0;
            ev = r->ev3c4;
        } else {
            if (obj->objectType != 3)
                return 0;
            CRes* r = (CRes*)obj->vf1C();
            if (r == 0)
                return 0;
            ev = r->ev390;
        }
    }
    if (ev != 0 && (ev->type == 0x21 || ev->type == 0x22)) {
        CGameEffect* e = (CGameEffect*)ev->GetIntegerAt(0);
        if (e != 0)
            e->SetInvalidWord(flag == 0);
    }
    return 0;
}

// From src/Scripting/0x00660650_ScriptCommand_SetEffectEngineValue.cpp
// FUNCTION: 0x00660650
int ScriptCommand::SetEffectEngineValue(int param_1, int)
{
    EngineStructure* eng = 0;
    int index;
    int value;
    float f;
    int obj;
    Math::Vector4f vec;

    if (g_pVirtualMachine->StackPopEngineStructure(3, (void**)&eng) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return -639;
    f = 0.0f;
    vec.x = 0.0f;
    vec.y = 0.0f;
    value = 0;
    vec.z = 0.0f;
    obj = -1;
    switch (param_1) {
    case 0x28f:
        if (g_pVirtualMachine->StackPopInteger((int*)(unsigned int*)&value) == 0)
            return -639;
        break;
    case 0x2f9:
        if (g_pVirtualMachine->StackPopFloat(&f) == 0)
            return -639;
        break;
    case 0x2fa:
        if (g_pVirtualMachine->StackPopObject(&obj) == 0)
            return -639;
        break;
    case 0x2d7:
        if (g_pVirtualMachine->StackPopVector((float*)&vec) == 0)
            return -639;
        break;
    }
    if (eng != 0) {
        CDataArrays* d = (CDataArrays*)((char*)eng + 0x54);
        switch (param_1) {
        case 0x28f:
            d->SetInteger(index, value);
            break;
        case 0x2f9:
            d->SetFloat(index, f);
            break;
        case 0x2fa:
            d->SetObject(index, obj);
            break;
        case 0x2d7:
            d->SetVector(index, &vec);
            break;
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(3, eng) == 0)
        return -638;
    if (eng != 0)
        eng->Release(1);
    return 0;
}

// From src/Scripting/0x006608F0_ScriptCommand_GETARRAYSIZE.cpp
// FUNCTION: 0x006608F0
int ScriptCommand::GETARRAYSIZE(int, int)
{
    int value = 0;
    ScriptStackValue local = (((Stub*)&local)->ZeroDwords_0_4_8(), local);
    if (g_pVirtualMachine->StackPopValue(&local) == 0)
        return -0x27f;
    if ((local.tag == 0x40 || local.tag == 0x41 || local.tag == 0x42 || local.tag == 0x43 || local.tag == 0x44
            || local.tag == 0x50 || local.tag == 0x51 || local.tag == 0x52 || local.tag == 0x53 || local.tag == 0x54
            || local.tag == 0x55 || local.tag == 0x56 || local.tag == 0x57 || local.tag == 0x58 || local.tag == 0x59)
        && local.value != 0) {
        value = ((ScriptArray*)local.value)->Size();
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -0x27e;
    return 0;
}

// From src/Scripting/0x00660A20_ScriptCommand_ISHERO.cpp
// FUNCTION: 0x00660A20
int ScriptCommand::ISHERO(int, int)
{
    int objId;
    CCObject* obj;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int r = 0;
    obj = g_clientExoApp->GetObjectById(objId);
    if (obj != 0) {
        if (obj->GetCreature() != 0) {
            if (obj->GetCreature()->charType == 1)
                r = 1;
        }
    }
    return g_pVirtualMachine->StackPushInteger(r) != 0 ? 0 : -638;
}

// From src/Scripting/0x00660AA0_ScriptCommand_GETHERO.cpp
// FUNCTION: 0x00660AA0
int ScriptCommand::GETHERO(int, int)
{
    DWORD id = 0xffffffff;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0)
        id = party->GetHero();
    int r = g_pVirtualMachine->StackPushObject((int)id);
    return (r != 0) ? 0 : -638;
}

// From src/Scripting/0x00660AE0_ScriptCommand_GETCONTROLLED.cpp
// FUNCTION: 0x00660AE0
int ScriptCommand::GETCONTROLLED(int, int)
{
    int id = -1;
    CCPlayer* p = g_clientExoApp->player;
    if (p != 0 && p->party != 0)
        id = g_clientExoApp->GetControlledCreatureId();
    if (g_pVirtualMachine->StackPushObject(id) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x00660C90_ScriptCommand_ISCONTROLLED.cpp
// FUNCTION: 0x00660C90
int ScriptCommand::ISCONTROLLED(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    unsigned int sel = g_clientExoApp->GetParty()->IsSelected(id);
    int r = g_pVirtualMachine->StackPushInteger(sel);
    if (r != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x00660CF0_ScriptCommand_ISFOLLOWER.cpp
// FUNCTION: 0x00660CF0
int ScriptCommand::ISFOLLOWER(int, int)
{
    int obj;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlayer* p = g_clientExoApp->player;
    if (p != 0 && p->party != 0)
        result = p->party->IsInParty(obj);
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : -638;
}

// From src/Scripting/0x00660D60_ScriptCommand_SHOWDEATHSCREEN.cpp
// FUNCTION: 0x00660D60
int ScriptCommand::SHOWDEATHSCREEN(int, int)
{
    int a = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    g_clientExoApp->GetParty()->ForScript_ShowDeathScreen(a == 1);
    g_clientExoApp->gameModeController->SetGameMode(2, 0, 0);
    return 0;
}

// From src/Scripting/0x00660DC0_ScriptCommand_SETDEATHHINT.cpp
// FUNCTION: 0x00660DC0
int ScriptCommand::SETDEATHHINT(int, int argc)
{
    int rowId = 0;
    if (g_pVirtualMachine->StackPopInteger(&rowId) == 0)
        return -639;
    int tableId = 0xcd;
    if (argc >= 2) {
        if (g_pVirtualMachine->StackPopInteger(&tableId) == 0)
            return -639;
    }
    GUI::GUIDeath* death = static_cast<GUI::GUIDeath*>(g_clientExoApp->guiSystem->Scene(0x13));
    if (death != 0) {
        GdaStore* store = g_rules->gdaStore;
        C2DASource* table = store->FindTable(tableId);
        if (table != 0) {
            if (table->GetIntByRowId(rowId, 0x406341be, &argc))
                death->deathHint.Set(LocString(argc));
        }
    }
    return 0;
}

// From src/Scripting/0x00660EE0_ScriptCommand_SETLOADHINT.cpp
// FUNCTION: 0x00660EE0
int ScriptCommand::SETLOADHINT(int, int argc)
{
    int tableId;
    int a = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    tableId = 0xce;
    if (argc >= 2) {
        if (g_pVirtualMachine->StackPopInteger(&tableId) == 0)
            return -639;
    }
    GUI::GUILoading* backend = static_cast<GUI::GUILoading*>(g_clientExoApp->guiSystem->Scene(0xe));
    if (backend == 0)
        return 0;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* t = store->FindTable(tableId);
    if (t == 0)
        return 0;
    if (t->GetIntByRowId(a, 0x406341be, &argc)) {
        backend->ForScript_SetLoadHint(&LocString(argc));
    }
    return 0;
}

// From src/Scripting/0x00660FF0_ScriptCommand_SETCONTROLLABLE.cpp
// FUNCTION: 0x00660FF0
int ScriptCommand::SETCONTROLLABLE(int, int)
{
    int obj;
    int flag;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_SetControllable(flag != 0);
    return 0;
}

// From src/Scripting/0x00661050_ScriptCommand_SETPRIMARYCONTROLLED.cpp
// FUNCTION: 0x00661050
int ScriptCommand::SETPRIMARYCONTROLLED(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        CCCreature* c = g_clientExoApp->GetCreatureById(id);
        c->ForScript_SetControllable(true);
        if (c != 0 && c->controllable != 0) {
            int dead = c->IsDead();
            if (dead == 0)
                party->SetSelection(id, dead, 1);
        }
    }
    return 0;
}

// From src/Scripting/0x006610D0_ScriptCommand_ADJUSTFOLLOWERAPPROVAL.cpp
// FUNCTION: 0x006610D0
int ScriptCommand::ADJUSTFOLLOWERAPPROVAL(int, int argc)
{
    int optional = 0;
    int value;
    int amount;
    CCParty* party;
    if (g_pVirtualMachine->StackPopObject(&value) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&amount) == 0)
        return -639;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&optional) == 0)
        return -639;
    party = g_clientExoApp->GetParty();
    if (party != 0) {
        party->ModifyFollowerApproval(value, amount);
        if (optional != 0) {
            if (g_clientExoApp->GetParty()->IsInPartyPool(value) != 0) {
                party = g_clientExoApp->GetParty();
                party->notifications.AddApprovalChange(value, amount);
            }
        }
    }
    return 0;
}

// From src/Scripting/0x00661250_ScriptCommand_SETFOLLOWERAPPROVALDESCRIPTION.cpp
// FUNCTION: 0x00661250
int ScriptCommand::SETFOLLOWERAPPROVALDESCRIPTION(int, int)
{
    int obj;
    int id;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0)
        party->ForScript_SetFollowerApprovalDescription(obj, id);
    return 0;
}

// From src/Scripting/0x00661320_ScriptCommand_SETPARTYLEADER.cpp
// FUNCTION: 0x00661320
int ScriptCommand::SETPARTYLEADER(int, int)
{
    int uStack_4 = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&uStack_4) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0)
        party->SetLeader(uStack_4);
    return 0;
}

// From src/Scripting/0x00661370_ScriptCommand_ADDNONPARTYFOLLOWER.cpp
// FUNCTION: 0x00661370
int ScriptCommand::ADDNONPARTYFOLLOWER(int, int)
{
    int obj = -1;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0)
        result = party->ForScript_AddNonPartyFollower(obj);
    return g_pVirtualMachine->StackPushInteger(result) ? 0 : -638;
}

// From src/Scripting/0x006613E0_ScriptCommand_REMOVENONPARTYFOLLOWER.cpp
// FUNCTION: 0x006613E0
int ScriptCommand::REMOVENONPARTYFOLLOWER(int, int)
{
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0)
        party->ForScript_RemoveNonPartyFollower(obj);
    return 0;
}

// From src/Scripting/0x00661430_ScriptCommand_GETPACKAGE.cpp
// FUNCTION: 0x00661430
int ScriptCommand::GETPACKAGE(int, int)
{
    int value = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0)
        value = creature->package;
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x006614F0_ScriptCommand_GETTACTICCOMMANDITEM.cpp
// FUNCTION: 0x006614F0
int ScriptCommand::GETTACTICCOMMANDITEM(int, int)
{
    int row;
    int obj;
    ECBase::ECString s(L"");
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&row) == 0)
        return -639;
    row = row - 1;
    void* e = PartyTactics::EntryOf(obj, row);
    if (e != 0)
        s = *(ECBase::ECString*)((char*)e + 0x128);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x00661870_ScriptCommand_GETPCSPEAKER.cpp
// FUNCTION: 0x00661870
int ScriptCommand::GETPCSPEAKER(int, int)
{
    DWORD id = 0xffffffff;
    if (selfValid == 1)
        id = g_clientExoApp->GetControlledCreatureId();
    int r = g_pVirtualMachine->StackPushObject((int)id);
    return (r != 0) ? 0 : -638;
}

// From src/Scripting/0x00661C70_ScriptCommand_FireProjectile.cpp
// FUNCTION: 0x00661C70
int ScriptCommand::FireProjectile(int cmd, int argc)
{
    int nType = 0;
    if (g_pVirtualMachine->StackPopInteger(&nType) == 0)
        return -639;
    Vec4 src;
    src.x = 0.0f;
    src.y = 0.0f;
    src.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector(&src.x) == 0)
        return -639;
    Vec4 tgt;
    tgt.x = 0.0f;
    tgt.y = 0.0f;
    tgt.z = 0.0f;
    if (cmd == 0xc1) {
        if (g_pVirtualMachine->StackPopVector(&tgt.x) == 0)
            return -639;
    }
    int obj = -1;
    if (cmd == 0x172) {
        if (g_pVirtualMachine->StackPopObject(&obj) == 0)
            return -639;
    }
    int crust = 0;
    if (g_pVirtualMachine->StackPopInteger(&crust) == 0)
        return -639;
    int wide = 0;
    if (cmd == 0xc1) {
        if (g_pVirtualMachine->StackPopInteger(&wide) == 0)
            return -639;
    }
    int event = -1;
    if (g_pVirtualMachine->StackPopObject(&event) == 0)
        return -639;

    int ret = -1;
    if (nType != 0) {
        CProjectileManager* mgr = g_clientExoApp->projectileManager;
        CProjectile* p = mgr->NewProjectile();
        ret = p->CGameObject_data.Get();
        p->projectileRow = nType;
        *(__m128*)&p->sourcePosition = *(__m128*)&src;
        *(__m128*)&p->destination = *(__m128*)&tgt;
        p->targetId = obj;
        p->attachedVfxRow = crust;
        p->wideAngle = wide != 0;
        p->eventTargetId = event;
        CCItem* item = g_clientExoApp->GetItemById((unsigned int)obj);
        if (item == 0 || item->GetArea() == 0)
            g_clientExoApp->GetControlledCreatureArea();
        mgr->AddProjectile(p, 0);
        p->state = 2;
    }
    return g_pVirtualMachine->StackPushObject(ret) ? 0 : -638;
}

// From src/Scripting/0x00661E50_ScriptCommand_SETPROJECTILEIMPACTEVENT.cpp
// FUNCTION: 0x00661E50
int ScriptCommand::SETPROJECTILEIMPACTEVENT(int, int)
{
    int id = 0xffffffff;
    CScriptEvent* ev;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    ev = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void**)&ev) == 0)
        return -639;
    CProjectile* p = g_clientExoApp->GetProjectileById(id);
    if (p != 0) {
        if (ev == 0)
            goto done;
        CScriptEvent* copy = new CScriptEvent(*ev);
        p->impactEvent = copy;
    }
done:
    if (ev != 0)
        delete ev;
    return 0;
}

// From src/Scripting/0x00661F40_ScriptCommand_DISPLAYPORTRAITMESSAGE.cpp
// FUNCTION: 0x00661F40
int ScriptCommand::DISPLAYPORTRAITMESSAGE(int, int)
{
    void* obj = (void*)-1;
    ECBase::ECString s;
    int n = 0xffffff;
    if (g_pVirtualMachine->StackPopObject((int*)(void**)&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&n) == 0)
        return -639;
    void* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        ECBase::ECString text;
        text.reserve(10);
        text.append((long)obj);
        text.append(L" ");
        text.append((unsigned long)n);
        text.append(L" ");
        text.append(s);
        Messages::Send(
            &GUI::InvokeCallbackMessage(L"Portraits", L"SharedLibrary.Portrait.DisplayPortraitMessage", text), gui);
    }
    return 0;
}

// From src/Scripting/0x00662180_ScriptCommand_DISPLAYFLOATYMESSAGE.cpp
// FUNCTION: 0x00662180
int ScriptCommand::DISPLAYFLOATYMESSAGE(int, int argc)
{
    int objectId = 0xffffffff;
    ECBase::ECString text;
    float duration = 0.0f;
    int style = 0;
    int colour = 0xffffff;
    CCObject* obj;

    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&text) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&style) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&colour) == 0)
        return -639;
    if (argc > 4) {
        if (g_pVirtualMachine->StackPopFloat(&duration) == 0)
            return -639;
    }
    obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0) {
        if (IsObjectNearCameraFocus(obj)) {
            Messages::Send(&DisplayFloatyMessage(objectId, text, style, colour, duration), (char*)obj + 0x18);
        }
    }
    return 0;
}

// From src/Scripting/0x00662310_ScriptCommand_SIGNALDAMAGE.cpp
// FUNCTION: 0x00662310
int ScriptCommand::SIGNALDAMAGE(int, int)
{
    int a = -1;
    int b = -1;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    CCCreature* object = g_clientExoApp->GetCreatureById(a);
    CCCreature* object_00 = g_clientExoApp->GetCreatureById(b);
    if (object != 0 && object_00 != 0) {
        if (object_00->isInParty.Get()) {
            if (object->isHostile.Get()) {
                if (IsObjectOnScreen(object_00, 0, 0, 0)) {
                    if (!IsObjectOnScreen(object, 0, 0, 0)) {
                        FloatyLayer::Get()->SignalDamage(object);
                    }
                }
            }
        }
    }
    return 0;
}

// From src/Scripting/0x006623E0_ScriptCommand_DISPLAYSTATUSMESSAGE.cpp
// FUNCTION: 0x006623E0
int ScriptCommand::DISPLAYSTATUSMESSAGE(int, int)
{
    ECBase::ECString s;
    int v = 0xffffff;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return -639;
    g_clientExoApp->guiSystem->DisplayStatusMessage(&s, v);
    return 0;
}

// From src/Scripting/0x00662870_ScriptCommand_EFFECTDAMAGE.cpp
// FUNCTION: 0x00662870
int ScriptCommand::EFFECTDAMAGE(int, int)
{
    int a;
    int b;
    int c;
    float damage;
    int obj;
    a = 0;
    b = 0;
    c = 0;
    if (g_pVirtualMachine->StackPopFloat(&damage) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&c) == 0)
        return -639;
    CGameEffect* effect = new CGameEffect(0x3f5);
    effect->SetFloat(0, damage);
    effect->SetInteger(0, a);
    effect->SetInteger(1, b);
    effect->SetInteger(2, c);
    CGameObjectArray* objects = g_clientExoApp->objectArray;
    bool found = objects->GetGameObject(selfId, &obj);
    if ((found == DAT_00B59409) && obj != 0)
        CGameEffect::SetCreatorFromObjectId(effect, selfId);
    if (g_pVirtualMachine->StackPushEngineStructure(3, (void*)(int)effect) == 0)
        return -638;
    if (effect != 0)
        delete effect;
    return 0;
}

// From src/Scripting/0x00662A00_ScriptCommand_EFFECTIMPACT.cpp
// FUNCTION: 0x00662A00
int ScriptCommand::EFFECTIMPACT(int, int)
{
    float f;
    int obj;
    int i0;
    int i1;
    int i2;
    int found;
    if (!g_pVirtualMachine->StackPopFloat(&f))
        return -639;
    if (!g_pVirtualMachine->StackPopObject(&obj))
        return -639;
    if (!g_pVirtualMachine->StackPopInteger(&i0))
        return -639;
    if (!g_pVirtualMachine->StackPopInteger(&i1))
        return -639;
    if (!g_pVirtualMachine->StackPopInteger(&i2))
        return -639;
    CGameEffect* effect = new CGameEffect(0x400);
    effect->SetFloat(0, f);
    effect->SetObject(0, obj);
    effect->SetInteger(0, i0);
    effect->SetInteger(1, i1);
    effect->SetInteger(2, i2);
    CGameObjectArray* objects = g_clientExoApp->objectArray;
    bool bVar = objects->GetGameObject(selfId, &found);
    if (bVar == DAT_00B59409 && found != 0)
        CGameEffect::SetCreatorFromObjectId(effect, selfId);
    if (!g_pVirtualMachine->StackPushEngineStructure(3, (void*)(int)effect))
        return -638;
    if (effect)
        delete effect;
    return 0;
}

// From src/Scripting/0x00662BB0_ScriptCommand_EffectModifyProperty.cpp
// FUNCTION: 0x00662BB0
int ScriptCommand::EffectModifyProperty(int kind, int unused)
{
    int i0;
    float f0;
    int i1;
    float f1;
    int i2;
    float f2;
    int obj;
    CGameEffect* e;

    if (g_pVirtualMachine->StackPopInteger(&i0) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&f0) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&i1) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&f1) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&i2) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&f2) == 0)
        return -639;

    if (kind == 0x34f)
        e = new CGameEffect(0x422);
    else
        e = new CGameEffect(0x3f4);

    e->SetInteger(0, i0);
    e->SetFloat(0, f0);
    if (i1 > 0) {
        e->SetInteger(1, i1);
        e->SetFloat(1, f1);
        if (i2 > 0) {
            e->SetInteger(2, i2);
            e->SetFloat(2, f2);
        }
    }

    CGameObjectArray* arr = g_clientExoApp->objectArray;
    if (arr->GetGameObject(selfId, &obj) == DAT_00B59409 && obj != 0)
        CGameEffect::SetCreatorFromObjectId(e, selfId);

    if (g_pVirtualMachine->StackPushEngineStructure(3, (void*)(int)e) == 0)
        return -638;
    delete e;
    return 0;
}

// From src/Scripting/0x00662EA0_ScriptCommand_SETCANLEVELUP.cpp
// FUNCTION: 0x00662EA0
int ScriptCommand::SETCANLEVELUP(int, int count)
{
    void* obj = (void*)-1;
    if (g_pVirtualMachine->StackPopObject((int*)&obj) == 0)
        return -639;
    if (count >= 2 && g_pVirtualMachine->StackPopInteger(&count) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById((unsigned int)obj);
    if (c != 0)
        c->UpdateCanLevelUp();
    return 0;
}

// From src/Scripting/0x00662F40_ScriptCommand_OPENCHANTERSGUI.cpp
// FUNCTION: 0x00662F40
int ScriptCommand::OPENCHANTERSGUI(int, int)
{
    int id = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    g_clientExoApp->GetJournal()->BuildChanterBoard(id);
    {
        SetFullScreenGUIMessage msg(L"Chanters");
        void* gs = g_clientExoApp->guiSystem;
        Messages::Send(&msg, gs);
    }
    return 0;
}

// From src/Scripting/0x006635E0_ScriptCommand_SHOWPARTYPICKERGUI.cpp
// FUNCTION: 0x006635E0
int ScriptCommand::SHOWPARTYPICKERGUI(int, int)
{
    ShowPartyPickerMessage msg;
    GameModeController* gmc = g_clientExoApp->gameModeController;
    void* v = *gmc->modes;
    Messages::Send(&msg, v);
    return 0;
}

// From src/Scripting/0x006636F0_ScriptCommand_SETTRAININGMODE.cpp
// FUNCTION: 0x006636F0
int ScriptCommand::SETTRAININGMODE(int, int)
{
    int mode = 0;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return -639;
    if (g_clientExoApp != 0) {
        if (g_clientExoApp->GetModule() != 0) {
            if (g_clientExoApp->GetModule()->field_0x498 != 0) {
                CCModule* m = g_clientExoApp->GetModule();
                m->field_0x498->ForScript_SetTrainingMode(mode);
            }
        }
    }
    return 0;
}

// From src/Scripting/0x00663AB0_ScriptCommand_SHOWCRAFTINGGUI.cpp
// FUNCTION: 0x00663AB0
int ScriptCommand::SHOWCRAFTINGGUI(int param_1, int)
{
    if (param_1 == 0x163) {
        param_1 = 0;
        int ok = g_pVirtualMachine->StackPopInteger(&param_1);
        if (ok == 0)
            return -639;
        int value = param_1;
        if (value != 0) {
            ScopedCraftingMessage msg(value);
            void* gui = g_clientExoApp->guiSystem;
            Messages::Send(&msg, gui);
        }
    }
    return 0;
}

// From src/Scripting/0x00663B80_ScriptCommand_SHOWSPECUNLOCKEDNOTIFICATION.cpp
// FUNCTION: 0x00663B80
int ScriptCommand::SHOWSPECUNLOCKEDNOTIFICATION(int, int)
{
    int id = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    party->notifications.ForScript_ShowSpecUnlockedNotification(id);
    return 0;
}

// From src/Scripting/0x00664440_ScriptCommand_SETLOCNAME.cpp
// FUNCTION: 0x00664440
int ScriptCommand::SETLOCNAME(int, int)
{
    int objectId = 0xffffffff;
    int stringId;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&stringId) == 0)
        return -639;
    void* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj == 0)
        return 0;
    LocString s(stringId);
    typedef void(__thiscall * SetFn)(void*, LocString*);
    ((SetFn)((*(void***)obj)[76]))(obj, &s);
    return 0;
}

// From src/Scripting/0x00664E80_ScriptCommand_RESETATMOSPHERE.cpp
// FUNCTION: 0x00664E80
int ScriptCommand::RESETATMOSPHERE(int, int)
{
    CCParty* party = g_clientExoApp->GetParty();
    CCArea* area = party->GetControlledArea();
    if (area != 0) {
        area->chunkManager_658->ResetAtmosphere();
    }
    return 0;
}

// From src/Scripting/0x00664FD0_ScriptCommand_OPENPRIMARYWORLDMAP.cpp
// FUNCTION: 0x00664FD0
int ScriptCommand::OPENPRIMARYWORLDMAP(int, int)
{
    WorldMap* w = g_clientExoApp->GetWorldMap();
    if (w != 0) {
        w->ForScript_OpenPrimaryWorldMap();
    }
    return 0;
}

// From src/Scripting/0x00664FF0_ScriptCommand_CLOSEPRIMARYWORLDMAP.cpp
// FUNCTION: 0x00664FF0
int ScriptCommand::CLOSEPRIMARYWORLDMAP(int, int)
{
    WorldMap* wm = g_clientExoApp->GetWorldMap();
    if (wm != 0) {
        wm->ForScript_ClosePrimaryWorldMap();
    }
    return 0;
}

// From src/Scripting/0x00665010_ScriptCommand_OPENFADEMAP.cpp
// FUNCTION: 0x00665010
int ScriptCommand::OPENFADEMAP(int, int)
{
    WorldMap* map = g_clientExoApp->GetWorldMap();
    if (map != 0) {
        map->ForScript_OpenFadeMap();
    }
    return 0;
}

// From src/Scripting/0x00665030_ScriptCommand_REVEALCURRENTMAP.cpp
// FUNCTION: 0x00665030
int ScriptCommand::REVEALCURRENTMAP(int, int)
{
    char* area = (char*)g_clientExoApp->GetControlledCreatureArea();
    if (area != 0) {
        ExploredAreaMap* map = *(ExploredAreaMap**)(area + 0x4f8);
        if (map != 0)
            map->SetAllExplored(1);
    }
    return 0;
}

// From src/Scripting/0x006651A0_ScriptCommand_WORLDMAPCOMPLETERANDOMENCOUNTER.cpp
// FUNCTION: 0x006651A0
int ScriptCommand::WORLDMAPCOMPLETERANDOMENCOUNTER(int, int)
{
    WorldMap* map = g_clientExoApp->GetWorldMap();
    if (map != 0) {
        map->ForScript_WorldMapCompleteRandomEncounter();
    }
    return 0;
}

// From src/Scripting/0x00665290_ScriptCommand_ADDITEMPROPERTY.cpp
// FUNCTION: 0x00665290
int ScriptCommand::ADDITEMPROPERTY(int, int)
{
    int obj = -1;
    int b = 0;
    int c = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&c) == 0)
        return -639;
    CCItem* item = (CCItem*)g_clientExoApp->GetItemById((unsigned int)obj);
    if (item != 0 && b > 0 && c > 0) {
        unsigned int wearer = item->wearerId;
        CCCreature* cr = (CCCreature*)g_clientExoApp->GetCreatureById(wearer);
        if (cr != 0) {
            cr->ForScript_AddItemProperty(item, b, c);
            return 0;
        }
        item->AddProperty(b, c, -1, -1);
    }
    return 0;
}

// From src/Scripting/0x00665370_ScriptCommand_REMOVEITEMPROPERTY.cpp
// FUNCTION: 0x00665370
int ScriptCommand::REMOVEITEMPROPERTY(int, int)
{
    int objectId = 0xffffffff;
    int propertyId = 0;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&propertyId) == 0)
        return -639;
    CCItem* item = g_clientExoApp->GetItemById(objectId);
    if (item != 0) {
        CCCreature* creature = g_clientExoApp->GetCreatureById(item->wearerId);
        if (creature != 0) {
            creature->ForScript_RemoveItemProperty(item, propertyId);
            return 0;
        }
        item->RemoveProperty(propertyId);
    }
    return 0;
}

// From src/Scripting/0x006654B0_ScriptCommand_SETITEMIRREMOVABLE.cpp
// FUNCTION: 0x006654B0
int ScriptCommand::SETITEMIRREMOVABLE(int, int)
{
    int objectId;
    int value;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CCItem* item = (CCItem*)g_clientExoApp->GetItemById(objectId);
    if (item != 0)
        item->SetIrremovable(value != 0);
    return 0;
}

// From src/Scripting/0x00665570_ScriptCommand_GETITEMPROPERTYPOWER.cpp
// FUNCTION: 0x00665570
int ScriptCommand::GETITEMPROPERTYPOWER(int, int)
{
    int local_10 = 0;
    int local_c = -1;
    int local_4;
    int local_8;
    CCItem* item;

    if (g_pVirtualMachine->StackPopObject(&local_4) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&local_c) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&local_10) == 0)
        return -639;
    local_8 = 0;
    item = g_clientExoApp->GetItemById(local_4);
    if (item != 0)
        item->SumPropertyPower(local_c, &local_8, local_10 != 0);
    if (g_pVirtualMachine->StackPushInteger(local_8) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x00665630_ScriptCommand_SETCREATURES_TIME_BEFORE_DECAY.cpp
// FUNCTION: 0x00665630
int ScriptCommand::SETCREATURES_TIME_BEFORE_DECAY(int param, int)
{
    int value = 0;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    if (param == 0x2be)
        g_timeBeforeDecay = value;
    return 0;
}

// From src/Scripting/0x00665670_ScriptCommand_GETITEMSTAT.cpp
// FUNCTION: 0x00665670
int ScriptCommand::GETITEMSTAT(int, int)
{
    int id = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int stat = 0;
    if (g_pVirtualMachine->StackPopInteger(&stat) == 0)
        return -639;
    CCItem* item = g_clientExoApp->GetItemById(id);
    float result = 0.0f;
    if (item != 0)
        result = item->GetStat(stat);
    return g_pVirtualMachine->StackPushFloat(result) != 0 ? 0 : -638;
}

// From src/Scripting/0x00665710_ScriptCommand_CANUSEITEM.cpp
// FUNCTION: 0x00665710
int ScriptCommand::CANUSEITEM(int, int)
{
    int a = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    int b = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById(a);
    CCItem* item = g_clientExoApp->GetItemById(b);
    int value = 0;
    if (creature != 0 && item != 0)
        value = creature->ForScript_CanUseItem(item) != 0;
    int pushed = g_pVirtualMachine->StackPushInteger(value);
    return pushed != 0 ? 0 : -638;
}

// From src/Scripting/0x006657B0_ScriptCommand_ISPACKAGELOADED.cpp
// FUNCTION: 0x006657B0
int ScriptCommand::ISPACKAGELOADED(int, int)
{
    ECBase::ECString name;
    int loaded = 0;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    CClientExoApp* app = g_clientExoApp;
    if (app != 0) {
        ModuleResourceManager* mgr = app->moduleResourceManager;
        if (mgr != 0)
            loaded = mgr->IsPackageLoaded(&name);
    }
    if (g_pVirtualMachine->StackPushInteger(loaded) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x006658B0_ScriptCommand_SHOWALLCODEXENTRIES.cpp
// FUNCTION: 0x006658B0
int ScriptCommand::SHOWALLCODEXENTRIES(int, int)
{
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0 && party->plotManager != 0) {
        party->plotManager->ShowAllCodexEntries();
    }
    return 0;
}

// From src/Scripting/0x006658E0_ScriptCommand_SETPLOTACTIONSET.cpp
// FUNCTION: 0x006658E0
int ScriptCommand::SETPLOTACTIONSET(int, int)
{
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CCModule* module = g_clientExoApp->GetModule();
    if (module->armyControl != 0)
        module->armyControl->ForScript_SetPlotActionSet(value);
    return 0;
}

// From src/Scripting/0x00665EF0_ScriptCommand_MOVEITEM.cpp
// FUNCTION: 0x00665EF0
int ScriptCommand::MOVEITEM(int, int)
{
    int a = 0;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    int b = 0;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    int c = 0;
    if (g_pVirtualMachine->StackPopObject(&c) == 0)
        return -639;
    void* p1 = g_clientExoApp->GetItemPossessorById(a);
    ItemPossessor* p2 = (ItemPossessor*)g_clientExoApp->GetItemPossessorById(b);
    void* item = g_clientExoApp->GetItemById(c);
    if (item != 0 && p1 != 0 && p2 != 0) {
        InventoryFlagsScope s;
        p2->MoveItemIn(item);
    }
    return 0;
}

// From src/Scripting/0x00666020_ScriptCommand_MOVEALLITEMS.cpp
// FUNCTION: 0x00666020
int ScriptCommand::MOVEALLITEMS(int, int)
{
    int a = 0;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    int b = 0;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    ItemPossessor* p = g_clientExoApp->GetItemPossessorById(a);
    ItemPossessor* q = g_clientExoApp->GetItemPossessorById(b);
    if (p != 0 && q != 0) {
        q->MoveAllItemsIn(a);
    }
    return 0;
}

// From src/Scripting/0x006660C0_ScriptCommand_REMOVEITEMSBYTAG.cpp
// FUNCTION: 0x006660C0
int ScriptCommand::REMOVEITEMSBYTAG(int, int argc)
{
    int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int count;
    ECBase::ECString tag;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return -639;
    count = -1;
    if (argc >= 3) {
        if (g_pVirtualMachine->StackPopInteger(&count) == 0)
            return -639;
    }
    ItemPossessor* p = (ItemPossessor*)g_clientExoApp->GetItemPossessorById(objId);
    if (p != 0) {
        ItemMove move = p->TakeItemsByTag(&tag, count);
        move.DestroyDisplacedItems();
    }
    return 0;
}

// From src/Scripting/0x00666380_ScriptCommand_INITHEARTBEAT.cpp
// FUNCTION: 0x00666380
int ScriptCommand::INITHEARTBEAT(int, int)
{
    int obj;
    obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById((unsigned int)obj);
    float interval = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&interval) == 0)
        return -639;
    if (creature != 0)
        creature->ForScript_InitHeartbeat(interval);
    return 0;
}

// From src/Scripting/0x00666400_ScriptCommand_ENDHEARTBEAT.cpp
// FUNCTION: 0x00666400
int ScriptCommand::ENDHEARTBEAT(int, int)
{
    int obj = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_EndHeartbeat();
    return 0;
}

// From src/Scripting/0x00666790_ScriptCommand_SETCAMERAZOOM.cpp
// FUNCTION: 0x00666790
int ScriptCommand::SETCAMERAZOOM(int, int)
{
    float v;
    if (g_pVirtualMachine->StackPopFloat(&v) == 0)
        return -639;
    CameraControllerExplore* cam = g_clientExoApp->gameModeController->cameraController;
    if (cam != 0) {
        if (v > 0.0f) {
            if (v < 1.0f) {
                cam->scriptZoomTarget = (volatile float&)v * 2.0 - 1.0;
                return 0;
            }
            v = 1.0f;
        } else {
            v = 0.0f;
        }
        cam->scriptZoomTarget = (v + v) - 1.0;
    }
    return 0;
}

// From src/Scripting/0x00666810_ScriptCommand_GETACHIEVEMENTCOUNT.cpp
// FUNCTION: 0x00666810
int ScriptCommand::GETACHIEVEMENTCOUNT(int, int)
{
    int index;
    AchievementBuffer ach;
    int result = -1;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return -639;
    if (EclipseGame::Get() != 0) {
        EclipseGame::Get()->GetOnlineFeatures()->GetAchievement(&ach, index);
        result = ach.count;
        ((OnlineFeatures::Achievement*)&ach)->~Achievement();
    }
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : -638;
}

// From src/Scripting/0x006668D0_ScriptCommand_GETROAMLOCATION.cpp
// FUNCTION: 0x006668D0
int ScriptCommand::GETROAMLOCATION(int, int)
{
    int id;
    CScriptLocation* loc = new CScriptLocation();
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CClientCreature* c = (CClientCreature*)(g_clientExoApp->GetCreatureById(id));
    if (c != 0) {
        Vec4 v;
        loc->area = c->f254;
        v.x = c->fcd0;
        v.y = c->fcd4;
        v.z = c->fcd8;
        *(__m128*)&loc->position = *(__m128*)&v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        *(__m128*)&loc->orientation = *(__m128*)&v;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(1, (void*)(int)loc) == 0)
        return -638;
    if (loc != 0) {
        reinterpret_cast<LocationDestruction::CScriptLocation*>(loc)->~CScriptLocation();
        operator delete(loc);
    }
    return 0;
}

// From src/Scripting/0x00666B40_ScriptCommand_GETTIMEPLAYEDSECOND.cpp
// FUNCTION: 0x00666B40
int ScriptCommand::GETTIMEPLAYEDSECOND(int, int)
{
    int t = -1;
    if (g_clientExoApp != 0) {
        CCPlayer* p = g_clientExoApp->player;
        if (p != 0)
            t = p->ForScript_GetPlayTime();
    }
    int r = g_pVirtualMachine->StackPushInteger(t);
    return (r != 0) ? 0 : -638;
}

// From src/Scripting/0x00666CB0_ScriptCommand_OPENJOURNALPRCTAB.cpp
// FUNCTION: 0x00666CB0
int ScriptCommand::OPENJOURNALPRCTAB(int, int count)
{
    LocalObject<std::wstring, 28> text;
    if (0 < count) {
        if (g_pVirtualMachine->StackPopString((ECBase::ECString*)&text.get()) == 0)
            return 0xfffffd81;
    }
    LocalObject<GUI::GoToJournalPRCTabMessage, 32> msg;
    reinterpret_cast<StringAssignment*>(&msg.get().name)->FUN_004C2AB0(text.get());
    void* gui = g_clientExoApp->guiSystem;
    Messages::Send(&msg.get(), gui);
    return 0;
}

// From src/Scripting/0x00666DA0_ScriptCommand_LOGSTORYEVENT.cpp
// FUNCTION: 0x00666DA0
int ScriptCommand::LOGSTORYEVENT(int, int)
{
    int v = 0;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return -639;
    if (v > 0) {
        if (g_clientExoApp != 0 && g_clientExoApp->saveGame != 0) {
            ECBase::ECString s(L"");
            SaveGame* sg = g_clientExoApp->saveGame;
            sg->ForScript_LogStoryEvent(v, &s);
        }
    }
    return 0;
}

// From src/Scripting/0x00668820_ScriptCommand_PRINTTOLOG.cpp
// FUNCTION: 0x00668820
int ScriptCommand::PRINTTOLOG(int, int)
{
    void* s;
    if (g_pVirtualMachine->StackPeekString(&s, 0) == 0)
        return -639;
    if (!Stub::ReturnFalse()) {
        if (EngineServices::Get() != 0) {
            unsigned* p = (unsigned*)s;
            unsigned text;
            if (p[6] >= 8u)
                text = p[1];
            else
                text = (unsigned)s + 4;
            ECLog::LogNoFlush(EngineServices::GetLog(), L".\\svmachinecommands.cpp", 0x1025, 0x14, L"%ls", text);
        }
    }
    g_pVirtualMachine->StackPopCells(1);
    return 0;
}

// From src/Scripting/0x00669100_ScriptCommand_FLOATTOSTRING.cpp
// FUNCTION: 0x00669100
int ScriptCommand::FLOATTOSTRING(int, int)
{
    ECBase::ECString fmt;
    ECBase::ECString out;
    float f;
    int width;
    int prec;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&width) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&prec) == 0)
        return -639;
    if (width <= 0x12) {
        if (width < 0)
            width = 0;
    } else {
        width = 0x12;
    }
    if (prec <= 9) {
        if (prec < 0)
            prec = 0;
    } else {
        prec = 9;
    }
    if (width >= 10)
        ECBase::ECString::Format(&fmt, L"%%%2d.%02df", width, prec);
    else
        ECBase::ECString::Format(&fmt, L"%%%1d.%02df", width, prec);
    ECBase::ECString::Format(&out, fmt.c_str(), (double)f);
    if (g_pVirtualMachine->StackPushString(&out) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x006692A0_ScriptCommand_CHARTOINT.cpp
// FUNCTION: 0x006692A0
int ScriptCommand::CHARTOINT(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    int c = (unsigned short)*s.c_str();
    if (g_pVirtualMachine->StackPushInteger(c) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x00669890_ScriptCommand_SETCREATUREPROPERTY.cpp
// FUNCTION: 0x00669890
int ScriptCommand::SETCREATUREPROPERTY(int, int)
{
    int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    float f;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    int flag = 1;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    char* creature = (char*)g_clientExoApp->GetCreatureById(objId);
    if (creature == 0)
        return 0;
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*
        attr = (SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage,
            SmartData::ObserverNotification>*)(creature + 0x7c4);
    if (attr->Get() == 0)
        return 0;
    switch (flag) {
    case 1:
    case 2:
        ((CCCreatureStats*)attr->Get())->SetBase(value, f, 1);
        return 0;
    case 3:
        ((CCCreatureStats*)attr->Get())->SetCurrent(value, f, 1);
        return 0;
    case 4:
        ((CCCreatureStats*)attr->Get())->SetModifier(value, f, 1);
        return 0;
    }
    return 0;
}

// From src/Scripting/0x00669F20_ScriptCommand_GETITEMMATERIALTYPE.cpp
// FUNCTION: 0x00669F20
int ScriptCommand::GETITEMMATERIALTYPE(int, int)
{
    int id = -1;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    void* item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        value = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>*)((char*)item + 0x4fc))
                    ->Get();
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x0066A060_ScriptCommand_GETITEMMATERIALPROGRESSION.cpp
// FUNCTION: 0x0066A060
int ScriptCommand::GETITEMMATERIALPROGRESSION(int, int)
{
    int id = 0xffffffff;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    void* item = g_clientExoApp->GetItemById(id);
    if (item != 0) {
        SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
            SmartData::ObserverNotification>* attr = (SmartData::Attribute<int, SmartData::NoMemberLookup,
            SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)item + 0x50c);
        result = attr->Get();
    }
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x0066A7A0_ScriptCommand_TOGGLEGAMEPAUSE.cpp
// FUNCTION: 0x0066A7A0
int ScriptCommand::TOGGLEGAMEPAUSE(int, int)
{
    int flag;
    int r = g_pVirtualMachine->StackPopInteger(&flag);
    if (r == 0) {
        CClientExoApp* app = g_clientExoApp;
        app->SetPaused(((Stub*)&app->pausedFlag)->GetByte_0xC() == 0, r);
        return 0;
    }
    if (flag != 0) {
        g_clientExoApp->SetPaused(true, 0);
        return 0;
    }
    g_clientExoApp->SetPaused(false, 0);
    return 0;
}

// From src/Scripting/0x0066AC20_ScriptCommand_GETPARTYLEADER.cpp
// FUNCTION: 0x0066AC20
int ScriptCommand::GETPARTYLEADER(int, int)
{
    int obj = -1;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0)
        obj = party->leader.Get();
    int r = g_pVirtualMachine->StackPushObject(obj);
    return (r != 0) ? 0 : -638;
}

// From src/Scripting/0x0066AC60_ScriptCommand_ISPARTYAIENABLED.cpp
// FUNCTION: 0x0066AC60
int ScriptCommand::ISPARTYAIENABLED(int, int)
{
    int obj;
    int esi = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int tactics = (int)PartyTactics::Of(obj);
    if (tactics != 0) {
        Stub* s = (Stub*)(tactics + 0x5c);
        esi = s->GetByte_0xC();
    }
    return g_pVirtualMachine->StackPushInteger(esi) != 0 ? 0 : -638;
}

// From src/Scripting/0x0066AD80_ScriptCommand_GETTACTICTARGETTYPE.cpp
// FUNCTION: 0x0066AD80
int ScriptCommand::GETTACTICTARGETTYPE(int, int)
{
    int value = 0;
    int obj;
    int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    idx = idx - 1;
    void* e = PartyTactics::EntryOf(obj, idx);
    if (e != 0) {
        value = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>*)((char*)e + 0x68))
                    ->Get();
    }
    int r = g_pVirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : -638;
}

// From src/Scripting/0x0066AE10_ScriptCommand_GETTACTICTARGETOBJECT.cpp
// FUNCTION: 0x0066AE10
int ScriptCommand::GETTACTICTARGETOBJECT(int, int)
{
    int obj;
    int idx;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    idx = idx - 1;
    void* entry = PartyTactics::EntryOf(obj, idx);
    if (entry != 0) {
        value = (int)((SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>*)((char*)entry + 0x78))
                    ->Get();
    }
    return g_pVirtualMachine->StackPushObject(value) != 0 ? 0 : -638;
}

// From src/Scripting/0x0066AEA0_ScriptCommand_GETTACTICCONDITION.cpp
// FUNCTION: 0x0066AEA0
int ScriptCommand::GETTACTICCONDITION(int, int)
{
    int value = 0;
    int obj;
    int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    idx = idx - 1;
    void* entry = PartyTactics::EntryOf(obj, idx);
    if (entry != 0) {
        value = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>*)((char*)entry + 0x88))
                    ->Get();
    }
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x0066AF30_ScriptCommand_GETTACTICCONDITIONOBJECT.cpp
// FUNCTION: 0x0066AF30
int ScriptCommand::GETTACTICCONDITIONOBJECT(int, int)
{
    int value = -1;
    int obj;
    int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    idx = idx - 1;
    void* entry = PartyTactics::EntryOf(obj, idx);
    if (entry != 0) {
        SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage,
            SmartData::ObserverNotification>* attr = (SmartData::Attribute<void*, SmartData::NoMemberLookup,
            SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)entry + 0x98);
        value = (int)attr->Get();
    }
    if (g_pVirtualMachine->StackPushObject(value) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x0066AFC0_ScriptCommand_GETTACTICCOMMAND.cpp
// FUNCTION: 0x0066AFC0
int ScriptCommand::GETTACTICCOMMAND(int, int)
{
    int value = 0;
    int obj;
    int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    idx = idx - 1;
    void* entry = PartyTactics::EntryOf(obj, idx);
    if (entry != 0)
        value = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>*)((char*)entry + 0xa8))
                    ->Get();
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}

// From src/Scripting/0x0066B900_ScriptCommand_SETAUTOLEVELUP.cpp
// FUNCTION: 0x0066B900
int ScriptCommand::SETAUTOLEVELUP(int, int)
{
    int obj = -1;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    value = 0;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0) {
        CCCreatureStats* stats
            = ((SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage,
                   SmartData::ObserverNotification>*)((char*)creature + 0x7c4))
                  ->Get();
        if (stats != 0)
            stats->ForScript_SetAutoLevelUp(value);
    }
    return 0;
}

// From src/Scripting/0x0066BD00_ScriptCommand_GETITEMVALUE.cpp
// FUNCTION: 0x0066BD00
int ScriptCommand::GETITEMVALUE(int, int)
{
    int id;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    void* item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        value = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>*)((char*)item + 0x5a8))
                    ->Get();
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}

// From src/Scripting/0x0066BD70_ScriptCommand_ISITEMIRREMOVABLE.cpp
// FUNCTION: 0x0066BD70
int ScriptCommand::ISITEMIRREMOVABLE(int, int)
{
    int id;
    unsigned int result = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    void* item = g_clientExoApp->GetItemById(id);
    if (item != 0) {
        Stub* s = (Stub*)((char*)item + 0x630);
        result = s->GetByte_0xC();
    }
    return g_pVirtualMachine->StackPushInteger(result) ? 0 : -638;
}

// From src/Scripting/0x0066BDE0_ScriptCommand_ISITEMINDESTRUCTIBLE.cpp
// FUNCTION: 0x0066BDE0
int ScriptCommand::ISITEMINDESTRUCTIBLE(int, int)
{
    int obj;
    unsigned int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    void* item = g_clientExoApp->GetItemById(obj);
    if (item != 0) {
        result = ((Stub*)((char*)item + 0x640))->GetByte_0xC();
    }
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x0066C2A0_ScriptCommand_GETMAXINVENTORYSIZE.cpp
// FUNCTION: 0x0066C2A0
int ScriptCommand::GETMAXINVENTORYSIZE(int, int)
{
    int id = -1;
    int value = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (id == -1)
        id = g_clientExoApp->GetControlledCreatureId();
    char* creature = (char*)g_clientExoApp->GetCreatureById(id);
    if (creature != 0) {
        int* p = (int*)((Stub*)(creature + 0xbf0))->GetAddress_0xC();
        int* q = (int*)((Stub*)(char*)(*p + 8))->GetAddress_0xC();
        if (*q != 0)
            value = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>*)(*q + 0x28))
                        ->Get();
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}

// From src/Scripting/0x0066C400_ScriptCommand_REMOVEITEMFROMINVENTORY.cpp
// FUNCTION: 0x0066C400
int ScriptCommand::REMOVEITEMFROMINVENTORY(int, int argc)
{
    int objId;
    int count;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    count = -1;
    if (argc >= 2) {
        if (g_pVirtualMachine->StackPopInteger(&count) == 0)
            return -639;
    }
    CCItem* item = g_clientExoApp->GetItemById(objId);
    if (item != 0) {
        if (((Stub*)((char*)item + 0x5d0))->GetByte_0xC() == 0) {
            ItemMove move = ItemLocation::RemoveItemFromItsLocation(item, count);
            if (move.success && move.item != 0) {
                move.item->ForScript_DestroyObject(0);
            }
        }
    }
    return 0;
}

// From src/Scripting/0x0066D0A0_ScriptCommand_GETCREATUREATTRIBUTE.cpp
// FUNCTION: 0x0066D0A0
int ScriptCommand::GETCREATUREATTRIBUTE(int, int)
{
    float value = -1.0f;
    int status = GetCreatureProperty(&value);
    if (status == 0) {
        int v = (int)value;
        int r = g_pVirtualMachine->StackPushInteger(v);
        return (r != 0) ? 0 : -638;
    }
    return status;
}

// From src/Scripting/0x0066D0E0_ScriptCommand_GETCREATUREPROPERTY.cpp
// FUNCTION: 0x0066D0E0
int ScriptCommand::GETCREATUREPROPERTY(int, int)
{
    float value = -1.0f;
    int r = GetCreatureProperty(&value);
    if (r == 0) {
        r = g_pVirtualMachine->StackPushFloat(value);
        r = (r != 0) ? 0 : -638;
    }
    return r;
}

// From src/Scripting/0x0066D1C0_ScriptCommand_GETCOMMANDQUEUESIZE.cpp
// FUNCTION: 0x0066D1C0
int ScriptCommand::GETCOMMANDQUEUESIZE(int, int)
{
    unsigned int size = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    void* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0) {
        Stub* s = (Stub*)((char*)o + 0x2cc);
        size = s->GetDword_0x8();
    }
    return g_pVirtualMachine->StackPushInteger(size) != 0 ? 0 : -638;
}

// From src/Scripting/0x0066DA90_ScriptCommand_INTRIGGER.cpp
// FUNCTION: 0x0066DA90
int ScriptCommand::INTRIGGER(int, int)
{
    int id;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int value = 0;
    char* creature = (char*)g_clientExoApp->GetCreatureById(obj);
    if (creature != 0) {
        Core::VectorHolder* v = (Core::VectorHolder*)(creature + 0xba8);
        if (v != 0)
            value = v->VectorContains(&id);
    }
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}

// From src/Scripting/0x0066E0E0_ScriptCommand_ADDCOMMAND.cpp
// FUNCTION: 0x0066E0E0
int ScriptCommand::ADDCOMMAND(int, int paramCount)
{
    int value = 0;
    Command* local_14 = 0;
    int local_10 = -1;
    CSCommandHandler* pCVar1 = g_clientExoApp->aiMaster->commandHandler;
    int local_c;
    int local_8;
    int local_4;

    if (g_pVirtualMachine->StackPopObject(&local_c) == 0)
        return -0x27f;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void**)&local_14) == 0)
        return -0x27f;
    if (g_pVirtualMachine->StackPopInteger(&local_4) == 0)
        return -0x27f;
    if (g_pVirtualMachine->StackPopInteger(&local_8) == 0)
        return -0x27f;
    if (paramCount > 4) {
        if (g_pVirtualMachine->StackPopInteger(&local_10) == 0)
            return -0x27f;
    }
    CCObject* obj = g_clientExoApp->GetObjectById(local_c);
    if (obj == 0 || local_14 == 0) {
        if (pCVar1 != 0 && local_14 != 0) {
            pCVar1->pool.Release(&local_14);
        }
    } else {
        local_14->isStatic = local_8;
        value = obj->AddCommand(local_14, local_4, local_10);
    }
    return (g_pVirtualMachine->StackPushInteger(value) != 0) ? 0 : -0x27e;
}

// From src/Scripting/0x0066E3F0_ScriptCommand_SETLOCALCOMMAND.cpp
// FUNCTION: 0x0066E3F0
int ScriptCommand::SETLOCALCOMMAND(int, int)
{
    Command* cmd;
    int objectId;
    ECBase::ECString name;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void**)(int*)&cmd) == 0)
        return -639;
    GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(objectId);
    if (obj) {
        ScriptVariableTable* table;
        if (obj->type == 4) {
            int sub = obj->vf08();
            table = (ScriptVariableTable*)(sub + 0x260);
        } else if (obj->type == 3) {
            int sub = obj->vf1C();
            table = (ScriptVariableTable*)(sub + 0x394);
        } else {
            table = 0;
            if (obj->vf18() != 0) {
                int sub = obj->vf18();
                table = (ScriptVariableTable*)(sub + 0x2e0);
            }
        }
        if (table) {
            // This header has no default constructor; the original key is uninitialized storage.
            int keyStorage[sizeof(ScriptVariableKey) / sizeof(int)];
            ScriptVariableKey& key = *reinterpret_cast<ScriptVariableKey*>(keyStorage);
            key.ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), &name, 1);
            table->ForScript_SetLocalCommand(&key, cmd, 0, true);
        }
    }
    ((CommandPool*)this)->ReleaseCommand(&cmd);
    return 0;
}

// From src/Scripting/0x0066EB20_ScriptCommand_REMOVECOMMAND.cpp
// FUNCTION: 0x0066EB20
int ScriptCommand::REMOVECOMMAND(int, int)
{
    int obj;
    unsigned short* cmd;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void**)&cmd) == 0)
        return -639;
    CCObject* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        o->ForScript_RemoveCommand(*cmd);
    CommandPool* pool = (CommandPool*)this;
    typedef void(__thiscall * ReleaseCommandCall)(CommandPool*, void*);
    ((CommandPool*)(pool))->ReleaseCommand(&cmd);
    return 0;
}

// From src/Scripting/0x0066EBA0_ScriptCommand_GETCOMMANDTYPE.cpp
// FUNCTION: 0x0066EBA0
int ScriptCommand::GETCOMMANDTYPE(int, int)
{
    int cmd = 0;
    unsigned char type = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void**)&cmd) == 0)
        return -639;
    if (cmd != 0)
        type = *(unsigned char*)(cmd + 2);
    if (g_pVirtualMachine->StackPushInteger(type) == 0)
        return -638;
    typedef void(__thiscall * ReleaseCommandFn)(CommandPool*, void*);
    ((CommandPool*)((CommandPool*)this))->ReleaseCommand(&cmd);
    return 0;
}

// From src/Scripting/0x0066EC10_ScriptCommand_GETCOMMANDPRIORITY.cpp
// FUNCTION: 0x0066EC10
int ScriptCommand::GETCOMMANDPRIORITY(int, int)
{
    int cmd = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void**)&cmd) == 0)
        return -639;
    if (g_pVirtualMachine->StackPushInteger(0) == 0)
        return -638;
    typedef void(__thiscall * ReleaseCommandCall)(CommandPool*, void*);
    ((CommandPool*)((CommandPool*)this))->ReleaseCommand(&cmd);
    return 0;
}

// From src/Scripting/0x0066EC70_ScriptCommand_GETCOMMANDINT.cpp
// FUNCTION: 0x0066EC70
int ScriptCommand::GETCOMMANDINT(int, int)
{
    int value = 0;
    int cmd = 0;
    int idx = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void**)&cmd) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    if (cmd != 0)
        value = ((CDataArrays*)*(int*)(cmd + 4))->GetInteger(idx);
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    typedef void(__thiscall * ReleaseCommandCall)(CommandPool*, void*);
    ((CommandPool*)((CommandPool*)this))->ReleaseCommand(&cmd);
    return 0;
}

// From src/Scripting/0x0066ED10_ScriptCommand_SETCOMMANDINT.cpp
// FUNCTION: 0x0066ED10
int ScriptCommand::SETCOMMANDINT(int, int)
{
    int local_c = 0;
    int local_4 = 0;
    int local_8 = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void**)&local_c) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&local_8) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&local_4) == 0)
        return -639;
    if (local_c != 0)
        (*(CDataArrays**)(local_c + 4))->SetInteger(local_4, local_8);
    ((CommandPool*)this)->ReleaseCommand(&local_c);
    return 0;
}

// From src/Scripting/0x0066EF20_ScriptCommand_GETCOMMANDOBJECT.cpp
// FUNCTION: 0x0066EF20
int ScriptCommand::GETCOMMANDOBJECT(int, int)
{
    EngineStruct* local8 = 0;
    int local4 = 0;
    int value = -1;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void**)(int*)&local8) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&local4) == 0)
        return -639;
    if (local8 != 0)
        value = local8->arrays->GetObject(local4);
    if (g_pVirtualMachine->StackPushObject(value) == 0)
        return -638;
    typedef void(__thiscall * ReleaseFunction)(CommandPool*, void*);
    ((CommandPool*)(this))->ReleaseCommand(&local8);
    return 0;
}

// From src/Scripting/0x0066EFC0_ScriptCommand_SETCOMMANDOBJECT.cpp
// FUNCTION: 0x0066EFC0
int ScriptCommand::SETCOMMANDOBJECT(int, int)
{
    int local_c = 0;
    int local_4 = 0;
    int local_8 = -1;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void**)&local_c) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&local_8) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&local_4) == 0)
        return -639;
    if (local_c != 0) {
        CDataArrays* arr = *(CDataArrays**)(local_c + 4);
        arr->SetObject(local_4, local_8);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, (void*)local_c) == 0)
        return -638;
    typedef void(__thiscall * ReleaseCommandFn)(CommandPool*, void*);
    ((CommandPool*)((CommandPool*)this))->ReleaseCommand(&local_c);
    return 0;
}
