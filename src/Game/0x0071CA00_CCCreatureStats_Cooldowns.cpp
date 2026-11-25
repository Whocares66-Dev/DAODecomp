class CCCreatureStats;

#include "CooldownManager.h"


class CCCreatureStats {
public:
    char pad0[0xf4];
    CooldownManager* cooldowns;
    void* Cooldowns();
};

// FUNCTION: 0x0071CA00
void* CCCreatureStats::Cooldowns() {
    if (cooldowns == 0) {
        cooldowns = new CooldownManager(this);
    }
    return cooldowns;
}
