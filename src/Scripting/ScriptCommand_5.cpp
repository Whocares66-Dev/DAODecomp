#include "ScriptCommand.h"
#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include <xmmintrin.h>
#include "EclipseGame.h"
#include "C2DASource.h"  // verified class header (tools/adopt.py)
#include "Stub.h"
#include "SmartData/Attribute.h"

struct __declspec(align(16)) Vector3 {
    float x;
    float y;
    float z;
    float w;
    static Vector3* Normalized(Vector3* out, const Vector3* in);
    static float ToAngle(const Vector3& v);
};

#undef GetObject



class CDataArrays {
public:
    virtual ~CDataArrays();
    int GetInteger(unsigned int index);
    float GetFloat(unsigned int index);
    int GetObject(unsigned int index);
    ECBase::ECString* GetString(unsigned int index);
};

class OnlineFeatures {
public:
    bool ForScript_IncrementAchievementCountByID(unsigned int index, int inc);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
    void* FindTableByName(void* name);
};

class CRulesData {
public:
    int unk0;
    GdaStore* gdaStore;
};

class CRules {
public:
    CRulesData CRules_data;
};

extern CRules* g_rules;
extern wchar_t DAT_00adee0c;

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

class GameObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual int vf6();
    int pad[0x41];
    Vec4 position;
};

class CClientExoApp {
public:
    GameObject* GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class EngineStructure {
public:
    virtual void vf00(int flags);
    int unk04[7];
    int field20;
};

class CScriptEvent {
public:
    virtual ~CScriptEvent();
    void ForScript_SetEventResource(unsigned int index, ECBase::ECString* value);
};

class CClientOptions {
public:
    int pad0[46];
    Stub unkB8;
};



extern CClientOptions* g_ClientOptions;

class PartyTacticsEntry {
public:
    char pad0[0x58];
};

class PartyTactics {
public:
    static PartyTacticsEntry* EntryOf(int id, int index);
};

// From src/Scripting/0x0064F310_ScriptCommand_VECTORTOANGLE.cpp
// FUNCTION: 0x0064F310
int ScriptCommand::VECTORTOANGLE(int, int)
{
    Vector3 v;
    Vector3 n;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector((float*)&v) == 0)
        return -639;
    Vector3* p = Vector3::Normalized(&n, &v);
    *(__m128*)&v = *(__m128*)p;
    float angle = Vector3::ToAngle(v);
    if (g_pVirtualMachine->StackPushFloat(angle) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x00651270_ScriptCommand_GetEffectValue.cpp
// FUNCTION: 0x00651270
int ScriptCommand::GetEffectValue(int id, int)
{
    CDataArrays* arr = 0;
    unsigned int idx;
    float f;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void **)(int*)&arr) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger((int*)&idx) == 0)
        return -639;
    if (id == 0x2ab) {
        int v = -1;
        if (arr)
            v = arr->GetInteger(idx);
        if (g_pVirtualMachine->StackPushInteger(v) == 0)
            return -638;
    } else if (id == 0x2ad) {
        f = -1.0f;
        if (arr)
            f = arr->GetFloat(idx);
        if (g_pVirtualMachine->StackPushFloat(f) == 0)
            return -638;
    } else if (id == 0x2af) {
        int v = -1;
        if (arr)
            v = arr->GetObject(idx);
        if (g_pVirtualMachine->StackPushObject(v) == 0)
            return -638;
    } else if (id == 0x2b1) {
        ECBase::ECString s;
        if (arr) {
            ECBase::ECString* p = arr->GetString(idx);
            s = *p;
        }
        if (g_pVirtualMachine->StackPushString(&s) == 0)
            return -638;
    }
    if (arr)
        delete arr;
    return 0;
}

