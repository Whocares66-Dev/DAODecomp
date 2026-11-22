#include <windows.h>
#include "ScriptVariableKey.h"  // verified class header (tools/adopt.py)

// The verified declaration omits the existing default constructor entry point.
#pragma warning(disable: 4483)
extern "C" void __cdecl __identifier("??0wstring@std@@QAE@XZ")(void*);
typedef void (__thiscall *WideStringDefaultCtor)(void*);
class LocalLocationName {
public:
    __forceinline LocalLocationName() {
        reinterpret_cast<WideStringDefaultCtor>(&__identifier("??0wstring@std@@QAE@XZ"))(storage);
    }
    __forceinline ~LocalLocationName() { get()->~wstring(); }
    __forceinline std::wstring* get() { return reinterpret_cast<std::wstring*>(storage); }
    wchar_t storage[sizeof(std::wstring) / sizeof(wchar_t)];
};

class Stub {
public:
    void* GetDword_0x0();
    void NoOp();
};

class ScriptVariableTable {
public:
    void ForScript_SetLocalLocation(void* name, Stub* value, int create, bool flag);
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

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopString(std::wstring* out);
    int StackPopEngineStructure(int a, int* out);
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;
extern "C" void operator_delete(void* p);

class ScriptCommand {
public:
    int SETLOCALLOCATION(int, int);
    int unk0;
    int mode;
};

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
    if (g_pVirtualMachine->StackPopEngineStructure(1, (int*)&loc) == 0) {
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
            self->ForScript_SetLocalLocation(&key, loc, 0, true);
        }
    }
    Stub* p = loc;
    if (p != 0) {
        p->NoOp();
        operator_delete(p);
    }
    return 0;
}
