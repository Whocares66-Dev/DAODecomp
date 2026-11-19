#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class CGameEffect {
public:
    virtual void Release(int);
};

class ScriptVariableKey {
public:
    int pad[2];
    void* ScriptVariableKey_wstring(void* table, std::wstring* name_wstring, int mode);
};

class ScriptVariableTable {
public:
    CGameEffect* ForScript_GetLocalEffect(ScriptVariableKey* key);
};

class CGameObject {
public:
    virtual int vf0();
    virtual int vf4();
    virtual int vf8();
    virtual int vf0C();
    virtual int vf10();
    virtual int vf14();
    virtual int vf18();
    virtual int vf1C();
    char pad0[0x10];
    unsigned char type;
};

class Stub {
public:
    static void* GetDword_0x0();
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopString(std::wstring* out);
    int StackPushEngineStructure(int a, int b);
    void* GetDword_0x0();
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETLOCALEFFECT(int, int);
};

// FUNCTION: 0x00657670
int ScriptCommand::GETLOCALEFFECT(int, int)
{
    std::wstring name;
    int objId;
    ScriptVariableKey key;
    CGameEffect* b = 0;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0) {
        ScriptVariableTable* sb = 0;
        if (obj->type == 4) {
            unsigned int p = (unsigned int)obj->vf8();
            sb = (ScriptVariableTable*)(p + 0x260);
        } else if (obj->type == 3) {
            unsigned int p = (unsigned int)obj->vf1C();
            sb = (ScriptVariableTable*)(p + 0x394);
        } else {
            if (obj->vf18() != 0) {
                unsigned int p = (unsigned int)obj->vf18();
                sb = (ScriptVariableTable*)(p + 0x2e0);
            }
        }
        if (sb != 0) {
            key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            b = sb->ForScript_GetLocalEffect(&key);
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(3, (int)b) == 0)
        return -638;
    if (b != 0)
        b->Release(1);
    return 0;
}
