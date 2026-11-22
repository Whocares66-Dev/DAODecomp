#include <windows.h>
// The verified string facade omits its default constructor.
#define pad0 pad0; wstring()
#include "ScriptVariableKey.h"
#undef pad0

class ScriptVariableTable {
public:
    int ForScript_GetLocalCommand(ScriptVariableKey* key);
};

class GameObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void* Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual int Slot6();
    virtual void* Slot7();
    int pad[4];
    unsigned char type;
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

class CVirtualMachine {
public:
    void* GetDword_0x0();
    int StackPopObject(int* out);
    int StackPopString(std::wstring* out);
    int StackPushEngineStructure(int a, int b);
};

class Stub {
public:
    static void* GetDword_0x0();
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETLOCALCOMMAND(int, int);
    int unk0;
    int mode;
};


// FUNCTION: 0x00657500
int ScriptCommand::GETLOCALCOMMAND(int, int)
{
    int obj;
    struct {
        wchar_t keyStorage[4];
        std::wstring name;
    } locals;
    ScriptVariableKey& key = *(ScriptVariableKey*)locals.keyStorage;
    std::wstring& name = locals.name;
    ScriptVariableTable* sb = 0;
    int b = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    GameObject* go = (GameObject*)g_clientExoApp->GetGameObjectById(obj);
    if (go != 0) {
        if (go->type == 4) {
            char* p = (char*)go->Slot2();
            sb = (ScriptVariableTable*)(p + 0x260);
        } else if (go->type == 3) {
            char* p = (char*)go->Slot7();
            sb = (ScriptVariableTable*)(p + 0x394);
        } else {
            if (go->Slot6() != 0)
            {
                char* p = (char*)go->Slot6();
                sb = (ScriptVariableTable*)(p + 0x2e0);
            }
        }
        if (sb != 0) {
            key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            b = sb->ForScript_GetLocalCommand(&key);
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, b) == 0)
        return -638;
    return 0;
}
