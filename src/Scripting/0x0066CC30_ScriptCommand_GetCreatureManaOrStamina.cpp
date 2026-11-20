#include <windows.h>
extern "C" void __cdecl _invalid_parameter_noinfo();

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPushInteger(int value);
};

class CreatureProperty {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual float GetCurrent();
};

namespace ECBase {
template <class T>
class ECDynArray {
public:
    virtual void vf00();
    T* begin;
    T* end;
    int unkC;
    static T s_default;
    unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(begin + n);
    }
    __forceinline T* Ptr(unsigned int index) {
        if (index < size())
            return &(*this)[index];
        return &s_default;
    }
};
}

typedef ECBase::ECDynArray<CreatureProperty*> PropArray;

class CreatureProperties : public PropArray {
public:
    __forceinline float GetCurrent(unsigned int id);
    CreatureProperty** GetProperty(unsigned int index);
    PropArray heroicProperties;
    bool dirty;
    static PropArray s_partyProperties;
};

class CCCreatureStats {
public:
    int pad0[0x190 / 4];
    CreatureProperties props;
};

namespace SmartData {
class Attribute {
public:
    int unk0;
    CCCreatureStats* Get();
};
}

class CCCreature {
public:
    int pad0[0x7c4 / 4];
    SmartData::Attribute attr;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GetCreatureManaOrStamina(int, int);
    int unk0;
    int mode;
};

__forceinline float CreatureProperties::GetCurrent(unsigned int id)
{
    if (id < 1000 && id < size() && *Ptr(id)) {
        return (*GetProperty(id))->GetCurrent();
    } else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.size() && *((CreatureProperties*)&heroicProperties)->GetProperty(id - 1000)) {
        return (*((CreatureProperties*)&heroicProperties)->GetProperty(id - 1000))->GetCurrent();
    } else if (id >= 2000 && id - 2000 < s_partyProperties.size() && *s_partyProperties.Ptr(id - 2000)) {
        return (*((CreatureProperties*)&s_partyProperties)->GetProperty(id - 2000))->GetCurrent();
    }
    return 0.0f;
}


// FUNCTION: 0x0066CC30
int ScriptCommand::GetCreatureManaOrStamina(int, int)
{
    CCCreatureStats* d;
    CreatureProperties* p;
    unsigned int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int result = -1;
    CCCreature* c = g_clientExoApp->GetCreatureById(id);
    if (c != 0) {
        if (c->attr.Get() != 0) {
            d = c->attr.Get();
            float f = d->props.GetCurrent(8);
            result = (int)f;
        }
    }
    int pushed = g_pVirtualMachine->StackPushInteger(result);
    return pushed != 0 ? 0 : -638;
}

