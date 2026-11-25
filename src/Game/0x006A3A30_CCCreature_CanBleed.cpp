// Candidate for 0x006A3A30 CCCreature::CanBleed.

#include "CCCreature.h"
#include "CRules.h"  // verified class header (tools/adopt.py)

extern CRules* g_rules;

#include "CAppearance.h"

// FUNCTION: 0x006A3A30
bool CCCreature::CanBleed()
{
    C2DASource* table = g_rules->gdaStore->FindTable(2);
    unsigned short type = appearance->appearanceType;
    int value = 1;
    table->GetIntByRowId(type, 0x423ad260, &value);
    return value != 0;
}
