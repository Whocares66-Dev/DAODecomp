#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class ScriptVariableKey {
public:
    int pad[2];
    void* ScriptVariableKey_wstring(void* table, std::wstring* name_wstring, int mode);
};

class ScriptVariableTable {
public:
    std::wstring ForScript_GetLocalString(const void* key);
};

class GameObject {
public:
    virtual int vf00();
    virtual int vf04();
    virtual int vf08();
    virtual int vf0C();
    virtual int vf10();
    virtual int vf14();
    virtual int vf18();
    virtual int vf1C();
    int pad[4];
    char type;
};

class Stub {
public:
    static void* GetDword_0x0();
};

class CVirtualMachine {
public:
    void* GetDword_0x0();
    int StackPopObject(int* out);
    int StackPopString(std::wstring* out);
    int StackPushString(std::wstring* s);
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETLOCALSTRING(int, int);
};

// FUNCTION: 0x00656590
int ScriptCommand::GETLOCALSTRING(int, int)
{
    ScriptVariableKey key;
    std::wstring args;
    std::wstring result;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&args) == 0)
        return -639;
    GameObject* go = (GameObject*)g_clientExoApp->GetGameObjectById(obj);
    if (go != 0) {
        ScriptVariableTable* sb;
        if (go->type == 4) {
            int base = go->vf08();
            sb = (ScriptVariableTable*)(base + 0x260);
        } else if (go->type == 3) {
            int base = go->vf1C();
            sb = (ScriptVariableTable*)(base + 0x394);
        } else {
            if (go->vf18() == 0)
                goto done;
            int base = go->vf18();
            sb = (ScriptVariableTable*)(base + 0x2e0);
        }
        if (sb != 0) {
            key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &args, 1);
            result = sb->ForScript_GetLocalString(&key);
        }
    }
done:
    if (g_pVirtualMachine->StackPushString(&result) == 0)
        return -638;
    return 0;
}


