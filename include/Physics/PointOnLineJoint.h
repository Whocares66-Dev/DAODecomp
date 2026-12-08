#pragma once
#include "Physics/Joint.h"

namespace Physics
{
}

namespace Physics
{
class PointOnLineJoint : public Physics::Joint
{
  public:
    PointOnLineJoint(NxJoint *owner) : Joint(owner)
    {
    }
    virtual ~PointOnLineJoint()
    {
    }
    PointOnLineJoint *ScalarDelete(unsigned char flags);
};
} // namespace Physics
