#pragma once

#include "Physics/Joint.h"

namespace Physics
{
class SphericalJoint : public Physics::Joint
{
  public:
    SphericalJoint(NxJoint *owner) : Joint(owner)
    {
    }
    virtual ~SphericalJoint()
    {
    }
};
} // namespace Physics
