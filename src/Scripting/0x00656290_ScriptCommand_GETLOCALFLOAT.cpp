#include <windows.h>
// Supply the engine's default string constructor, absent from the shared
// declaration, without changing its verified data layout.
#define pad0 pad0; wstring()
#include "ScriptVariableKey.h"
#undef pad0

// The verified string declaration exposes only its copy constructor.
// Retain the engine's default-construction entry point for stack strings.
class DefaultWString {
    union { std::wstring* alignment; unsigned char storage[sizeof(std::wstring)]; } data;
public:
    __forceinline DefaultWString() { reinterpret_cast<std::wstring*>(this)->wstring::wstring(); }
    __forceinline ~DefaultWString() { reinterpret_cast<std::wstring*>(this)->~wstring(); }
    __forceinline std::wstring* Get() { return reinterpret_cast<std::wstring*>(this); }
};

namespace Stub {
void* GetDword_0x0();
}

class ScriptVariableTable {
public:
    float ForScript_GetLocalFloat(void* key);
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
    int StackPushFloat(float value);
    void* GetDword_0x0();
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETLOCALFLOAT(int, int);
};

// FUNCTION: 0x00656290
int ScriptCommand::GETLOCALFLOAT(int, int)
{
    union { ScriptVariableKey* alignment; unsigned char bytes[sizeof(ScriptVariableKey)]; } keyStorage;
    ScriptVariableKey& key = *reinterpret_cast<ScriptVariableKey*>(&keyStorage);
    float value;
    int objId;
    DefaultWString name;

    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(name.Get()) == 0)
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

    value = 0.0f;
    if (backend != 0) {
        key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), name.Get(), 1);
        value = backend->ForScript_GetLocalFloat(&key);
    }

    if (g_pVirtualMachine->StackPushFloat(value) == 0)
        return -638;
    return 0;
}
