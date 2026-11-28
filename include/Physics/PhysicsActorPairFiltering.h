#pragma once

#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>

// The pairs are PhysX's NxActorPairFilter (two NxActor*, then the filtered
// flag): onActorPairs 0x00821A40 calls NxActor::getGroup (slot 0x58) on each
// actor.
namespace Physics
{
class PhysicsActorPairFiltering : public NxUserActorPairFiltering
{
  public:
    virtual void onActorPairs(NxActorPairFilter *pairs, NxU32 count);
};
} // namespace Physics
