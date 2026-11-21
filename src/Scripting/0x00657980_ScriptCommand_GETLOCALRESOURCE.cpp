#include <windows.h>

namespace std {
class wstring {
public:
    int pad0;
    wchar_t buf[8];
    int length;
    unsigned capacity;
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class Stub {
public:
    static void* GetDword_0x0();
};

class ScriptVariableKey {
public:
    int pad[2];
    void* ScriptVariableKey_wstring(void* table, std::wstring* name_wstring, int mode);
};

class ScriptVariableTable {
public:
    std::wstring ForScript_GetLocalResource(ScriptVariableKey* key);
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
    int StackPopString(std::wstring* value);
    int StackPushResource(std::wstring* value);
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

// FUNCTION: 0x00657980
int ScriptCommand::GETLOCALRESOURCE(int, int)
{
    int id;
    ScriptVariableKey key;
    std::wstring name;
    std::wstring result;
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
        result = sb->ForScript_GetLocalResource(&key);
    }
    if (g_pVirtualMachine->StackPushResource(&result) == 0)
        return -638;
    return 0;
}

