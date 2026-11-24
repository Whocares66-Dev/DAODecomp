#include <windows.h>
// Supply the two out-of-line string constructors used here, which the
// verified header omits, without changing its data members or layout.
#define pad0 pad0; wstring(); wstring(const char*)
#include "ScriptVariableKey.h"

// Retain the original character-buffer stack protection with the real type.
class LocalString : public ECBase::ECString {
    char stackProtection[0];
public:
    __forceinline LocalString() : ECBase::ECString() {}
    __forceinline LocalString(const char* text) : ECBase::ECString(text) {}
    __forceinline ECBase::ECString& get() { return *this; }
};

class ScriptVariableTable {
public:
    void ForScript_SetLocalInt(void* key, int value, int create, bool flag);
    void ForScript_SetLocalFloat(void* key, float value, int create, bool flag);
    void ForScript_SetLocalString(void* name, ECBase::ECString* value, int create, bool flag);
};

class Stub { public: void* GetDword_0x0(); };

class GameObject {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual int vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual int vslot18();
    virtual int vslot1C();
    int pad[4];
    unsigned char type;
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPopInteger(int* out);
    int StackPopFloat(float* out);
    int StackPopString(ECBase::ECString* out);
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28();
    virtual void vslot2C();
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void unk3C(int value);
    int SETLOCALSTRING(int commandId, int argumentCount);
};

__forceinline ScriptVariableTable* TableAt(int base, int offset) { return (ScriptVariableTable*)(base + offset); }

// FUNCTION: 0x006D6500
int ClientScriptCommand::SETLOCALSTRING(int commandId, int argumentCount)
{
    LocalString name;
    float f = 0.0f;
    int intVal = 0;
    int objId;
    LocalString value("");

    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString(&name.get()) == 0)
        return -0x27f;
    if (commandId == 0x5a) {
        if (g_VirtualMachine->StackPopInteger(&intVal) == 0)
            return -0x27f;
    }
    else if (commandId == 0x5c) {
        if (g_VirtualMachine->StackPopFloat(&f) == 0)
            return -0x27f;
    }
    else {
        if (g_VirtualMachine->StackPopString(&value.get()) == 0)
            return -0x27f;
    }

    ScriptVariableTable* backend = 0;
    GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0) {
        if (obj->type == 4) {
            backend = TableAt(obj->vslot08(), 0x260);
        }
        else if (obj->type == 3) {
            backend = TableAt(obj->vslot1C(), 0x394);
        }
        else if (obj->vslot18() != 0) {
            backend = TableAt(obj->vslot18(), 0x2e0);
        }
    }

    if (commandId == 0x5a) {
        if (backend != 0) {
            unsigned keyStorage[sizeof(ScriptVariableKey) / sizeof(unsigned)];
            ScriptVariableKey& key = *reinterpret_cast<ScriptVariableKey*>(keyStorage);
            key.ScriptVariableKey_wstring(((Stub*)g_VirtualMachine)->GetDword_0x0(), &name.get(), 1);
            backend->ForScript_SetLocalInt(&key, intVal, 1, true);
        }
    }
    else if (commandId == 0x5c) {
        if (backend != 0) {
            unsigned keyStorage[sizeof(ScriptVariableKey) / sizeof(unsigned)];
            ScriptVariableKey& key = *reinterpret_cast<ScriptVariableKey*>(keyStorage);
            key.ScriptVariableKey_wstring(((Stub*)g_VirtualMachine)->GetDword_0x0(), &name.get(), 1);
            backend->ForScript_SetLocalFloat(&key, f, 1, true);
        }
    }
    else if (backend != 0) {
        unsigned keyStorage[sizeof(ScriptVariableKey) / sizeof(unsigned)];
            ScriptVariableKey& key = *reinterpret_cast<ScriptVariableKey*>(keyStorage);
        key.ScriptVariableKey_wstring(((Stub*)g_VirtualMachine)->GetDword_0x0(), &name.get(), 1);
        backend->ForScript_SetLocalString(&key, &value.get(), 1, true);
    }
    return 0;
}


