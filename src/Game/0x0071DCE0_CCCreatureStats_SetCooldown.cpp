class CooldownManager {
public:
    void SetCooldown(int ability, void* tag, float duration);
};

class CCCreatureStats {
public:
    CooldownManager* Cooldowns();
    void SetCooldown(int ability, float duration, void* tag);
};

// FUNCTION: 0x0071DCE0
void CCCreatureStats::SetCooldown(int ability, float duration, void* tag) {
    Cooldowns()->SetCooldown(ability, tag, duration);
}
