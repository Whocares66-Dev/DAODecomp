// Candidate for 0x0071CA70 CCCreatureStats::TickCooldowns. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CooldownManager {
public:
    void Tick(float dt);
};

class CCCreatureStats {
public:
    CooldownManager* Cooldowns();
    void TickCooldowns(float dt);
};

// FUNCTION: 0x0071CA70
void CCCreatureStats::TickCooldowns(float dt) {
    CooldownManager* cm = Cooldowns();
    cm->Tick(dt);
}
