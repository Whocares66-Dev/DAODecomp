#pragma once
#include "Physics/JointPrototype.h"
#include "Math/Vector3.h"

namespace GraphicsStructures
{
class PHYToBlueprintBuilder;
}

namespace Physics
{
class RevoluteJointPrototype : public JointPrototype
{
  public:
    RevoluteJointPrototype();                                      // 0x00832370
    explicit RevoluteJointPrototype(const ECBase::ECString &name); // 0x00832430
    virtual ~RevoluteJointPrototype()
    {
    } // 0x00832400 (scalar deleting destructor)
    virtual void GetMemoryFootprint(int *size, int *other) // 0x008323E0 (folded)
    {
        *size = sizeof(*this);
        *other = 0;
    }
    virtual void *CreateJoint(ActorRef *a, ActorRef *b); // 0x00834230
    virtual RevoluteJointPrototype *Clone();             // 0x00833370
    unsigned int GetFlags();                             // 0x00830D20

  private:
    friend class GraphicsStructures::PHYToBlueprintBuilder;

    struct Limit
    {
        float value, restitution, hardness;
        __forceinline Limit() : value(0.0f), restitution(0.0f), hardness(1.0f)
        {
        }
    };

    Limit lowLimit, highLimit; // +0xA0, +0xAC
    struct Motor
    {
        float velocity, maxForce;
        bool freeSpin;
    } motor;                                   // +0xB8
    Vector3 spring;                            // +0xC4
    float projectionDistance, projectionAngle; // +0xD0, +0xD4
    struct Options
    {
        unsigned int flags;
        int projectionMode;
        __forceinline Options() : flags(0), projectionMode(0)
        {
        }
    } options; // +0xD8
};
} // namespace Physics
