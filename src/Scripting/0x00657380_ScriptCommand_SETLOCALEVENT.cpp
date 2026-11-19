#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class ScriptVariableKey {
public:
    int pad[2];
    void* ScriptVariableKey_wstring(void* table, std::wstring* name_wstring, int mode);
};

class CScriptEvent;

class ScriptVariableTable {
public:
    void ForScript_SetLocalEvent(void* name, const CScriptEvent* value, int create, bool flag);
};

class EngineStructure {
public:
    virtual void vf0(int flags);
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopString(std::wstring* out);
    int StackPopEngineStructure(int a, EngineStructure** out);
};

extern CVirtualMachine* g_pVirtualMachine;

class Stub {
public:
    void* GetDword_0x0();
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class CGameObject {
public:
    virtual void vf0();
    virtual void vf4();
    virtual int vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual int vf18();
    virtual int vf1C();
    int pad[4];
    char type;
};

class ScriptCommand {
public:
    int SETLOCALEVENT(int, int);
};

// FUNCTION: 0x00657380
int ScriptCommand::SETLOCALEVENT(int, int)
{
    std::wstring name;
    int objId;
    EngineStructure* st;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(0, &st) == 0)
        return -639;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0) {
        ScriptVariableTable* backend;
        if (obj->type == 4) {
            int base = obj->vf8();
            backend = (ScriptVariableTable*)(base + 0x260);
        } else if (obj->type == 3) {
            int base = obj->vf1C();
            backend = (ScriptVariableTable*)(base + 0x394);
        } else {
            if (obj->vf18() == 0) {
                backend = 0;
            } else {
                int base = obj->vf18();
                backend = (ScriptVariableTable*)(base + 0x2e0);
            }
        }
        if (backend != 0) {
            ScriptVariableKey key;
            key.ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalEvent(&key, (const CScriptEvent*)st, 0, true);
        }
    }
    if (st != 0) {
        st->vf0(1);
    }
    return 0;
}
