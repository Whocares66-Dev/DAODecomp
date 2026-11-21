// Candidate for 0x006A3A30 CCCreature::CanBleed.

#include "CRules.h"  // verified class header (tools/adopt.py)






extern CRules* g_rules;

class CAppearance {
public:
    int pad0[0x58 / 4];
    unsigned short appearanceType;  // +0x58
};

class CCCreature {
public:
    int pad0[0x7B0 / 4];
    CAppearance* appearance;  // +0x7B0
    bool CanBleed();
};

// FUNCTION: 0x006A3A30
bool CCCreature::CanBleed()
{
    C2DASource* table = g_rules->gdaStore->FindTable(2);
    unsigned short type = appearance->appearanceType;
    int value = 1;
    table->GetIntByRowId(type, 0x423ad260, &value);
    return value != 0;
}
