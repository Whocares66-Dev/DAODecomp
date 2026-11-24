#include <windows.h>
#include "ScriptVariableKey.h"  // verified class header (tools/adopt.py)

// The VM uses the game's out-of-line default constructor and assignment.
class LocalString {
    wchar_t storage[sizeof(ECBase::ECString) / sizeof(wchar_t)];
public:
    void FUN_004C0D90();
    __forceinline LocalString() { FUN_004C0D90(); }
    __forceinline ~LocalString() { value()->~ECString(); }
    __forceinline ECBase::ECString* value() { return reinterpret_cast<ECBase::ECString*>(storage); }
    ECBase::ECString& FUN_004C2AB0(const ECBase::ECString&);
};
#pragma comment(linker, "/alternatename:?FUN_004C0D90@LocalString@@QAEXXZ=??0wstring@std@@QAE@XZ")
#pragma comment(linker, "/alternatename:?FUN_004C2AB0@LocalString@@QAEAAVwstring@std@@ABV23@@Z=??4wstring@std@@QAEAAV01@ABV01@@Z")
class ScriptVariableTable {
public:
    ECBase::ECString ForScript_GetLocalString(const void* key);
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
    int StackPopString(ECBase::ECString* out);
    int StackPushString(ECBase::ECString* s);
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
    unsigned keyStorage[sizeof(ScriptVariableKey) / sizeof(unsigned)];
    LocalString args;
    LocalString result;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(args.value()) == 0)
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
            reinterpret_cast<ScriptVariableKey*>(keyStorage)->ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), args.value(), 1);
            result.FUN_004C2AB0(sb->ForScript_GetLocalString(keyStorage));
        }
    }
done:
    if (g_pVirtualMachine->StackPushString(result.value()) == 0)
        return -638;
    return 0;
}


