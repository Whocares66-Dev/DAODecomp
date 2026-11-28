#include "CRules.h"

extern CRules *g_rules;

// FUNCTION: 0x00719990
int GetAbilityType(unsigned int ability, int hint)
{
    int value = hint;
    if (value == 0)
    {
        if (!g_rules->GetInt(1, ability, 0xe1a8f4ea, &value))
        {
            value = 0;
        }
    }
    return value;
}
