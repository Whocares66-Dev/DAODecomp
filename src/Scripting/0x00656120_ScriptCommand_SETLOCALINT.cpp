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
    void* ScriptVariableKey_wstring(void* table, std::wstring* name, int mode);
};

class ScriptVariableTable {
public:
    void ForScript_SetLocalInt(const void* key, int value, int create, bool flag);
};

class Stub {
public:
    void* GetDword_0x0();
};

class GameObject {
public:
    virtual char* v0();
    virtual char* v1();
    virtual char* v2();
    virtual char* v3();
    virtual char* v4();
    virtual char* v5();
    virtual char* v6();
    virtual char* v7();
    char pad0[0x10];
    unsigned char type14;
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopString(std::wstring* out);
    int StackPopInteger(int* out);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETLOCALINT(int, int);
};

// FUNCTION: 0x00656120
int ScriptCommand::SETLOCALINT(int, int)
{
    std::wstring name;
    int obj;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0) {
        return -639;
    }
    if (g_pVirtualMachine->StackPopString(&name) == 0) {
        return -639;
    }
    if (g_pVirtualMachine->StackPopInteger(&value) == 0) {
        return -639;
    }
    GameObject* go = (GameObject*)g_clientExoApp->GetGameObjectById(obj);
    if (go != 0) {
        ScriptVariableTable* b = 0;
        if (go->type14 == 4) {
            char* p = go->v2();
            b = (ScriptVariableTable*)(p + 0x260);
        } else if (go->type14 == 3) {
            char* p = go->v7();
            b = (ScriptVariableTable*)(p + 0x394);
        } else if (go->v6() != 0) {
            char* p = go->v6();
            b = (ScriptVariableTable*)(p + 0x2e0);
        }
        if (b != 0) {
            ScriptVariableKey key;
            key.ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), &name, 1);
            b->ForScript_SetLocalInt(&key, value, 0, true);
        }
    }
    return 0;
}
