#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class PropObj {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C(float value);
};

extern "C" void __cdecl _invalid_parameter_noinfo();

class CreatureProperties {
public:
    int unk0;
    PropObj** first;
    PropObj** last;
    int pad0[(0x20 - 0xc) / 4];
    unsigned char flag20;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline PropObj*& Idx(unsigned int n) { if (!(n < size())) _invalid_parameter_noinfo(); return *(first + n); }
    __forceinline PropObj** At(unsigned int n) { if (!(n < size())) return &s_default; return &Idx(n); }
    static PropObj* s_default;
    PropObj** GetProperty(int index);
};

class CCCreatureStats {
public:
    int pad0[0x190 / 4];
    CreatureProperties props;
};

namespace SmartData {
template<class T> class Attribute {
public:
    T Get();
};
}

class CCCreature {
public:
    int pad0[0x7c4 / 4];
    SmartData::Attribute<CCCreatureStats*> attr;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SetCreatureManaOrStamina(int, int);
};


// FUNCTION: 0x0066CD00
int ScriptCommand::SetCreatureManaOrStamina(int, int)
{
    unsigned int id;
    int amount;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&amount) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(id);
    if (c == 0)
        return 0;
    if (c->attr.Get() == 0)
        return 0;
    float f = (float)amount;
    CCCreatureStats* r = c->attr.Get();
    CreatureProperties* p = &r->props;
    if (p->size() > 8 && *p->At(8) != 0) {
        PropObj** q = p->GetProperty(8);
        (*q)->vf2C(f);
    }
    p->flag20 = 1;
    return 0;
}

