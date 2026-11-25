#include "SmartData/Attribute.h"
#include "CreatureProperty.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
// Candidate for 0x006AD130 CCCreature::ForScript_Engine_SetImmortal.

class CreatureProperties {
public:
    char pad0[4];
    CreatureProperty** first;        // +0x04
    CreatureProperty** last;         // +0x08
    char pad1[0x20 - 0x0C];
    unsigned char dirty;  // +0x20
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    CreatureProperty*& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    CreatureProperty** GetPtr(unsigned int index) {
        if (index < size()) return &(*this)[index];
        return 0;
    }
    CreatureProperty** GetProperty(int id);
};

class CCCreatureStats {
public:
    char pad0[0x190];
    CreatureProperties properties;  // 0x190
};



class CCCreature {
public:
    char pad0[0x2C0];
    int immortal;                  // 0x2C0
    char pad1[0x7C4 - 0x2C4];
    SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> stats;    // 0x7C4
    void ForScript_Engine_SetImmortal(int value);
};

// FUNCTION: 0x006AD130
void CCCreature::ForScript_Engine_SetImmortal(int value)
{
    immortal = value;
    float f = value ? 1.0f : 0.0f;
    CreatureProperties* props = &stats.Get()->properties;
    if (props->size() > 7) {
        CreatureProperty** p = props->GetPtr(7);
        if (*p != 0) {
            CreatureProperty** h = props->GetProperty(7);
            (*h)->SetMinimumCurrent(f);
        }
    }
    props->dirty = 1;
}
