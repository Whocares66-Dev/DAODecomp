class CreatureAbilities {
public:
    void RebuildMovieQuickSlots();
};

#include "CCCreatureStats.h"


// FUNCTION: 0x00719AB0
void CCCreatureStats::RebuildQuickbar() {
    if (creatureAbilities != 0) {
        creatureAbilities->RebuildMovieQuickSlots();
    }
}
