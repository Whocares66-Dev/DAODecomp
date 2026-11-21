// Candidate for 0x006A3A80 CCCreature::GetDecayBehaviour.

#include "CRules.h"  // verified class header (tools/adopt.py)






extern CRules* g_rules;

class CAppearance {
public:
    int pad0[0x58 / 4];
    unsigned short appearanceType;  // 0x58
};

class CCCreature {
public:
    int pad0[0x7B0 / 4];
    CAppearance* appearance;  // 0x7B0
    int GetDecayBehaviour();
};

// FUNCTION: 0x006A3A80
int CCCreature::GetDecayBehaviour()
{
    C2DASource* table = g_rules->gdaStore->FindTable(2);
    unsigned short row = appearance->appearanceType;
    int result;
    result = 0;
    table->GetIntByRowId(row, 0x98BFB469, &result);
    return result;
}
