#include <windows.h>
// Supply the default constructor omitted by the verified string facade.
#define pad0 pad0; wstring()
#include "ScriptVariableKey.h"
#undef pad0

class Stub {
public:
    int GetDword_0x0();
};

class ScriptVariableTable {
public:
    void ForScript_SetLocalPlayer(void* key, int value, int create, bool flag);
};

class GameObject {
public:
    virtual void* Slot0();
    virtual void* Slot1();
    virtual void* Slot2();
    virtual void* Slot3();
    virtual void* Slot4();
    virtual void* Slot5();
    virtual void* Slot6();
    virtual void* Slot7();
    int pad0[4];
    unsigned char type;
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopString(std::wstring* out);
    int StackPopEngineStructure(int a, int* out);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

void __cdecl Free(void* p);

class ScriptCommand {
public:
    int SETLOCALPLAYER(int, int);
};

#pragma strict_gs_check(on)
// FUNCTION: 0x00657070
int ScriptCommand::SETLOCALPLAYER(int, int)
{
    std::wstring name;
    int objectId;
    int* structure;
    unsigned int keyStorage[2];
    ScriptVariableKey& key = *(ScriptVariableKey*)keyStorage;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(5, (int*)&structure) == 0)
        return -639;
    GameObject* go = (GameObject*)g_clientExoApp->GetGameObjectById(objectId);
    if (go != 0) {
        ScriptVariableTable* sb;
        if (go->type == 4) {
            char* p = (char*)go->Slot2();
            p += 0x260;
            sb = (ScriptVariableTable*)p;
        } else if (go->type == 3) {
            char* p = (char*)go->Slot7();
            p += 0x394;
            sb = (ScriptVariableTable*)p;
        } else {
            if (go->Slot6() == 0)
                sb = 0;
            else {
                char* p = (char*)go->Slot6();
                p += 0x2e0;
                sb = (ScriptVariableTable*)p;
            }
        }
        if (sb != 0) {
            key.ScriptVariableKey_wstring((void*)((Stub*)g_pVirtualMachine)->GetDword_0x0(), &name, 1);
            sb->ForScript_SetLocalPlayer(&key, *structure, 0, true);
        }
    }
    Free(structure);
    return 0;
}
