

#include "CGameEffect.h"

// FUNCTION: 0x00A652A0
CGameEffect::CGameEffect(int type) : id(0), effectType(type), durationType(0), duration(0),
    elapsed(0), animation(0), animationPriority(0), flags(0), creatorId(-1), abilityId(0),
    invalid(0), syncState(-1), started(0), vfxHandle(-1), aoeObjectId(-1)
{
    if (effectType != 0) {
        id = NextEffectId();
        ReadEffectRow();
    }
}
