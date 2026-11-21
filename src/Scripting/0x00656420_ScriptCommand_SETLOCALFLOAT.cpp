#include <windows.h>

namespace std {
class wstring {
public:
    int pad0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    int length;
    unsigned capacity;
    wstring();
    ~wstring();
};
}

class Stub { public:
void* GetDword_0x0();
};

class ScriptVariableKey {
public:
    char pad[8];
    void* ScriptVariableKey_wstring(void* table, std::wstring* name_wstring, int mode);
};

class ScriptVariableTable {
public:
    void ForScript_SetLocalFloat(const void* key, float value, int create, bool flag);
};

class GameObject {
public:
    virtual int vf0();
    virtual int vf1();
    virtual int vf2();
    virtual int vf3();
    virtual int vf4();
    virtual int vf5();
    virtual int vf6();
    virtual int vf7();
    char pad[0x10];
    unsigned char type;
};

class CVirtualMachine {
public:
    void* GetDword_0x0();
    int StackPopObject(int* out);
    int StackPopString(std::wstring* out);
    int StackPopFloat(float* out);
};

class CClientExoApp {
public:
    GameObject* GetGameObjectById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETLOCALFLOAT(int, int);
};

// FUNCTION: 0x00656420
int ScriptCommand::SETLOCALFLOAT(int, int)
{
    struct Locals { ScriptVariableKey key; std::wstring name; } locals;
    int objectId;
    float value;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0) {
        return -639;
    }
    if (g_pVirtualMachine->StackPopString(&locals.name) == 0) {
        return -639;
    }
    if (g_pVirtualMachine->StackPopFloat(&value) == 0) {
        return -639;
    }
    GameObject* obj = g_clientExoApp->GetGameObjectById(objectId);
    if (obj != 0) {
        ScriptVariableTable* backend;
        if (obj->type == 4) {
            int r = obj->vf2(); backend = (ScriptVariableTable*)(r + 0x260);
        } else if (obj->type == 3) {
            int r = obj->vf7(); backend = (ScriptVariableTable*)(r + 0x394);
        } else {
            if (obj->vf6() == 0) {
                return 0;
            }
            int r = obj->vf6(); backend = (ScriptVariableTable*)(r + 0x2e0);
        }
        if (backend != 0) {
            locals.key.ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), &locals.name, 1);
            backend->ForScript_SetLocalFloat(&locals.key, value, 0, true);
        }
    }
    return 0;
}






