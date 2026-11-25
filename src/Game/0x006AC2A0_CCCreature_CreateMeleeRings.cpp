// Candidate for 0x006AC2A0 CCCreature::CreateMeleeRings.

#include "CCCreature.h"
#include "MeleeRing.h"  // verified class header (tools/adopt.py)
#include "MeleeRings.h"
#include "CAppearance.h"


#include "Stub.h"

#include "CRules.h"
extern CRules* g_rules;  // 0x00C1D090 (no header declares it)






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
    f18 = (volatile float&)f18 * 0.6000000238418579;  // 0x00B0F500 CCCreature::s_bodyRadiusScale
    i = 0;

    MeleeRing* r = reinterpret_cast<MeleeRing*>(rings->At(0));
    r->radius = fc + 1.2000000476837158;
    r->countIndex = 0;
    r->BuildPlaces();
    ((Stub*)r)->SetFloatPair_0x1C(f10, f14);
    r->offset = f18;
    reinterpret_cast<unsigned char&>(r->updateAlways) = b19;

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
            r = reinterpret_cast<MeleeRing*>(rings->At(i + 1));
            r->radius = fc + 1.2000000476837158;
            r->countIndex = 0;
            r->BuildPlaces();
            ((Stub*)r)->SetFloatPair_0x1C(f10, f14);
            reinterpret_cast<unsigned char&>(r->updateAlways) = b19;
            r->crustId = crust;
        }
        i = i + 1;
    } while (i < 9);

    for (unsigned int j = 0;
         j < rings->rings.InlineSize();
         ++j) {
        self->UpdateMeleeRingCentre((int)j);
    }
}


