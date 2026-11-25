#include "CRules.h"  // verified class header (tools/adopt.py)


extern CRules* g_rules;

#include "CAppearance.h"


// FUNCTION: 0x00748A40
void CAppearance::SizeFromAprBase(unsigned short type)
{
    appearanceType = type;
    float radius = 0.6f;
    float height = 1.8f;
    g_rules->GetFloat(2, type, 0xb04db298, &radius);
    if (gender == 2) {
        g_rules->GetFloat(2, appearanceType, 0x1b23d645, &height);
    } else {
        g_rules->GetFloat(2, appearanceType, 0xdd1f4c1, &height);
    }
    SetRadius(radius);
    SetHeight(height);
}
