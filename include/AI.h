#pragma once
class CCCreature;
// AI: a free function (no this, no vftable, no RTTI; cdecl); signature from the
// matched definition (src/*/0x007C49B0).
namespace AI
{
int AdjustAILevelForBand(CCCreature *creature, int baseLevel); // 0x007C49B0
}

// Free functions defined in AI.cpp, declared here once for all users.
class CCObject;

namespace Lod
{
unsigned char IsModelLevelAtMost2(::CCObject *);
} // namespace Lod

bool IsObjectNearCameraFocus(::CCObject *);

namespace Lod
{
unsigned char IsModelLevelAtMost2OrNull(::CCObject *);
} // namespace Lod
