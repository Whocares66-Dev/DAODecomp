#include <windows.h>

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

namespace SmartData {
class Attribute {
public:
    int Get();
};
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

class CGameObject {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual CCObject* vslot18();
    SmartData::Attribute attr;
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
        if (obj->vslot18() != 0) {
            int value = obj->attr.Get();
            CCObject* o = obj->vslot18();
            module->RemoveNamedSlot((ECBase::ECString*)((char*)o + 0xb8), value);
            obj->vslot18()->SetTag(&tag);
            value = obj->attr.Get();
            o = obj->vslot18();
            module->SetNamedSlot((ECBase::ECString*)((char*)o + 0xb8), value);
        }
    }
    return 0;
}
