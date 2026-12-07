#pragma once

#include "Physics/JointPrototype.h"

namespace GraphicsStructures
{
class PHYToBlueprintBuilder;
}

namespace Physics
{

class SphericalJointPrototype : public JointPrototype
{
  public:
    SphericalJointPrototype();                             // 0x00832A10
    SphericalJointPrototype(const ECBase::ECString &name); // 0x00832B20
    virtual ~SphericalJointPrototype()
    {
    } // 0x00832AF0 scalar deleting destructor

    unsigned int GetFlags();                               // 0x00830CF0
    virtual void GetMemoryFootprint(int *size, int *extra) // 0x00832AD0
    {
        *size = sizeof(*this);
        *extra = 0;
    }
    virtual void *CreateJoint(ActorRef *a, ActorRef *b); // 0x00833A70
    virtual JointPrototype *Clone();                     // 0x008334E0

  private:
    friend class GraphicsStructures::PHYToBlueprintBuilder;

    struct Limit
    {
        Limit();
        Limit(float value, float restitution, float hardness);

        float value;
        float restitution;
        float hardness;
    };

    struct TwistSettings
    {
        TwistSettings();
        explicit TwistSettings(float distance);

        float projectionDistance;
        Limit low;
        Limit high;
    };

    struct Spring
    {
        float spring;
        float damper;
        float targetValue;
    };

    struct Springs
    {
        Springs();

        Spring twist;
        Spring swing;
        Spring joint;
    };

    JointVec3 swingAxis; // +0xA0
    TwistSettings twist; // +0xB0
    Limit swingLimit;    // +0xCC
    Springs springs;     // +0xD8
    unsigned int flags;  // +0xFC
    int projectionMode;  // +0x100
};

} // namespace Physics
