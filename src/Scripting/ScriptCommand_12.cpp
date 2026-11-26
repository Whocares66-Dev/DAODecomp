#include "ScriptVariableTable.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "Stub.h"
#include <windows.h>
#include "ScriptVariableKey.h"  // verified class header (tools/adopt.py)
#include "CClientExoApp.h"
#include <xmmintrin.h>
#include "CScriptLocation.h"  // verified class header (tools/adopt.py)
#include <new>
#include "Math/Vector3.h"
#include "CCModule.h"
#include "ECBase/ECString.h"
#include <string>
#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include <math.h>
#include "ScriptArray.h"

// The VM uses the game's out-of-line default constructor and assignment.
class LocalString {
    wchar_t storage[sizeof(ECBase::ECString) / sizeof(wchar_t)];
public:
    void FUN_004C0D90();
    __forceinline LocalString() { FUN_004C0D90(); }
    __forceinline ~LocalString() { value()->~ECString(); }
    __forceinline ECBase::ECString* value() { return reinterpret_cast<ECBase::ECString*>(storage); }
    ECBase::ECString& FUN_004C2AB0(const ECBase::ECString&);
};
#pragma comment(linker, "/alternatename:?FUN_004C0D90@LocalString@@QAEXXZ=??0wstring@std@@QAE@XZ")
#pragma comment(linker, "/alternatename:?FUN_004C2AB0@LocalString@@QAEAAVwstring@std@@ABV23@@Z=??4wstring@std@@QAEAAV01@ABV01@@Z")


class GameObject {
public:
    virtual int vf00();
    virtual int vf04();
    virtual int vf08();
    virtual int vf0C();
    virtual int vf10();
    virtual int vf14();
    virtual int vf18();
    virtual int vf1C();
    int pad[4];
    char type;
};

struct __declspec(align(16)) VectorStorage {
    Vector3f value;
    VectorStorage() {}
    __forceinline VectorStorage& operator=(const VectorStorage& other) { *(__m128*)this = *(__m128*)&other; return *this; }
};


class CDataArrays {
public:
    virtual ~CDataArrays();
    char pad0[0x14];
    int* vectors;
    int pad1[2];
    int objectId;
    Vector3* GetVector(unsigned int index);
};



class CCObject {
public:
    char pad0[0x254];
    unsigned int areaId;
};

__declspec(align(16)) struct Vec4f {
    float x, y, z, w;
};

struct EngineStructure {
    int pad0[4];
    Vec4f loc;
    ~EngineStructure();
};

class CCParty {
public:
    int ForScript_GetFollowerApproval(int);
};

class TutorialControl {
public:
    void ForScript_BeginTrainingStep(int a, int b, int c);
};

class Journal {
public:
    bool IsInPlotGroups(void* resref);
    unsigned char RemovePlot(void* plotResRef);
};

class CCCreature {
public:
    void ForScript_SetSoundSet(ECBase::ECString& s, int flag);
};

template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();

class GameModeExplore {
public:
    void BeginScriptTargeting(int a0, float a1, float a2, int a3, int a4, int a5, std::wstring a6);
};

class GameModeController {
public:
    char pad0[0x58];
    GameModeExplore** modes;
    int GetGameMode();
};

class WorldMap {
public:
    void ForScript_SetWorldMapPrimary(void* obj);
};

class CCItem {
public:
    void SetIndestructible(bool value);
};

class ArmyControl {
public:
    void ForScript_SetPlotActionsEnabled(bool enabled);
};

extern bool DAT_00B59409;
extern int DAT_00B5940C;

class EquipSlotKey {
public:
    int pad[6];
    EquipSlotKey(int* pair);
};


class Item {
public:
    int pad0;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
    char pad1[0x5d0 - 4 - sizeof(SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>)];
    Stub stub;
};

class ItemLocation {
public:
    Item* GetItemAt(EquipSlotKey* key);
};

class ObjBody {
public:
    char pad[0xbe0];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};

class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, int* out);
};

class CCCreatureStats {
public:
    int ForScript_GetBackgroundDefaultsIndex();
};
extern CClientExoApp* g_clientExoApp;

class CCArea {
public:
    ScriptArray::ObjectArray* GetTeam(int teamId, int teamType);
};




extern int g_invalidTeamId;

// From src/Scripting/0x00656590_ScriptCommand_GETLOCALSTRING.cpp
// FUNCTION: 0x00656590
int ScriptCommand::GETLOCALSTRING(int, int)
{
    unsigned keyStorage[sizeof(ScriptVariableKey) / sizeof(unsigned)];
    LocalString args;
    LocalString result;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(args.value()) == 0)
        return -639;
    GameObject* go = (GameObject*)g_clientExoApp->GetGameObjectById(obj);
    if (go != 0) {
        ScriptVariableTable* sb;
        if (go->type == 4) {
            int base = go->vf08();
            sb = (ScriptVariableTable*)(base + 0x260);
        } else if (go->type == 3) {
            int base = go->vf1C();
            sb = (ScriptVariableTable*)(base + 0x394);
        } else {
            if (go->vf18() == 0)
                goto done;
            int base = go->vf18();
            sb = (ScriptVariableTable*)(base + 0x2e0);
        }
        if (sb != 0) {
            reinterpret_cast<ScriptVariableKey*>(keyStorage)->ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), args.value(), 1);
            result.FUN_004C2AB0(sb->ForScript_GetLocalString((const ScriptVariableKey *)keyStorage));
        }
    }
