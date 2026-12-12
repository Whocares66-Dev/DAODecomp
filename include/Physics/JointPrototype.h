#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
#include "Math/Vector3f.h"

namespace Physics
{
class PhysicsActor;
class Joint;
// A joint's motor (revolute and pulley prototypes): ToNxMotorDesc 0x00837880
// reads velocity and maxForce as floats at +0x0/+0x4 and freeSpin as a byte at
// +0x8 into NxMotorDesc's velTarget, maxForce and freeSpin.
struct JointMotor
{
    float velocity; // +0x0
    float maxForce; // +0x4
    bool freeSpin;  // +0x8
};

struct JointPrototype : public Graphics::IMemoryFootprint
{
  public:
    JointPrototype();                             // 0x00832170
    JointPrototype(const ECBase::ECString &name); // 0x00832270
    virtual ~JointPrototype();
    virtual void GetMemoryFootprint(int *size, int *other) = 0;
    virtual Joint *CreateJoint(PhysicsActor *, PhysicsActor *) = 0;
    virtual JointPrototype *Clone() = 0;
    void CopyCommonFieldsTo(JointPrototype *dest);

    Vector3f localNormalA, localNormalB; // +0x10, +0x20
    Vector3f localAxisA, localAxisB;     // +0x30, +0x40
    Vector3f localAnchorA, localAnchorB; // +0x50, +0x60
    float maxForce, maxTorque;
    bool collisionEnabled;
    ECBase::ECString name;
};
} // namespace Physics
