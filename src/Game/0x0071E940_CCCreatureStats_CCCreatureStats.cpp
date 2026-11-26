#include "CCCreatureStats.h"

// FUNCTION: 0x0071E940
CCCreatureStats::CCCreatureStats(CCCreature* c)
    : regenerationAccumulatorMs(0),
      creature(c),
      startingPackage(0),
      perceptionClass(9),
      perceptionRange(0.0f),
      classHasMana(false),
      className(TlkString(0u)),
      race(0),
      raceName(TlkString(0u)),
      cooldowns(0),
      activeModalAbilities(0),
      animationTrees(0)
{
    creatureAbilities = 0;
    appliedStyleCondition = 0xff;
    quickbarCursor = 0;
    RegisterAttributes();
}
