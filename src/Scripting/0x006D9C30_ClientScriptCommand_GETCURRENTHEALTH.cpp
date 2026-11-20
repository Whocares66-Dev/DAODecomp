#include <windows.h>

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class ObjProp {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual float vslot24();
};

struct PropPtr {
    ObjProp* p;
    ObjProp* operator->() const { return p; }
    bool IsValid() const { return p != 0; }
};

class CreatureProperties {
public:
    int unk00;
    PropPtr* first;
    PropPtr* last;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    PropPtr& operator[](unsigned n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    PropPtr* GetProperty(unsigned index);
    static PropPtr s_default;
    __forceinline PropPtr* AtInline(unsigned n) {
        if (n < size()) return &(*this)[n];
        return &s_default;
    }
    __forceinline float GetValue(unsigned id) {
        if (id < size() && AtInline(id)->IsValid())
            return (*GetProperty(id))->vslot24();
        return 0;
    }
};

class CreatureObject {
public:
    int pad0[0x190 / 4];
    CreatureProperties props;
};

class CClientObject {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual CClientObject* vslot10();
    int pad0[0x7c0 / 4];
    SmartData::Attribute attr;
};

class CClientExoApp {
public:
    CClientObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int GETCURRENTHEALTH(int commandId, int argumentCount);
};

// FUNCTION: 0x006D9C30
int ClientScriptCommand::GETCURRENTHEALTH(int commandId, int argumentCount)
{
    int value = 0;
    unsigned int id = 0xffffffff;
    if (g_VirtualMachine->StackPopObject(&id) == 0)
        return -0x27f;
    CClientObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0 && obj->vslot10() != 0) {
        CClientObject* cr = obj->vslot10();
        if (cr->attr.Get() != 0) {
            CreatureObject* c = (CreatureObject*)cr->attr.Get();
            value = (int)c->props.GetValue(7);
        }
    }
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : -0x27e;
}
