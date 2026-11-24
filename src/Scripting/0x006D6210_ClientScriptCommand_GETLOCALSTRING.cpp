#include <windows.h>
// Supply out-of-line string members omitted by the verified facade; layout is unchanged.
#define pad0 pad0; wstring(); wstring(const char*); wstring& operator=(const wstring&)
// Permit uninitialized keys before their explicit wstring initialization.
#define ScriptVariableKey(...) ScriptVariableKey(__VA_ARGS__); __forceinline ScriptVariableKey() {}
#include "ScriptVariableKey.h"
#undef ScriptVariableKey
struct LocalString {
    char storage[28];
    __forceinline LocalString() { ((ECBase::ECString*)storage)->ECBase::ECString::ECString(); }
    __forceinline LocalString(const char* s) { ((ECBase::ECString*)storage)->ECBase::ECString::ECString(s); }
    __forceinline ~LocalString() { ((ECBase::ECString*)storage)->~ECString(); }
    __forceinline ECBase::ECString* operator&() { return (ECBase::ECString*)storage; }
    __forceinline LocalString& operator=(const ECBase::ECString& other) { *(ECBase::ECString*)storage = other; return *this; }
};
class ScriptVariableTable {
public:
    int ForScript_GetLocalInt(const void* key);
    float ForScript_GetLocalFloat(const void* key);
    ECBase::ECString ForScript_GetLocalString(const void* key);
};
class GameObject {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual char* vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual char* vslot18();
    virtual char* vslot1C();
    int unk04[4];
    unsigned char type;
};
class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};
class CVirtualMachine {
public:
    void* GetDword_0x0();
    int StackPopObject(int* out);
    int StackPopString(ECBase::ECString* s);
    int StackPushInteger(int value);
    int StackPushFloat(float value);
    int StackPushString(ECBase::ECString* s);
};
extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;
class ClientScriptCommand {
public:
    int GETLOCALSTRING(int commandId, int argumentCount);
};

// FUNCTION: 0x006D6210
int ClientScriptCommand::GETLOCALSTRING(int commandId, int argumentCount)
{
    struct { union { float fval; int keyStorage[2]; }; int objectId; } locals;
    LocalString name;
    int ival = 0;
    locals.fval = 0.0f;
    LocalString result("");
    if (!g_VirtualMachine->StackPopObject(&locals.objectId)) return -0x27f;
    if (!g_VirtualMachine->StackPopString(&name)) return -0x27f;
    ScriptVariableTable* backend = 0;
    GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(locals.objectId);
    if (obj != 0) {
        if (obj->type == 4) { char* p = obj->vslot08(); backend = (ScriptVariableTable*)(p + 0x260); }
        else if (obj->type == 3) { char* p = obj->vslot1C(); backend = (ScriptVariableTable*)(p + 0x394); }
        else if (obj->vslot18() != 0) { char* p = obj->vslot18(); backend = (ScriptVariableTable*)(p + 0x2e0); }
    }
    if (commandId == 0x59) {
        if (backend != 0) {
            ScriptVariableKey& key = *(ScriptVariableKey*)locals.keyStorage;
            key.ScriptVariableKey_wstring(g_VirtualMachine->GetDword_0x0(), &name, 1);
            ival = backend->ForScript_GetLocalInt(&key);
        }
        if (g_VirtualMachine->StackPushInteger(ival) == 0) return -0x27e;
    } else if (commandId == 0x5b) {
        if (backend != 0) {
            ScriptVariableKey& key = *(ScriptVariableKey*)locals.keyStorage;
            key.ScriptVariableKey_wstring(g_VirtualMachine->GetDword_0x0(), &name, 1);
            locals.fval = backend->ForScript_GetLocalFloat(&key);
        }
        if (g_VirtualMachine->StackPushFloat(locals.fval) == 0) return -0x27e;
    } else {
        if (backend != 0) {
            ScriptVariableKey& key = *(ScriptVariableKey*)locals.keyStorage;
            key.ScriptVariableKey_wstring(g_VirtualMachine->GetDword_0x0(), &name, 1);
            result = backend->ForScript_GetLocalString(&key);
        }
        if (g_VirtualMachine->StackPushString(&result) == 0) return -0x27e;
    }
    return 0;
}