done:
    if (g_pVirtualMachine->StackPushString(result.value()) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x00658470_ScriptCommand_GETEVENTLOCATION.cpp
// FUNCTION: 0x00658470
int ScriptCommand::GETEVENTLOCATION(int, int)
{
    CDataArrays* arr;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&arr) == 0)
        return -639;
    int idx;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    VectorStorage pos;

    int* vecs = arr->vectors;
    if (vecs != 0) {
        int count = vecs[1];
        if (count > idx)
            *(__m128*)&pos = *(__m128*)arr->GetVector(idx);
    }
    unsigned int id = arr->objectId;
    unsigned int objVal = 0;
    CCObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        objVal = obj->areaId;
    CScriptLocation* loc = new CScriptLocation();
    *reinterpret_cast<VectorStorage*>(&loc->position) = pos;
    loc->area = objVal;
    *reinterpret_cast<VectorStorage*>(&loc->orientation) = VectorStorage();
    if (g_pVirtualMachine->StackPushEngineStructure(1, loc) == 0)
        return -638;
    if (arr != 0)
        delete arr;
    reinterpret_cast<Stub*>(loc)->NoOp();
    operator delete(loc);
    return 0;
}

// From src/Scripting/0x0065B6F0_ScriptCommand_SETLOCATIONFACING.cpp
// FUNCTION: 0x0065B6F0
int ScriptCommand::SETLOCATIONFACING(int, int)
{
    EngineStructure* obj = 0;
    float angle;
    Vec4f v;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&angle) == 0)
        return -639;
    Vector3::FromAngle(&v.x, angle);
    v.y = (float)((double)v.y * -1.0);
    *(__m128*)&obj->loc = *(__m128*)&v;
    if (g_pVirtualMachine->StackPushEngineStructure(1, obj) == 0)
        return -638;
    if (obj != 0)
        delete obj;
    return 0;
}

// From src/Scripting/0x00661190_ScriptCommand_GETFOLLOWERAPPROVAL.cpp
// FUNCTION: 0x00661190
int ScriptCommand::GETFOLLOWERAPPROVAL(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    int result = 0;
    if (party != 0)
        result = party->ForScript_GetFollowerApproval(obj);
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : -638;
}

// From src/Scripting/0x00663760_ScriptCommand_BEGINTRAININGSTEP.cpp
// FUNCTION: 0x00663760
int ScriptCommand::BEGINTRAININGSTEP(int, int argc)
{
    int a;
    int b;
    int c;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    c = 0;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&c) == 0)
        return -639;
    if (g_clientExoApp != 0 && g_clientExoApp->GetModule() != 0 &&
        g_clientExoApp->GetModule()->field_0x498 != 0) {
        CCModule* m = g_clientExoApp->GetModule();
        m->field_0x498->ForScript_BeginTrainingStep(a, b, c);
    }
    return 0;
}

// From src/Scripting/0x00663FE0_ScriptCommand_REMOVEQUEST.cpp
// FUNCTION: 0x00663FE0
int ScriptCommand::REMOVEQUEST(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    Journal* j = g_clientExoApp->GetJournal();
    if (j != 0) {
        if (!j->IsInPlotGroups(&s))
            j->RemovePlot(&s);
    }
    return 0;
}

// From src/Scripting/0x00664350_ScriptCommand_SETSOUNDSET.cpp
// FUNCTION: 0x00664350
int ScriptCommand::SETSOUNDSET(int, int)
{
    int obj = -1;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_SetSoundSet(s, 1);
    return 0;
}

// From src/Scripting/0x00664840_ScriptCommand_REQUESTTARGET.cpp
// FUNCTION: 0x00664840
int ScriptCommand::REQUESTTARGET(int, int argc)
{
    int a0;
    float a1;
    float a2;
    int a3;
    int a5;
    if (g_pVirtualMachine->StackPopInteger(&a0) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&a1) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&a2) == 0)
        return -639;
    a3 = 0;
    if (g_pVirtualMachine->StackPopInteger(&a3) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&a5) == 0)
        return -639;
    std::wstring s;
    if (argc >= 5) {
        if (g_pVirtualMachine->StackPopString((ECBase::ECString *)&s) == 0)
            return -639;
    }
    int gm = g_clientExoApp->gameModeController->GetGameMode();
    if (gm == 0) {
        GameModeController* controller = g_clientExoApp->gameModeController;
        GameModeExplore* ex = controller->modes[0];
        ex->BeginScriptTargeting(a0, a1, a2, a3, selfId, a5, s);
    } else if (gm == 1) {
        GameModeExplore** modes = g_clientExoApp->gameModeController->modes;
        GameModeExplore* ex = modes[1];
        ex->BeginScriptTargeting(a0, a1, a2, a3, selfId, a5, s);
    }
    return 0;
}

