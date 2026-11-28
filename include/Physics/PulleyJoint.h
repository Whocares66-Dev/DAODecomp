#pragma once
#include "Physics/Joint.h"

namespace Physics
{
}

namespace Physics
{
class PulleyJoint : public Physics::Joint
{
  public:
    explicit PulleyJoint(void *owner) : Joint(owner)
    {
    }
    virtual ~PulleyJoint()
    {
    }
    PulleyJoint *ScalarDelete(unsigned char flags);
};
} // namespace Physics
