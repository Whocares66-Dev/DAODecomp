#pragma once

#include "Physics/JointPrototype.h"

namespace GraphicsStructures
{
class PHYToBlueprintBuilder;
}

namespace Physics
{

class PulleyJointPrototype : public JointPrototype
{
  public:
    PulleyJointPrototype();                             // 0x00832920
    PulleyJointPrototype(const ECBase::ECString &name); // 0x008329B0
    virtual ~PulleyJointPrototype()
    {
    } // 0x00832980 (scalar deleting destructor)
    virtual void GetMemoryFootprint(int *size, int *other); // 0x008323E0 (folded)
    virtual void *CreateJoint(ActorRef *a, ActorRef *b);    // 0x00835D40
    virtual PulleyJointPrototype *Clone();                  // 0x00833250
    unsigned int GetFlags() const;                          // 0x00830D40

  private:
    friend class GraphicsStructures::PHYToBlueprintBuilder;

    struct Motor
    {
        float velocity;
        float maxForce;
        bool freeSpin;
    };

    JointVec3 pulleyA;
    JointVec3 pulleyB;
    float distance;
    float stiffness;
    float ratio;
    unsigned int flags;
    Motor motor;
};

} // namespace Physics
