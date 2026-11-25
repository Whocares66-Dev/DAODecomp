// Candidate for 0x00719A90 CCCreatureStats::FindAbilityChains. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class AbilityChains {
public:
    static void Find(void* stats, int a, int b);
};

#include "CCCreatureStats.h"


// FUNCTION: 0x00719A90
void CCCreatureStats::FindAbilityChains(int a, int b) {
    AbilityChains::Find(this, a, b);
}
