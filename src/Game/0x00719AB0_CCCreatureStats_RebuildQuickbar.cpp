class CreatureAbilities {
public:
    void RebuildMovieQuickSlots();
};

class CCCreatureStats {
public:
    char pad0[0x1b4];
    CreatureAbilities* creatureAbilities;
    void RebuildQuickbar();
};

// FUNCTION: 0x00719AB0
void CCCreatureStats::RebuildQuickbar() {
    if (creatureAbilities != 0) {
        creatureAbilities->RebuildMovieQuickSlots();
    }
}
