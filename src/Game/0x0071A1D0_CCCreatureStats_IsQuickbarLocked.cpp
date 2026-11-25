class CreatureAbilities {
public:
    unsigned char GetByte_0xC();
};

#include "CCCreatureStats.h"


// FUNCTION: 0x0071A1D0
unsigned char CCCreatureStats::IsQuickbarLocked() {
    unsigned char r = 0;
    if (creatureAbilities != 0) {
        r = creatureAbilities->GetByte_0xC();
    }
    return r;
}
