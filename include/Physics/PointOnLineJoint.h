#pragma once
#include "Physics/Joint.h"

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
};
} // namespace Physics
