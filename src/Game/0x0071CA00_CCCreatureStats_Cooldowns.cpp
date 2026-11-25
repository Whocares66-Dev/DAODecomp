class CCCreatureStats;

#include "CooldownManager.h"


#include "CCCreatureStats.h"


// FUNCTION: 0x0071CA00
void* CCCreatureStats::Cooldowns() {
    if (cooldowns == 0) {
        cooldowns = new CooldownManager(this);
    }
    return cooldowns;
}
