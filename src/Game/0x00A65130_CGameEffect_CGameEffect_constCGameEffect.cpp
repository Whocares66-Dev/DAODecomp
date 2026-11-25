#include "CGameEffect.h"

// FUNCTION: 0x00A65130
CGameEffect::CGameEffect(const CGameEffect& other)
    : CDataArrays(other), id(other.id), effectType(other.effectType), durationType(other.durationType),
      duration(other.duration), elapsed(other.elapsed), animation(other.animation),
      animationPriority(other.animationPriority), flags(other.flags), creatorId(other.creatorId),
      abilityId(other.abilityId), invalid(other.invalid), syncState(other.syncState), started(other.started),
      engineParams(other.engineParams), vfxHandle(other.vfxHandle), aoeObjectId(other.aoeObjectId)
{
}
