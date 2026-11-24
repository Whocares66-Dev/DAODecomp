#include <windows.h>
// Supply the default constructor and assignment omitted by the verified string facade.
#define pad0 pad0; wstring(); wstring& operator=(const wstring& other)
#include "ScriptVariableKey.h"  // verified class header (tools/adopt.py)


struct LocalString : ECBase::ECString {
    using ECBase::ECString::operator=;
    wchar_t gs[0];
};

class Stub {
public:
    static void* GetDword_0x0();
};

class ScriptVariableTable {
public:
    ECBase::ECString* ForScript_GetLocalResource(ECBase::ECString* output, ScriptVariableKey* key);
};

struct ResourceLifetime {
    unsigned storage[sizeof(ECBase::ECString) / sizeof(unsigned)];
    ResourceLifetime(ScriptVariableTable* table, ScriptVariableKey* key, ECBase::ECString*& value) {
        value = table->ForScript_GetLocalResource(reinterpret_cast<ECBase::ECString*>(storage), key);
    }
    ~ResourceLifetime() { reinterpret_cast<ECBase::ECString*>(storage)->~ECString(); }
};

class GameObject {
public:
    virtual void vf0();
    virtual void vf4();
    virtual int vf8();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual int vf18();
    virtual int vf1C();
    int pad[4];
    unsigned char type;
};

class CVirtualMachine {
public:
    void* GetDword_0x0();
    int StackPopObject(int* value);
    int StackPopString(ECBase::ECString* value);
    int StackPushResource(ECBase::ECString* value);
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETLOCALRESOURCE(int, int);
};

#pragma strict_gs_check(on)
// FUNCTION: 0x00657980
int ScriptCommand::GETLOCALRESOURCE(int, int)
{
    int id;
    unsigned int keyStorage[2];
    ScriptVariableKey& key = *(ScriptVariableKey*)keyStorage;
    LocalString name;
    LocalString result;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(id);
    ScriptVariableTable* sb;
    if (obj == 0) {
        sb = 0;
    } else if (obj->type == 4) {
        int base = obj->vf8();
        sb = (ScriptVariableTable*)(base + 0x260);
    } else if (obj->type == 3) {
        int base = obj->vf1C();
        sb = (ScriptVariableTable*)(base + 0x394);
    } else if (obj->vf18() == 0) {
        sb = 0;
    } else {
        int base = obj->vf18();
        sb = (ScriptVariableTable*)(base + 0x2e0);
    }
    if (sb) {
        key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
        ECBase::ECString* value;
        ResourceLifetime lifetime(sb, &key, value);
        result = *value;
    }
    if (g_pVirtualMachine->StackPushResource(&result) == 0)
        return -638;
    return 0;
}

