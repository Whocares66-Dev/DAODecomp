class CreatureAbilities {
public:
    char pad0[0x2c];
    bool quickslotsDirty;
    char pad1[0x1b0 - 0x2d];
    int activeQuickbar;
};

class CCCreatureStats {
public:
    char pad0[0x5c];
    void* creature;
    char pad1[0x1b4 - 0x60];
    CreatureAbilities* creatureAbilities;
    void SetQuickslotBar(int bar);
};

// FUNCTION: 0x00719AE0
void CCCreatureStats::SetQuickslotBar(int bar) {
    if (creatureAbilities != 0 && bar != creatureAbilities->activeQuickbar && bar < 5) {
        creatureAbilities->activeQuickbar = bar;
        creatureAbilities->quickslotsDirty = true;
    }
}