// From src/Scripting/0x00664F50_ScriptCommand_SETWORLDMAPPRIMARY.cpp
// FUNCTION: 0x00664F50
int ScriptCommand::SETWORLDMAPPRIMARY(int, int)
{
    void* obj;
    if (g_pVirtualMachine->StackPopObject((int *)&obj) == 0)
        return -639;
    WorldMap* wm = g_clientExoApp->GetWorldMap();
    if (wm != 0)
        wm->ForScript_SetWorldMapPrimary(obj);
    return 0;
}

// From src/Scripting/0x00665510_ScriptCommand_SETITEMINDESTRUCTIBLE.cpp
// FUNCTION: 0x00665510
int ScriptCommand::SETITEMINDESTRUCTIBLE(int, int)
{
    int obj;
    int flag;
    // flag is an int slot read back as bool at the call
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCItem* item = (CCItem*)g_clientExoApp->GetItemById(obj);
    if (item != 0)
        item->SetIndestructible(flag);
    return 0;
}

// From src/Scripting/0x00665930_ScriptCommand_SETPLOTACTIONSENABLED.cpp
// FUNCTION: 0x00665930
int ScriptCommand::SETPLOTACTIONSENABLED(int, int)
{
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CCModule* module = g_clientExoApp->GetModule();
    if (module->armyControl != 0)
        module->armyControl->ForScript_SetPlotActionsEnabled(value != 0);
    return 0;
}

// From src/Scripting/0x00669C70_ScriptCommand_GETITEMINEQUIPSLOT.cpp
// FUNCTION: 0x00669C70
int ScriptCommand::GETITEMINEQUIPSLOT(int, int argc)
{
    struct { CGameObject* gameObj; int type; int slot; unsigned objId; int pair[2]; } v;
    v.gameObj = 0;
    if (g_pVirtualMachine->StackPopInteger(&v.type) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject((int *)&v.objId) == 0)
        return -639;
    int defaultSlot = -1;
    v.slot = defaultSlot;
    if (argc >= 3) {
        if (g_pVirtualMachine->StackPopInteger(&v.slot) == 0)
            return -639;
    }
    CGameObjectArray* objects = g_clientExoApp->objectArray;
    int result = DAT_00B5940C;
    bool ok = objects->GetGameObject(v.objId, (int*)&v.gameObj);
    if (ok != DAT_00B59409)
        goto end;
    {
        ObjBody* body = (ObjBody*)v.gameObj->GetCreature();
        if (body == 0)
            goto end;
        if (body->attr.Get() == 0)
            goto end;
        Item* item = 0;
        if (v.type == 0) {
            v.pair[0] = 0xd;
            v.pair[1] = defaultSlot;
            EquipSlotKey key1(v.pair);
            item = ((ItemLocation*)body->attr.Get())->GetItemAt(&key1);
        }
        if (item == 0) {
            v.pair[0] = v.type;
            v.pair[1] = v.slot;
            EquipSlotKey key2(v.pair);
            item = ((ItemLocation*)body->attr.Get())->GetItemAt(&key2);
            if (item == 0)
                goto end;
        }
        if (item->stub.GetByte_0xC() != 0)
            goto end;
        result = (int)item->attr.Get();
    }
end:
    return g_pVirtualMachine->StackPushObject(result) ? 0 : -638;
}

// From src/Scripting/0x0066C500_ScriptCommand_BACKGROUNDDEFAULTSINDEX.cpp
// FUNCTION: 0x0066C500
int ScriptCommand::BACKGROUNDDEFAULTSINDEX(int, int)
{
    int value = -1;
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    char* creature = (char*)g_clientExoApp->GetCreatureById(obj);
    if (creature != 0) {
        SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* attr = (SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(creature + 0x7c4);
        CCCreatureStats* stats = (CCCreatureStats*)attr->Get();
        if (stats != 0)
            value = stats->ForScript_GetBackgroundDefaultsIndex();
    }
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x0066E570_ScriptCommand_GETTEAM.cpp
// FUNCTION: 0x0066E570
int ScriptCommand::GETTEAM(int, int argc)
{
    int team = g_invalidTeamId;
    if (g_pVirtualMachine->StackPopInteger(&team) == 0)
        return -639;
    int teamType = 6;
    if (argc > 1) {
        if (g_pVirtualMachine->StackPopInteger(&teamType) == 0)
            return -639;
        double l = log((double)teamType);
        teamType = (int)(l / log(2.0)) + 1;
    }
    ScriptArray* param = 0;
    if (team != g_invalidTeamId) {
        CCModule* m = g_clientExoApp->GetModule();
        if (m) {
            CCArea* area = m->CurrentArea();
            if (area) {
                ScriptArray::ObjectArray* members = area->GetTeam(team, teamType);
                if (members)
                    param = new ScriptArray(members);
            }
        }
    }
    if (!param)
        param = new ScriptArray(ScriptArray::kObject);
    if (g_pVirtualMachine->StackPushArray(param) == 0)
        return -638;
    if (param)
        delete param;
    return 0;
}
