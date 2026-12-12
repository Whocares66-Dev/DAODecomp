#pragma once
#include "Physics/Joint.h"

namespace Physics
{
class PulleyJoint : public Physics::Joint
{
  public:
    explicit PulleyJoint(NxJoint *owner) : Joint(owner)
    {
    }
    virtual ~PulleyJoint()
    {
    }
};
} // namespace Physics
