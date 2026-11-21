#include "CRules.h"  // verified class header (tools/adopt.py)






extern CRules* g_rules;

#include <CCPlaceable.h>

// FUNCTION: 0x0074CC30
float CCPlaceable::GetBodyBagPersonalSpace(void* creature)
{
    CacheBodyBagAppearanceType(creature);
    C2DASource* table = g_rules->gdaStore->FindTable(2);
    float out = 0.0f;
    table->GetFloatByRowId(bodyBagAppearanceType, 0xb04db298, &out);
    return out;
}
