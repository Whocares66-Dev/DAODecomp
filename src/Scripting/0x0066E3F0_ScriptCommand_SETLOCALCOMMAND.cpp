#include <windows.h>
// Declare the string default constructor alongside its header-defined layout.
#define pad0 pad0; wstring()
#include "ScriptVariableKey.h"  // verified class header (tools/adopt.py)
#undef pad0
// The standalone headers have incompatible auxiliary vector declarations.
#define vector CommandPoolHeaderVector
#include "CommandPool.h"  // verified class header (tools/adopt.py)
#undef vector

class Stub {
public:
    void* GetDword_0x0();
};

class ScriptVariableTable {
public:
    void ForScript_SetLocalCommand(void* name, Command* value, int create, bool flag);
};

class GameObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual int vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual int vf18();
    virtual int vf1C();
    int pad[4];
    char type;
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopString(std::wstring* out);
    int StackPopEngineStructure(int a, int* out);
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETLOCALCOMMAND(int, int);
    int unk0;
    int mode;
};

#pragma strict_gs_check(on)
// FUNCTION: 0x0066E3F0
int ScriptCommand::SETLOCALCOMMAND(int, int)
{
    Command* cmd;
    int objectId;
    std::wstring name;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (int*)&cmd) == 0)
        return -639;
    GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(objectId);
    if (obj) {
        ScriptVariableTable* table;
        if (obj->type == 4) {
            int sub = obj->vf08();
            table = (ScriptVariableTable*)(sub + 0x260);
        }
        else if (obj->type == 3) {
            int sub = obj->vf1C();
            table = (ScriptVariableTable*)(sub + 0x394);
        }
        else {
            table = 0;
            if (obj->vf18() != 0) {
                int sub = obj->vf18();
                table = (ScriptVariableTable*)(sub + 0x2e0);
            }
        }
        if (table) {
            // This header has no default constructor; the original key is uninitialized storage.
            int keyStorage[sizeof(ScriptVariableKey) / sizeof(int)];
            ScriptVariableKey& key = *reinterpret_cast<ScriptVariableKey*>(keyStorage);
            key.ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), &name, 1);
            table->ForScript_SetLocalCommand(&key, cmd, 0, true);
        }
    }
    // The original caller also supplies its receiver in ECX.
    typedef void (ScriptCommand::*ReleaseCall)(void*);
    union {
        void (__stdcall *entry)(void*);
        ReleaseCall withReceiver;
    } release;
    release.entry = &CommandPool::ReleaseCommand;
    (this->*release.withReceiver)(&cmd);
    return 0;
}
