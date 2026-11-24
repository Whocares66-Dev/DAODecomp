#include "SmartData/Attribute.h"
#include <windows.h>
#include "ScriptVariableKey.h"  // verified class header (tools/adopt.py)
#include "CGameObject.h"  // verified class header (tools/adopt.py)

class ScriptVariableTable {
public:
    void ForScript_SetLocalString(void* name, ECBase::ECString* value, int create, bool flag);
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopString(ECBase::ECString* out);
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

#include "Stub.h"

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETLOCALSTRING(int, int);
};

__forceinline ScriptVariableTable* TableAt(int base, int offset) { return (ScriptVariableTable*)(base + offset); }

// The game exports the default constructor, which the shared header omits.
// On x86 this one-argument fastcall passes the object address in ECX.
extern "C" void __fastcall ConstructLocalString(ECBase::ECString*);
#pragma comment(linker, "/alternatename:@ConstructLocalString@4=??0wstring@std@@QAE@XZ")

class LocalString {
    __declspec(align(4)) wchar_t storage[sizeof(ECBase::ECString) / sizeof(wchar_t)];
public:
    __forceinline ECBase::ECString* get() { return reinterpret_cast<ECBase::ECString*>(storage); }
    __forceinline LocalString() { ConstructLocalString(get()); }
    __forceinline ~LocalString() { get()->~ECString(); }
};
// FUNCTION: 0x00656750
int ScriptCommand::SETLOCALSTRING(int, int)
{
    LocalString name;
    LocalString value;
    int id;
    struct { ScriptVariableNames* table; unsigned mode; } keyStorage;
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
            
            reinterpret_cast<ScriptVariableKey*>(&keyStorage)->ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), name.get(), 1);
            backend->ForScript_SetLocalString(&keyStorage, value.get(), 0, true);
        }
    }
    return 0;
}

