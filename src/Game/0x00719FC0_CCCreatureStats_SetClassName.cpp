#include "CCCreatureStats.h"
#include "CRules.h"

extern CRules* g_rules;

// FUNCTION: 0x00719FC0
void CCCreatureStats::SetClassName(int classId)
{
    unsigned int id = 0;
    if (g_rules->GetInt(3, classId, 0x3273f70d, (int*)&id) == true)
        className.Set(LocString(id));
}
