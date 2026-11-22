#include <windows.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)

namespace std {
class wstring {
public:
    wchar_t pad0[10];
    unsigned int size;
    int pad1[1];
    wstring();
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopString(std::wstring* out);
};
extern CVirtualMachine* g_pVirtualMachine;

class CCModule {
public:
    void RemoveNamedSlot(int a, int b);
    void SetNamedSlot(int a, int b);
};

class CCObject {
public:
    void SetTag(void* tagWstring);
};

class CClientExoApp {
public:
    CCModule* GetModule();
    unsigned int GetGameObjectById(int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETTAG(int, int);
};

// FUNCTION: 0x006693E0
int ScriptCommand::SETTAG(int, int)
{
    int objId;
    std::wstring tag;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return -639;
    CCModule* module = g_clientExoApp->GetModule();
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetGameObjectById(objId);
    if (tag.size > 0 && obj != 0 && module != 0) {
        if (obj->vf18() != 0) {
            int attr = obj->CGameObject_data.Get();
            int slot = obj->vf18();
            module->RemoveNamedSlot(slot + 0xb8, attr);
            ((CCObject*)obj->vf18())->SetTag(&tag);
            attr = obj->CGameObject_data.Get();
            slot = obj->vf18();
            module->SetNamedSlot(slot + 0xb8, attr);
        }
    }
    return 0;
}
