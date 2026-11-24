#include <windows.h>
#include "ScriptVariableKey.h"  // verified class header (tools/adopt.py)

// The verified header omits the default-construction entry.
struct LocalName {
    wchar_t storage[sizeof(ECBase::ECString) / sizeof(wchar_t)];
    void FUN_004C0D90();
    __forceinline LocalName() { FUN_004C0D90(); }
    __forceinline ~LocalName() { value().~ECString(); }
    __forceinline ECBase::ECString& value() { return *reinterpret_cast<ECBase::ECString*>(storage); }
};

class ScriptVariableTable {
public:
    void ForScript_SetLocalInt(const void* key, int value, int create, bool flag);
};

class Stub {
public:
    void* GetDword_0x0();
};

class GameObject {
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

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopString(ECBase::ECString* out);
    int StackPopInteger(int* out);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETLOCALINT(int, int);
};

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
