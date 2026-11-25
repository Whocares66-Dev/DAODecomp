#include "SmartData/Attribute.h"
// Candidate for 0x006AD1A0 CCCreature::ForScript_SetPlot.

class PropObj {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(int index, int value);
};

extern "C" void __cdecl _invalid_parameter_noinfo();

class CreatureProperties {
public:
    int unk0;
    PropObj** begin;
    PropObj** end;
    unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
    PropObj*& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(begin + n);
    }
    PropObj** GetPtr(unsigned int index) {
        if (index < size()) {
            return &(*this)[index];
        }
        return 0;
    }
    PropObj** GetProperty(int index);
};

class CCCreatureStats {
public:
    char pad0[0x190];
    CreatureProperties properties;
};



class CCCreature {
public:
    char pad0[0x2C4];
    unsigned char plot;              // 0x2C4
    char pad1[0x7C4 - 0x2C5];
    SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> stats;      // 0x7C4
    void ForScript_SetPlot(unsigned char p);
};

// FUNCTION: 0x006AD1A0
void CCCreature::ForScript_SetPlot(unsigned char p)
{
    plot = p;
    int value = p;
    CreatureProperties* props = &stats.Get()->properties;
    if (props->size() > 7)
    {
        PropObj** p = props->GetPtr(7);
        if (*p != 0)
        {
            PropObj** h = props->GetProperty(7);
            (*h)->vf14(2, value);
        }
    }
}
