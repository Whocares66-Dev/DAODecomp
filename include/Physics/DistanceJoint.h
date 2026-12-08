#pragma once
#include "Physics/Joint.h"

namespace Physics
{
}

namespace Physics
{
class DistanceJoint : public Physics::Joint
{
  public:
    explicit DistanceJoint(NxJoint *owner) : Joint(owner)
    {
    }
    virtual ~DistanceJoint()
    {
    }
    DistanceJoint *ScalarDelete(unsigned char flags);
};
} // namespace Physics
