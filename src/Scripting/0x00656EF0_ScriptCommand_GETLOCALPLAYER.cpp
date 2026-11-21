#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring(const wchar_t* s);
    wstring();
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopString(std::wstring* out);
    int StackPushEngineStructure(int a, int b);
};

extern CVirtualMachine* g_pVirtualMachine;

class CGameObject;
class CClientExoApp {
public:
    CGameObject* GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptVariableTable;
class CCArea; class CCModule; class CCObject;
class CGameObject {
public:
    __forceinline ScriptVariableTable* GetVariableTable();
    virtual ~CGameObject();
    virtual void SetId(int unique);
    virtual CCArea* vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual CCObject* vf18();
    virtual CCModule* vf1C();
    int pad0[4];
    unsigned char objectType;
};

class Stub {
public:
    void* GetDword_0x0();
};

class ScriptVariableKey {
public:
    int pad[2];
    void* ScriptVariableKey_wstring(void* table, std::wstring* name, int mode);
};

class ScriptVariableTable {
public:
    unsigned int ForScript_GetLocalPlayer(const void* key);
};

class ScriptCommand {
public:
    int GETLOCALPLAYER(int, int);
    int unk0;
    int mode;
};

__forceinline ScriptVariableTable* TableAt(int base, int offset) { return (ScriptVariableTable*)(base + offset); }
__forceinline ScriptVariableTable* CGameObject::GetVariableTable() {
    ScriptVariableTable* backend = 0;
    if (objectType == 4) backend = TableAt((int)vf08(), 0x260);
    else if (objectType == 3) backend = TableAt((int)vf1C(), 0x394);
    else if (vf18()) backend = TableAt((int)vf18(), 0x2e0);
    return backend;
}

// FUNCTION: 0x00656EF0
int ScriptCommand::GETLOCALPLAYER(int, int)
{
    int id;
    ScriptVariableKey key;
    std::wstring name;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    ScriptVariableTable* backend = 0;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetGameObjectById(id);
    if (obj) backend = obj->GetVariableTable();
    unsigned int result = 0xffffffff;
    if (backend != 0) {
        key.ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), &name, 1);
        result = backend->ForScript_GetLocalPlayer(&key);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(5, result) == 0)
        return -638;
    return 0;
}

