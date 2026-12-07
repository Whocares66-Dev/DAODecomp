#pragma once
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "Physics/JointPrototype.h"

namespace GraphicsStructures
{
class PHYToBlueprintBuilder;
}

namespace Physics
{

// Executable RTTI declares a struct derived from JointPrototype.
// Vftable 0x00B274D8, with four slots and a 0x1D0-byte object.
struct D6JointPrototype : public JointPrototype
{
  public:
    D6JointPrototype();                                      // 0x008324B0
    explicit D6JointPrototype(const ECBase::ECString &name); // 0x008326A0
    virtual ~D6JointPrototype()
    {
    } // 0x00832670, scalar deleting destructor
    virtual void GetMemoryFootprint(int *size, int *other) // 0x00832650
    {
        *size = sizeof(*this);
        *other = 0;
    }
    virtual void *CreateJoint(ActorRef *a, ActorRef *b); // 0x008362B0
    virtual D6JointPrototype *Clone();                   // 0x00832D80
    unsigned int GetFlags();                             // 0x00830D00

  private:
    friend class GraphicsStructures::PHYToBlueprintBuilder;

    struct SoftLimit
    {
        float value, restitution, spring, damping;
    };
    struct Drive
    {
        volatile unsigned int type;
        float spring, damping;
        volatile float forceLimit;
    };

    static __forceinline void InitializeDrives(D6JointPrototype *__restrict prototype, bool named);

    int xMotion, yMotion, zMotion, swing1Motion, swing2Motion,
        twistMotion;                                                      // +0xA0
    SoftLimit linearLimit, swing1Limit, swing2Limit, twistLow, twistHigh; // +0xB8
    Drive xDrive, yDrive, zDrive, swingDrive, twistDrive, slerpDrive;     // +0x108
    Math::Vector4f drivePosition;                                         // +0x170
    Math::VectorUA4f driveOrientation;                                    // +0x180
    JointVec3 driveLinearVelocity, driveAngularVelocity;                  // +0x190
    int projectionMode;                                                   // +0x1B0
    float projectionDistance, projectionAngle, gearRatio;                 // +0x1B4
    int flags;
};

} // namespace Physics
