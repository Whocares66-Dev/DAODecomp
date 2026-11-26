#include "ScriptVariableTable.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "ScriptVariableKey.h"
#include "Stub.h"

class GameObject {
public:
    virtual int vf0();
    virtual int vf1();
    virtual int vf2();
    virtual int vf3();
    virtual int vf4();
    virtual int vf5();
    virtual int vf6();
    virtual int vf7();
    char pad[0x10];
    unsigned char type;
};



class CClientExoApp {
public:
    GameObject* GetGameObjectById(int id);
};
extern CClientExoApp* g_clientExoApp;

__declspec(align(16)) class Vector3 {
public:
    float x;
    float y;
    float z;
    float w;
    static void Normalized(Vector3* __restrict out, const Vector3* v);
    static float ToAngle(const Vector3& v);
};



struct EngineStructure {
    char pad[0x10];
    Vector3 pos;
};

struct AddInManager {
    int unk0;
    int first;
    int last;
};

struct OnlineFeatures {
    char pad0[0x6d1c];
    int* list;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    static EclipseGame* Stub_Get_Thunk();
    void* GetAddInManager();
    OnlineFeatures* GetOnlineFeatures();
};

// From src/Scripting/0x00656420_ScriptCommand_SETLOCALFLOAT.cpp
// FUNCTION: 0x00656420
int ScriptCommand::SETLOCALFLOAT(int, int)
{
    struct Locals { __declspec(align(4)) unsigned char key[sizeof(ScriptVariableKey)]; ECBase::ECString name; } locals;
    int objectId;
    float value;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0) {
        return -639;
    }
    if (g_pVirtualMachine->StackPopString(&locals.name) == 0) {
        return -639;
    }
    if (g_pVirtualMachine->StackPopFloat(&value) == 0) {
        return -639;
    }
    GameObject* obj = g_clientExoApp->GetGameObjectById(objectId);
    if (obj != 0) {
        ScriptVariableTable* backend;
        if (obj->type == 4) {
            int r = obj->vf2(); backend = (ScriptVariableTable*)(r + 0x260);
        } else if (obj->type == 3) {
            int r = obj->vf7(); backend = (ScriptVariableTable*)(r + 0x394);
        } else {
            if (obj->vf6() == 0) {
                return 0;
            }
            int r = obj->vf6(); backend = (ScriptVariableTable*)(r + 0x2e0);
        }
        if (backend != 0) {
            reinterpret_cast<ScriptVariableKey*>(locals.key)->ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), &locals.name, 1);
            backend->ForScript_SetLocalFloat((const ScriptVariableKey *)&locals.key, value, 0, true);
        }
    }
    return 0;
}

// From src/Scripting/0x0065B630_ScriptCommand_GETFACINGFROMLOCATION.cpp
// FUNCTION: 0x0065B630
int ScriptCommand::GETFACINGFROMLOCATION(int, int)
{
    EngineStructure* obj;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)(int*)&obj) == 0)
        return 0xfffffd81;
    Vector3 tmp;
    tmp.x = obj->pos.x;
    tmp.y = obj->pos.y;
    tmp.z = obj->pos.z;
    Vector3 n;
    Vector3::Normalized(&n, &tmp);
    n.y = n.y * -1.0;
    float angle = Vector3::ToAngle(n);
    if (g_pVirtualMachine->StackPushFloat(angle) == 0)
        return 0xfffffd82;
    if (obj != 0) {
        EngineStructure* p = obj;
        ((Stub*)p)->NoOp();
        ::operator delete(p);
    }
    return 0;
}

// From src/Scripting/0x0066D930_ScriptCommand_ISPRCAVAILABLE.cpp
// FUNCTION: 0x0066D930
int ScriptCommand::ISPRCAVAILABLE(int, int)
{
    int esi = 0;
    if (EclipseGame::Get() != 0) {
        if (EclipseGame::Stub_Get_Thunk() != 0) {
            EclipseGame* g = EclipseGame::Get();
            AddInManager* mgr = (AddInManager*)g->GetAddInManager();
            int addCount;
            if (mgr->first == 0)
                addCount = 0;
            else
                addCount = (mgr->last - mgr->first) / 0x2a4;
            bool addOk = addCount > 0;
            bool featOk = false;
            OnlineFeatures* f = EclipseGame::Stub_Get_Thunk()->GetOnlineFeatures();
            int* list = f->list;
            if (list != 0) {
                int n;
                if (((int*)list)[1] == 0)
                    n = 0;
                else
                    n = (((int*)list)[2] - ((int*)list)[1]) / 0x1d0;
                featOk = n > 0;
            }
            if (addOk || featOk)
                esi = 1;
            else
                esi = 0;
        }
    }
    int r = g_pVirtualMachine->StackPushInteger(esi);
    return r != 0 ? 0 : -638;
}
