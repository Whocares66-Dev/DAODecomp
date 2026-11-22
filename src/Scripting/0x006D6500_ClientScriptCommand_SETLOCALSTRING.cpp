#include <windows.h>

namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    wstring(const char* s);
    ~wstring();
};
}

class ScriptVariableKey {
public:
    int pad[2];
    void* ScriptVariableKey_wstring(void* table, std::wstring* name_wstring, int mode);
};

class ScriptVariableTable {
public:
    void ForScript_SetLocalInt(void* key, int value, int create, bool flag);
    void ForScript_SetLocalFloat(void* key, float value, int create, bool flag);
    void ForScript_SetLocalString(void* name, std::wstring* value, int create, bool flag);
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
    int StackPopString(std::wstring* out);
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
    std::wstring name;
    float f = 0.0f;
    int intVal = 0;
    int objId;
    std::wstring value("");

    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString(&name) == 0)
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
        if (g_VirtualMachine->StackPopString(&value) == 0)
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
            ScriptVariableKey key;
            key.ScriptVariableKey_wstring(((Stub*)g_VirtualMachine)->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalInt(&key, intVal, 1, true);
        }
    }
    else if (commandId == 0x5c) {
        if (backend != 0) {
            ScriptVariableKey key;
            key.ScriptVariableKey_wstring(((Stub*)g_VirtualMachine)->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalFloat(&key, f, 1, true);
        }
    }
    else if (backend != 0) {
        ScriptVariableKey key;
        key.ScriptVariableKey_wstring(((Stub*)g_VirtualMachine)->GetDword_0x0(), &name, 1);
        backend->ForScript_SetLocalString(&key, &value, 1, true);
    }
    return 0;
}


