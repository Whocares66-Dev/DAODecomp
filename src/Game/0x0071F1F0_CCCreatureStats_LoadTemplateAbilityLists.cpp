// Candidate for 0x0071F1F0 CCCreatureStats::LoadTemplateAbilityLists. Check: python tools/daocheck.py <this file>

#include "CCCreatureStats.h"


// FUNCTION: 0x0071F1F0
void CCCreatureStats::LoadTemplateAbilityLists(void* gff, void* structure) {
    LoadTemplateAbilityList(gff, structure, 2);
    LoadTemplateAbilityList(gff, structure, 1);
    LoadTemplateAbilityList(gff, structure, 3);
}
