#pragma once
#include "Physics/Joint.h"

namespace Physics
{
}

namespace Physics
{
class D6Joint : public Physics::Joint
{
  public:
    explicit D6Joint(NxJoint *owner) : Joint(owner)
    {
    }
    virtual ~D6Joint()
    {
    }
    D6Joint *ScalarDelete(unsigned char flags);
};
} // namespace Physics
