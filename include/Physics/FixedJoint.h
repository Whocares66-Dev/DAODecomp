#pragma once
#include "Physics/Joint.h"

namespace Physics
{
}

namespace Physics
{
class FixedJoint : public Physics::Joint
{
  public:
    FixedJoint(NxJoint *owner) : Physics::Joint(owner)
    {
    }
    virtual ~FixedJoint()
    {
    }
    FixedJoint *ScalarDelete(unsigned char flags);
};
} // namespace Physics
