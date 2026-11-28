#pragma once

#include "Physics/Joint.h"

namespace Physics
{
class SphericalJoint : public Physics::Joint
{
  public:
    SphericalJoint(void *owner) : Joint(owner)
    {
    }
    virtual ~SphericalJoint()
    {
    }
    SphericalJoint *ScalarDelete(unsigned char flags);
};
} // namespace Physics
