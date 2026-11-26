#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "ScriptVariableKey.h"
#include "Stub.h"
#include "ECBase/ECString.h"
#include <xmmintrin.h>

class ScriptVariableTable {
public:
    Stub* ForScript_GetLocalLocation(ScriptVariableKey* key);
};

class GameObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6();
    virtual void* vf7();
    int pad0[4];
    unsigned char type;
};

class CClientExoApp {
public:
    GameObject* GetGameObjectById(int id);
};
extern CClientExoApp* g_clientExoApp;

__declspec(align(16)) struct Vector3 {
    float x, y, z, w;
    static Vector3* Normalized(Vector3* out, const Vector3* v);
};

struct EngineStructure {
    char pad0[0x10];
    __m128 orient;
    void NoOp();
};

// From src/Scripting/0x00656BC0_ScriptCommand_GETLOCALLOCATION.cpp
// FUNCTION: 0x00656BC0
int ScriptCommand::GETLOCALLOCATION(int, int)
{
    ECBase::ECString name;
    Stub* found = 0;
    int objId;
    unsigned int keyStorage[2];
    ScriptVariableKey& key = *(ScriptVariableKey*)keyStorage;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    GameObject* obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0) {
        ScriptVariableTable* table = 0;
        int base;
        if (obj->type == 4) {
            base = (int)obj->vf2();
            table = (ScriptVariableTable*)(base + 0x260);
        }
        else if (obj->type == 3) {
            base = (int)obj->vf7();
            table = (ScriptVariableTable*)(base + 0x394);
        }
        else if (obj->vf6() != 0) {
            base = (int)obj->vf6();
            table = (ScriptVariableTable*)(base + 0x2e0);
        }
        if (table != 0) {
            key.ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), &name, 1);
            found = table->ForScript_GetLocalLocation(&key);
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(1, (void *)(int)found) == 0)
        return -638;
    if (found != 0) {
        found->NoOp();
        ::operator delete(found);
    }
    return 0;
}

// From src/Scripting/0x0065B860_ScriptCommand_SETLOCATIONORIENTATION.cpp
// FUNCTION: 0x0065B860
int ScriptCommand::SETLOCATIONORIENTATION(int, int)
{
    Vector3 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    EngineStructure* obj = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopVector((float *)&v) == 0)
        return -639;
    Vector3 n;
    *(__m128*)&v = *(__m128*)Vector3::Normalized(&n, &v);
    obj->orient = *(__m128*)&v;
    if (g_pVirtualMachine->StackPushEngineStructure(1, obj) == 0)
        return -638;
    if (obj != 0) {
        EngineStructure* p = obj;
        p->NoOp();
        ::operator delete(p);
    }
    return 0;
}
