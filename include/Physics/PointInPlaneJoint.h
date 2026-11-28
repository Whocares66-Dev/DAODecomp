#pragma once

#include "Physics/Joint.h" // verified class header (tools/adopt.py)

namespace Physics
{
class PointInPlaneJoint : public Physics::Joint
{
  public:
    PointInPlaneJoint(void *p) : Joint(p)
    {
    }
    virtual ~PointInPlaneJoint()
    {
    }
    PointInPlaneJoint *ScalarDelete(unsigned char flags);
};
} // namespace Physics
