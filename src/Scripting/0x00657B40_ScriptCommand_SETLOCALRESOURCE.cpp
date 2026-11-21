#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopObject(int* id);
    int StackPopString(std::wstring* out);
    int StackPopResource(std::wstring* out);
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
    void ForScript_SetLocalResource(void* name, std::wstring* value, int create, bool flag);
};

class CGameObject {
public:
    virtual int Slot0();
    virtual int Slot1();
    virtual char* GetA();
    virtual int Slot3();
    virtual int Slot4();
    virtual int Slot5();
    virtual char* GetB();
    virtual char* GetC();
    char pad[0x14 - 4];
    unsigned char kind;
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETLOCALRESOURCE(int, int);
};

// FUNCTION: 0x00657B40
int ScriptCommand::SETLOCALRESOURCE(int, int)
{
    int id;
    std::wstring name;
    std::wstring res;
    ScriptVariableKey key;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopResource(&res) == 0)
        return -639;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetGameObjectById(id);
    if (obj != 0) {
        ScriptVariableTable* backend;
        if (obj->kind == 4) {
            int r = (int)obj->GetA(); backend = (ScriptVariableTable*)(r + 0x260);
        } else if (obj->kind == 3) {
            int r = (int)obj->GetC(); backend = (ScriptVariableTable*)(r + 0x394);
        } else {
            backend = 0;
            if (obj->GetB() != 0)
                { int r = (int)obj->GetB(); backend = (ScriptVariableTable*)(r + 0x2e0); }
        }
        if (backend != 0) {
            key.ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalResource(&key, &res, 0, true);
        }
    }
    return 0;
}


