#include <windows.h>
// Supply the default constructors omitted by the verified declaration.
// These add no members and preserve the header layouts.
#define pad0 pad0; wstring()
#define ScriptVariableKey(...) ScriptVariableKey(__VA_ARGS__); __forceinline ScriptVariableKey() {}
#include "ScriptVariableKey.h"
#undef ScriptVariableKey
#undef pad0

// Preserve the original stack buffer protection while using the header's string.
__forceinline void* operator new(size_t, wchar_t* storage) throw() { return storage; }
class LocalString {
    wchar_t storage[sizeof(std::wstring) / sizeof(wchar_t)];
public:
    __forceinline LocalString() { new (storage) std::wstring; }
    __forceinline ~LocalString() { ((std::wstring*)storage)->~wstring(); }
    __forceinline std::wstring* get() { return (std::wstring*)storage; }
};

namespace Stub {
void* GetDword_0x0();
}

class ScriptVariableTable {
public:
    int ForScript_GetLocalInt(void* key);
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
    char pad0[0x10];
    unsigned char type;
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopString(std::wstring* out);
    int StackPushInteger(int value);
    void* GetDword_0x0();
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETLOCALINT(int, int);
};

// FUNCTION: 0x00655FA0
int ScriptCommand::GETLOCALINT(int, int)
{
    ScriptVariableKey key;
    int objId;
    LocalString name;

    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(name.get()) == 0)
        return -639;

    ScriptVariableTable* backend = 0;
    GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0) {
        if (obj->type == 4) {
            int base = obj->vf2();
            backend = (ScriptVariableTable*)(base + 0x260);
        } else if (obj->type == 3) {
            int base = obj->vf7();
            backend = (ScriptVariableTable*)(base + 0x394);
        } else {
            if (obj->vf6() != 0) {
                int base = obj->vf6();
                backend = (ScriptVariableTable*)(base + 0x2e0);
            }
        }
    }

    int value = 0;
    if (backend != 0) {
        key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), name.get(), 1);
        value = backend->ForScript_GetLocalInt(&key);
    }

    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    return 0;
}
