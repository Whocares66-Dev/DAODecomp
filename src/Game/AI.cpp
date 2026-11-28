#include "AI.h"
#include "CCCreature.h"

// FUNCTION: 0x007C49B0
int __cdecl AI::AdjustAILevelForBand(void *creature, int baseLevel)
{
    int level = baseLevel;
    CCCreature *c = static_cast<CCCreature *>(creature);
    int r = c->IsDead();
    if (r == 0)
    {
        int s = static_cast<SEffectsHolder *>(c)->GetModelLodLevel();
        switch (s)
        {
        case 0:
            level = level + 2;
            break;
        case 2:
            level = level + 1;
            break;
        }
    }
    else
    {
        level = level - 1;
    }
    int u = ((level <= 0) - 1) & level;
    if (u >= 4)
    {
        u = 4;
    }
    return u;
}
