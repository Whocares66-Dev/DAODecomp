#pragma once
class CCCreature;
// AI: a free function (no this, no vftable, no RTTI; cdecl); signature from the
// matched definition (src/*/0x007C49B0).
namespace AI
{
int AdjustAILevelForBand(CCCreature *creature, int baseLevel); // 0x007C49B0
}

// Free functions defined in AI.cpp, declared here once for all users.
class CCCreature;
class CCObject;
namespace Math
{
class Vector4f;
} // namespace Math

namespace GameModes
{
float DistanceToFocus2D(::Math::Vector4f *);
} // namespace GameModes

namespace Lod
{
unsigned char IsModelLevelAtMost2(::CCObject *);
} // namespace Lod

bool IsObjectNearCameraFocus(::CCObject *);

namespace AI
{
int AdjustAILevelForBand(::CCCreature *, int);
} // namespace AI

namespace Lod
{
unsigned char IsModelLevelAtMost2OrNull(::CCObject *);
} // namespace Lod
