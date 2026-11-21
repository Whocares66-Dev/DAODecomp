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

class ScriptVariableTable {
public:
    void ForScript_SetLocalString(void* name, std::wstring* value, int create, bool flag);
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopString(std::wstring* out);
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

class CGameObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual int vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual int vf6();
    virtual int vf7();
    int pad[4];
    unsigned char type;
};

class Stub { public: void* GetDword_0x0(); };

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETLOCALSTRING(int, int);
};

__forceinline ScriptVariableTable* TableAt(int base, int offset) { return (ScriptVariableTable*)(base + offset); }

// FUNCTION: 0x00656750
int ScriptCommand::SETLOCALSTRING(int, int)
{
    std::wstring name;
    std::wstring value;
    int id;
    ScriptVariableKey key;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&value) == 0)
        return -639;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetGameObjectById(id);
    if (obj != 0) {
        ScriptVariableTable* backend;
        if (obj->type == 4) {
            backend = TableAt(obj->vf2(), 0x260);
        } else if (obj->type == 3) {
            backend = TableAt(obj->vf7(), 0x394);
        } else {
            if (obj->vf6() == 0)
                return 0;
            backend = TableAt(obj->vf6(), 0x2e0);
        }
        if (backend != 0) {
            
            key.ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalString(&key, &value, 0, true);
        }
    }
    return 0;
}

