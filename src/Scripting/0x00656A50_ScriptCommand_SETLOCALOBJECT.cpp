#include <windows.h>
// The verified string facade omits its default constructor.
#define pad0 pad0; wstring()
#include "ScriptVariableKey.h"
#undef pad0

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopString(std::wstring* value);
};

class Stub {
public:
    void* GetDword_0x0();
};

class ScriptVariableTable {
public:
    void ForScript_SetLocalObject(void* name, int value, int create, bool flag);
};

class GameObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual int vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual int vf18();
    virtual int vf1c();
    int pad[4];
    unsigned char type;
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETLOCALOBJECT(int, int);
};

// FUNCTION: 0x00656A50
int ScriptCommand::SETLOCALOBJECT(int, int)
{
    struct {
        wchar_t keyStorage[4];
        std::wstring name;
    } locals;
    std::wstring& name = locals.name;
    int id;
    int value;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&value) == 0)
        return -639;
    GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(id);
    if (obj != 0) {
        ScriptVariableTable* backend;
        if (obj->type == 4) {
            int r = obj->vf08();
            backend = (ScriptVariableTable*)(r + 0x260);
        }
        else if (obj->type == 3) {
            int r = obj->vf1c();
            backend = (ScriptVariableTable*)(r + 0x394);
        }
        else {
            if (obj->vf18() == 0)
                backend = 0;
            else {
                int r = obj->vf18();
                backend = (ScriptVariableTable*)(r + 0x2e0);
            }
        }
        if (backend != 0) {
            ScriptVariableKey& key = *(ScriptVariableKey*)locals.keyStorage;
            key.ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalObject(&key, value, 0, true);
        }
    }
    return 0;
}
