#include "ScriptVariableTable.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "ScriptVariableKey.h"  // verified class header (tools/adopt.py)
#include "Stub.h"
#include "CClientExoApp.h"
#include "ECBase/ECString.h"
#include <xmmintrin.h>
#include "CCModule.h"
#include "SmartData/Attribute.h"

// The verified declaration omits the existing default constructor entry point.
#pragma warning(disable: 4483)
extern "C" void __cdecl __identifier("??0wstring@std@@QAE@XZ")(void*);
typedef void (__thiscall *WideStringDefaultCtor)(void*);
class LocalLocationName {
public:
    __forceinline LocalLocationName() {
        reinterpret_cast<WideStringDefaultCtor>(&__identifier("??0wstring@std@@QAE@XZ"))(storage);
    }
    __forceinline ~LocalLocationName() { get()->~ECString(); }
    __forceinline ECBase::ECString* get() { return reinterpret_cast<ECBase::ECString*>(storage); }
    wchar_t storage[sizeof(ECBase::ECString) / sizeof(wchar_t)];
};




class GameObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual int vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual int vf6();
    virtual int vf7();
    int pad0[4];
    char type;
};

#undef GetObject  // windows.h maps GetObject to GetObjectA (GDI); the game's method is GetObject



class CDataArrays {
public:
    int GetInteger(unsigned int index);
    int GetObject(unsigned int index);
    float* GetVector(unsigned int index);
};

class CCObject {
public:
    int GetCurrentCommand();
};

class CCCreature {
public:
    int* GetCastRecord();
};



struct CCommandRec {
    int unk0;
    CDataArrays* data;
};

__declspec(align(16)) struct Vec4Out {
    float x;
    float y;
    float z;
    float w;
};

class CCParty {
public:
    char pad0[0xc4];
    int unkC4;
};

class WorldMap {
public:
    void StartTravelling(ECBase::ECString* area, ECBase::ECString* waypoint, void* startPin);
};

class ArmyControl {
public:
    unsigned int ForScript_GetPlotActionState(unsigned int id);
};

class CCItem {
public:
    char pad0[0x5f0];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> stackSize;
    bool IsStackable();
    int GetMaxStackSize();
};


extern CClientExoApp* g_clientExoApp;

// From src/Scripting/0x00656D60_ScriptCommand_SETLOCALLOCATION.cpp
// FUNCTION: 0x00656D60
int ScriptCommand::SETLOCALLOCATION(int, int)
{
    LocalLocationName name;
    unsigned keyStorage[sizeof(ScriptVariableKey) / sizeof(unsigned)];
    ScriptVariableKey& key = *reinterpret_cast<ScriptVariableKey*>(keyStorage);
    int id;
    Stub* loc;
    if (g_pVirtualMachine->StackPopObject(&id) == 0) {
        return -639;
    }
    if (g_pVirtualMachine->StackPopString(name.get()) == 0) {
        return -639;
    }
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)(int*)&loc) == 0) {
        return -639;
    }
    GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(id);
    ScriptVariableTable* self = 0;
    if (obj != 0) {
        if (obj->type == 4) {
            int base = obj->vf2();
            self = (ScriptVariableTable*)(base + 0x260);
        } else if (obj->type == 3) {
            int base = obj->vf7();
            self = (ScriptVariableTable*)(base + 0x394);
        } else {
            if (obj->vf6() != 0) {
                int base = obj->vf6();
                self = (ScriptVariableTable*)(base + 0x2e0);
            }
        }

        if (self != 0) {
            key.ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), name.get(), 1);
            self->ForScript_SetLocalLocation(&key, (CScriptLocation *)loc, 0, true);
        }
    }
    Stub* p = loc;
    if (p != 0) {
        p->NoOp();
        ::operator delete(p);
    }
    return 0;
}

// From src/Scripting/0x0065E050_ScriptCommand_SETABILITYRESULT.cpp
// FUNCTION: 0x0065E050
int ScriptCommand::SETABILITYRESULT(int, int argc)
{
    int objId = -1;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int a = -1;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    int b = 0;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    CCObject* obj = (CCObject*)g_clientExoApp->GetCreatureById(objId);
    if (obj == 0)
        return 1;
    CCommandRec* cmd = (CCommandRec*)obj->GetCurrentCommand();
    if (cmd == 0)
        return 1;
    {
        {
            int v0 = cmd->data->GetInteger(0);
            int o1 = cmd->data->GetObject(1);
            int o0 = cmd->data->GetObject(0);
            float* vec = cmd->data->GetVector(0);
            Vec4Out tmp;
            tmp.x = vec[0];
            tmp.y = vec[1];
            tmp.z = vec[2];
            int* p = ((CCCreature*)obj)->GetCastRecord();
            if (p != 0)
            {
                p[1] = o0;
                p[0] = v0;
                p[2] = a;
                *(__m128*)(p + 4) = *(__m128*)&tmp;
                p[0xf] = o1;
                p[0x10] = b;
            }
            return 0;
        }
    }
}

// From src/Scripting/0x00662F00_ScriptCommand_GETMAXLEVEL.cpp
// FUNCTION: 0x00662F00
int ScriptCommand::GETMAXLEVEL(int, int)
{
    int level = 0;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0)
        level = party->unkC4;
    int r = g_pVirtualMachine->StackPushInteger(level);
    return (r != 0) ? 0 : -639;
}

// From src/Scripting/0x00665060_ScriptCommand_WORLDMAPSTARTTRAVELLING.cpp
// FUNCTION: 0x00665060
int ScriptCommand::WORLDMAPSTARTTRAVELLING(int, int argc)
{
    ECBase::ECString a;
    ECBase::ECString b;
    int obj;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&b) == 0)
        return -639;
    obj = -1;
    if (argc > 2 && g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    void* startPin = g_clientExoApp->GetMapLocationById(obj);
    WorldMap* map = g_clientExoApp->GetWorldMap();
    if (map != 0)
        map->StartTravelling(&a, &b, startPin);
    return 0;
}

// From src/Scripting/0x006659E0_ScriptCommand_GETPLOTACTIONSTATE.cpp
// FUNCTION: 0x006659E0
int ScriptCommand::GETPLOTACTIONSTATE(int, int)
{
    unsigned int id;
    unsigned int result = 0;
    if (g_pVirtualMachine->StackPopInteger((int*)&id) == 0)
        return -639;
    CCModule* module = g_clientExoApp->GetModule();
    if (module->armyControl != 0)
        result = module->armyControl->ForScript_GetPlotActionState(id);
    return g_pVirtualMachine->StackPushInteger(result) ? 0 : -638;
}

// From src/Scripting/0x0066A810_ScriptCommand_GetItemStackSizes.cpp
// FUNCTION: 0x0066A810
int ScriptCommand::GetItemStackSizes(int command, int)
{
    int value = 0;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCItem* item = g_clientExoApp->GetItemById(id);
    if (item != 0) {
        if (item->IsStackable()) {
            if (command == 299)
                value = item->GetMaxStackSize();
            else
                value = item->stackSize.Get();
        } else {
            value = 1;
        }
    }
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return -638;
}
