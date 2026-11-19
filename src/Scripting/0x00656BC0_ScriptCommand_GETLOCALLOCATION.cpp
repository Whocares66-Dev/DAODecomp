#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class Stub {
public:
    void* GetDword_0x0();
    void NoOp();
};

class ScriptVariableKey {
public:
    int pad[2];
    void* ScriptVariableKey_wstring(void* table, std::wstring* name_wstring, int mode);
};

class ScriptVariableTable {
public:
    Stub* ForScript_GetLocalLocation(ScriptVariableKey* key);
};

class GameObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6();
    virtual void* vf7();
    int pad0[4];
    unsigned char type;
};

class CClientExoApp {
public:
    GameObject* GetGameObjectById(int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopString(std::wstring* out);
    int StackPushEngineStructure(int a, int b);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

void operator_delete(void* p);

class ScriptCommand {
public:
    int GETLOCALLOCATION(int, int);
};

// FUNCTION: 0x00656BC0
int ScriptCommand::GETLOCALLOCATION(int, int)
{
    std::wstring name;
    Stub* found = 0;
    int objId;
    ScriptVariableKey key;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    GameObject* obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0) {
        ScriptVariableTable* table = 0;
        int base;
        if (obj->type == 4) {
            base = (int)obj->vf2();
            table = (ScriptVariableTable*)(base + 0x260);
        }
        else if (obj->type == 3) {
            base = (int)obj->vf7();
            table = (ScriptVariableTable*)(base + 0x394);
        }
        else if (obj->vf6() != 0) {
            base = (int)obj->vf6();
            table = (ScriptVariableTable*)(base + 0x2e0);
        }
        if (table != 0) {
            key.ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), &name, 1);
            found = table->ForScript_GetLocalLocation(&key);
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(1, (int)found) == 0)
        return -638;
    if (found != 0) {
        found->NoOp();
        operator_delete(found);
    }
    return 0;
}
