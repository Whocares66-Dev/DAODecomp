#include "SmartData/Attribute.h"
#include <windows.h>
#include "ScriptVariableKey.h"  // verified class header (tools/adopt.py)
#include "CGameObject.h"  // verified class header (tools/adopt.py)

// The verified string declaration exposes no default constructor. Keep the
// original default-construction call and lifetime in aligned local storage.
class LocalWideString {
public:
    void FUN_004C0D90();
    __forceinline LocalWideString() { FUN_004C0D90(); }
    __forceinline ~LocalWideString() { value().~ECString(); }
    __forceinline ECBase::ECString& value() { return *(ECBase::ECString*)storage; }
private:
    wchar_t storage[sizeof(ECBase::ECString) / sizeof(wchar_t)];
};
#pragma comment(linker, "/alternatename:?FUN_004C0D90@LocalWideString@@QAEXXZ=??0wstring@std@@QAE@XZ")

class CVirtualMachine {
public:
    int StackPopObject(int* id);
    int StackPopString(ECBase::ECString* out);
    int StackPopResource(ECBase::ECString* out);
};

#include "Stub.h"

class ScriptVariableTable {
public:
    void ForScript_SetLocalResource(void* name, ECBase::ECString* value, int create, bool flag);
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
    LocalWideString name;
    LocalWideString res;
    unsigned int keyStorage[sizeof(ScriptVariableKey) / sizeof(unsigned int)];
    ScriptVariableKey& key = *(ScriptVariableKey*)keyStorage;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name.value()) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopResource(&res.value()) == 0)
        return -639;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetGameObjectById(id);
    if (obj != 0) {
        ScriptVariableTable* backend;
        if (obj->objectType == 4) {
            int r = (int)obj->vf08(); backend = (ScriptVariableTable*)(r + 0x260);
        } else if (obj->objectType == 3) {
            int r = (int)obj->vf1C(); backend = (ScriptVariableTable*)(r + 0x394);
        } else {
            backend = 0;
            if (obj->vf18() != 0)
                { int r = (int)obj->vf18(); backend = (ScriptVariableTable*)(r + 0x2e0); }
        }
        if (backend != 0) {
            key.ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), &name.value(), 1);
            backend->ForScript_SetLocalResource(&key, &res.value(), 0, true);
        }
    }
    return 0;
}


