#pragma once
#include "Physics/Joint.h"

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
};
} // namespace Physics
