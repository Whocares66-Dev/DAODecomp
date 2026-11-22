#include <windows.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)

namespace std {
class wstring {
public:
    char pad[20];
    unsigned int size;
    char pad2[4];
    wstring();
    ~wstring();
};
}

namespace ECBase {
class ECString;
}

class CCObject {
public:
    void SetTag(void* tag);
};

class CCModule {
public:
    void RemoveNamedSlot(ECBase::ECString* a, int b);
    void SetNamedSlot(ECBase::ECString* a, int b);
};

class CClientExoApp {
public:
    CCModule* GetModule();
    CGameObject* GetGameObjectById(int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopString(std::wstring* out);
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int SETOBJECTTAG(int commandId, int argumentCount);
};

// FUNCTION: 0x006D8D80
int ClientScriptCommand::SETOBJECTTAG(int commandId, int argumentCount)
{
    int objId;
    std::wstring tag;
    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString(&tag) == 0)
        return -0x27f;
    CCModule* module = g_clientExoApp->GetModule();
    CGameObject* obj = g_clientExoApp->GetGameObjectById(objId);
    if (tag.size > 0 && obj != 0 && module != 0) {
        if ((CCObject*)obj->vf18() != 0) {
            int value = obj->CGameObject_data.Get();
            CCObject* o = (CCObject*)obj->vf18();
            module->RemoveNamedSlot((ECBase::ECString*)((char*)o + 0xb8), value);
            ((CCObject*)obj->vf18())->SetTag(&tag);
            value = obj->CGameObject_data.Get();
            o = (CCObject*)obj->vf18();
            module->SetNamedSlot((ECBase::ECString*)((char*)o + 0xb8), value);
        }
    }
    return 0;
}
