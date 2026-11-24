#include <windows.h>
#define wstring VerifiedWString
#include "ScriptVariableKey.h"  // verified class header (tools/adopt.py)
#undef wstring
#include "CGameObject.h"  // verified class header (tools/adopt.py)

// Take the string layout from the verified declaration and retain the original
// out-of-line default constructor and destructor symbols used by this command.
namespace std {
class wstring : public VerifiedWString {
public:
    wchar_t gsBuffer[0];
    wstring();
    ~wstring();
};
}

struct LocalKey {
    unsigned storage[sizeof(ScriptVariableKey) / sizeof(unsigned)];
    __forceinline ScriptVariableKey* Get() { return reinterpret_cast<ScriptVariableKey*>(storage); }
    __forceinline LocalKey() {}
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopString(ECBase::ECString* out);
    int StackPushEngineStructure(int a, int b);
};

extern CVirtualMachine* g_pVirtualMachine;

class CGameObject;
class CClientExoApp {
public:
    CGameObject* GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptVariableTable;
class Stub {
public:
    void* GetDword_0x0();
};

class ScriptVariableTable {
public:
    unsigned int ForScript_GetLocalPlayer(const void* key);
};

class ScriptCommand {
public:
    int GETLOCALPLAYER(int, int);
    int unk0;
    int mode;
};

__forceinline ScriptVariableTable* TableAt(int base, int offset) { return (ScriptVariableTable*)(base + offset); }
__forceinline ScriptVariableTable* GetVariableTable(CGameObject* obj) {
    ScriptVariableTable* backend = 0;
    if (obj->objectType == 4) backend = TableAt(obj->vf08(), 0x260);
    else if (obj->objectType == 3) backend = TableAt(obj->vf1C(), 0x394);
    else if (obj->vf18()) backend = TableAt(obj->vf18(), 0x2e0);
    return backend;
}

// FUNCTION: 0x00656EF0
int ScriptCommand::GETLOCALPLAYER(int, int)
{
    int id;
    LocalKey key;
    ECBase::ECString name;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    ScriptVariableTable* backend = 0;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetGameObjectById(id);
    if (obj) backend = GetVariableTable(obj);
    unsigned int result = 0xffffffff;
    if (backend != 0) {
        key.Get()->ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), &name, 1);
        result = backend->ForScript_GetLocalPlayer(key.Get());
    }
    if (g_pVirtualMachine->StackPushEngineStructure(5, result) == 0)
        return -638;
    return 0;
}