// From src/Scripting/0x00651E20_ScriptCommand_INCREMENTACHIEVEMENTCOUNT.cpp
// FUNCTION: 0x00651E20
int ScriptCommand::INCREMENTACHIEVEMENTCOUNT(int, int)
{
    int a = 0;
    int r = -1;
    int b = 1;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    if (EclipseGame::Get() != 0) {
        r = EclipseGame::Get()->GetOnlineFeatures()->ForScript_IncrementAchievementCountByID(a, b);
    }
    if (g_pVirtualMachine->StackPushInteger(r) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x00654150_ScriptCommand_GETM2DARESOURCE.cpp
// FUNCTION: 0x00654150
int ScriptCommand::GETM2DARESOURCE(int, int argc)
{
    ECBase::ECString column;
    ECBase::ECString result;
    int tableId = -1;
    ECBase::ECString name;
    int row;
    if (g_pVirtualMachine->StackPopInteger(&tableId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&column) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&row) == 0)
        return -639;
    if (argc > 3) {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return -639;
    }
    C2DASource* table;
    if (tableId != -1)
        table = g_rules->CRules_data.gdaStore->FindTable(tableId);
    else
        { CRules* rules = g_rules; GdaStore* store = rules->CRules_data.gdaStore; table = (C2DASource*)store->FindTableByName(&name); }
    if (table != 0) {
        unsigned int hash = ((ECBase::ECString*)&column)->Trim(&DAT_00adee0c).ToLowerAscii().Crc32();
        table->GetStringByRowId(row, hash, &result);
    }
    if (g_pVirtualMachine->StackPushResource(&result) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x00655400_ScriptCommand_GETPOSITION.cpp
// FUNCTION: 0x00655400
int ScriptCommand::GETPOSITION(int, int)
{
    float idf;
    Vec4 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopObject((int*)&idf) == 0)
        return -639;
    GameObject* obj = g_clientExoApp->GetGameObjectById(*(int*)&idf);
    if (obj != 0) {
        if (obj->vf6() != 0) {
            obj = (GameObject*)obj->vf6();
            if (obj != 0) {
                if (obj->vf6() != 0) {
                    *(__m128*)&v = *(__m128*)&obj->position;
                }
            }
        }
    }
    return g_pVirtualMachine->StackPushVector((float *)&v) != 0 ? 0 : -638;
}

// From src/Scripting/0x006581B0_ScriptCommand_ISEVENTVALID.cpp
// FUNCTION: 0x006581B0
int ScriptCommand::ISEVENTVALID(int, int)
{
    EngineStructure* obj;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&obj) == 0)
        return -639;
    int r = 0;
    if (obj != 0 && obj->field20 != 0)
        r = 1;
    if (g_pVirtualMachine->StackPushInteger(r) == 0)
        return -638;
    if (obj != 0)
        obj->vf00(1);
    return 0;
}

// From src/Scripting/0x006591D0_ScriptCommand_SETEVENTRESOURCE.cpp
// FUNCTION: 0x006591D0
int ScriptCommand::SETEVENTRESOURCE(int, int)
{
    CScriptEvent* backend;
    int idx;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&backend) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopResource(&s) == 0)
        return -639;
    backend->ForScript_SetEventResource(idx, &s);
    if (g_pVirtualMachine->StackPushEngineStructure(0, backend) == 0)
        return -638;
    if (backend != 0)
    {
        delete backend;
        backend = 0;
    }
    return 0;
}

// From src/Scripting/0x0065E520_ScriptCommand_GETAUTOPAUSECOMBATSTATUS.cpp
// FUNCTION: 0x0065E520
int ScriptCommand::GETAUTOPAUSECOMBATSTATUS(int, int)
{
    unsigned char v = g_ClientOptions->unkB8.GetByte_0xC();
    int r = g_pVirtualMachine->StackPushInteger((int)v);
    return (r != 0) ? 0 : -638;
}

// From src/Scripting/0x0066ACC0_ScriptCommand_ISTACTICENABLED.cpp
// FUNCTION: 0x0066ACC0
int ScriptCommand::ISTACTICENABLED(int, int)
{
    int value = 0;
    int obj;
    int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    idx = idx - 1;
    PartyTacticsEntry* e = PartyTactics::EntryOf(obj, idx);
    if (e != 0) {
        value = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)e + 0xa8))->Get() != 0;
        value &= ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)e + 0x88))->Get() != 0;
        value &= ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)e + 0x68))->Get() != 0;
        value &= ((Stub*)((char*)e + 0x58))->GetByte_0xC();
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}
