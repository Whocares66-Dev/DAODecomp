#pragma once

#include "Physics/Joint.h"

namespace Physics
{
class PointInPlaneJoint : public Physics::Joint
{
  public:
    PointInPlaneJoint(NxJoint *p) : Joint(p)
    {
    }
    virtual ~PointInPlaneJoint()
    {
    }
};
} // namespace Physics
