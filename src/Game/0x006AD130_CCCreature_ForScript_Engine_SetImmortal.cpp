extern "C" void __cdecl _invalid_parameter_noinfo();
// Candidate for 0x006AD130 CCCreature::ForScript_Engine_SetImmortal.

class CreatureProperty {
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
    virtual void vf2C();
    virtual void SetValue(float v);
};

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

namespace SmartData {
class Attribute {
public:
    CCCreatureStats* Get();
};
}

class CCCreature {
public:
    char pad0[0x2C0];
    int immortal;                  // 0x2C0
    char pad1[0x7C4 - 0x2C4];
    SmartData::Attribute stats;    // 0x7C4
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
            (*h)->SetValue(f);
        }
    }
    props->dirty = 1;
}
