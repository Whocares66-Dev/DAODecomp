#pragma once
#include "Physics/Joint.h"

namespace Physics
{
}

namespace Physics
{
class PrismaticJoint : public Physics::Joint
{
  public:
    explicit PrismaticJoint(NxJoint *owner) : Joint(owner)
    {
    }
    virtual ~PrismaticJoint()
    {
    }
    PrismaticJoint *ScalarDelete(unsigned char flags);
};
} // namespace Physics
