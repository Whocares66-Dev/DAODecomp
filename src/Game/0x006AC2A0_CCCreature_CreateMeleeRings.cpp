// Candidate for 0x006AC2A0 CCCreature::CreateMeleeRings.

class MeleeRing;
class C2DASource;
class CAppearance;
class CRules;
class GdaStore;
class Stub;

class CAppearance {
public:
    int pad0[0x58 / 4];
    unsigned short appearanceType;  // 0x58
};

class Stub {
public:
    void SetFloatPair_0x1C(float minimum, float maximum);
};

class MeleeRing {
public:
    int pad0[4];                    // 0x00
    float radius;                   // 0x10
    int pad1;                       // 0x14
    int countIndex;                 // 0x18
    int pad2[(0x24 - 0x1C) / 4];    // 0x1C
    float offset;                   // 0x24
    unsigned char updateAlways;     // 0x28
    unsigned char pad3[3];
    int crustId;                    // 0x2C
    void BuildPlaces();
};

class MeleeRings {
public:
    int unk0;
    MeleeRing** first;              // 0x04
    MeleeRing** last;               // 0x08
    int unkC;
    __forceinline unsigned Size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    void DestroyRings();
    MeleeRing* At(int index);
};

#include "CRules.h"
extern CRules* g_rules;





class CCCreature {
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
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual float PersonalSpace();  // slot 39 (+0x9C)

    int pad0[(0x7B0 - 4) / 4];
    CAppearance* appearance;        // 0x7B0
    int pad1[(0xB44 - 0x7B4) / 4];
    MeleeRings meleeRings;          // 0xB44

    static const double s_bodyRadiusScale;
    void CreateMeleeRings();
    void UpdateMeleeRingCentre(int ringIndex);
};

// FUNCTION: 0x006AC2A0
void CCCreature::CreateMeleeRings()
{
    static float s_meleeRingOffsetLimit = 0.5f;
    static unsigned int s_ringTableIds[9] = {125,126,127,128,129,130,131,132,133};
    CCCreature* volatile self = this;
    unsigned int i;
    MeleeRings* rings = &meleeRings;
    rings->DestroyRings();
    unsigned int appearanceType = appearance->appearanceType;
    float lo;
    float fc = PersonalSpace();
    float f10 = 0.0f;
    float f14 = 0.0f;
    float f18 = 0.0f;
    unsigned char b19 = 0;
    g_rules->GetFloat(2, appearanceType, 0x6b668b36, &f10);
    g_rules->GetFloat(2, appearanceType, 0x126d9f8a, &f14);
    g_rules->GetFloat(2, appearanceType, 0xed58b0c9, &f18);
    g_rules->GetBool(2, appearanceType, 0x7acd13ee, &b19);

    lo = -s_meleeRingOffsetLimit;
    double old = f18;
    if (lo < old) f18 = old; else f18 = lo;
    f18 = f18 < s_meleeRingOffsetLimit ? (lo < old ? old : lo) : s_meleeRingOffsetLimit;
    f18 = (volatile float&)f18 * s_bodyRadiusScale;
    i = 0;

    MeleeRing* r = rings->At(0);
    r->radius = fc + 1.2000000476837158;
    r->countIndex = 0;
    r->BuildPlaces();
    ((Stub*)r)->SetFloatPair_0x1C(f10, f14);
    r->offset = f18;
    r->updateAlways = b19;

    do {
        GdaStore* store = g_rules->gdaStore;
        C2DASource* t = store->FindTable(s_ringTableIds[i]);
        if (t != 0) {
            int crust = 0;
            if (!t->GetIntByRowId(appearanceType, 0xcc54d0c, &crust)) {
                break;
            }
            t->GetFloatByRowId(appearanceType, 0xae283c02, &fc);
            t->GetFloatByRowId(appearanceType, 0x6b668b36, &f10);
            t->GetFloatByRowId(appearanceType, 0x126d9f8a, &f14);
            t->GetBoolByRowId(appearanceType, 0x7acd13ee, &b19);
            r = rings->At(i + 1);
            r->radius = fc + 1.2000000476837158;
            r->countIndex = 0;
            r->BuildPlaces();
            ((Stub*)r)->SetFloatPair_0x1C(f10, f14);
            r->updateAlways = b19;
            r->crustId = crust;
        }
        i = i + 1;
    } while (i < 9);

    for (unsigned int j = 0;
         j < rings->Size();
         ++j) {
        self->UpdateMeleeRingCentre((int)j);
    }
}


