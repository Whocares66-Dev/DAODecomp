#include "Physics/D6JointPrototype.h"
#include <intrin.h>
#include <limits>

#pragma intrinsic(_ReadWriteBarrier)

extern float DAT_00B2740C;

namespace Physics {

static const float s_infinity = std::numeric_limits<float>::infinity();

// Called after the drive members and position have been constructed, before orientation.
// The two constructors schedule the zero stores differently.
__forceinline void D6JointPrototype::InitializeDrives(D6JointPrototype* __restrict p, bool named)
{
    static_cast<volatile float&>(p->xDrive.spring) = 0.0f;
    static_cast<volatile float&>(p->xDrive.damping) = 0.0f;
    p->xDrive.type = 0;
    p->xDrive.forceLimit = s_infinity;
    p->yDrive.type = 0;
    static_cast<volatile float&>(p->yDrive.spring) = 0.0f;
    static_cast<volatile float&>(p->yDrive.damping) = 0.0f;
    p->yDrive.forceLimit = s_infinity;
    p->zDrive.type = 0;
    static_cast<volatile float&>(p->zDrive.spring) = 0.0f;
    static_cast<volatile float&>(p->zDrive.damping) = 0.0f;
    p->zDrive.forceLimit = s_infinity;
    p->swingDrive.type = 0;
    static_cast<volatile float&>(p->swingDrive.spring) = 0.0f;
    static_cast<volatile float&>(p->swingDrive.damping) = 0.0f;
    p->swingDrive.forceLimit = s_infinity;
    if (named) {
        p->twistDrive.type = 0;
        p->twistDrive.spring = 0.0f;
        p->twistDrive.damping = 0.0f;
    } else {
        p->twistDrive.type = 0;
        static_cast<volatile float&>(p->twistDrive.spring) = 0.0f;
        static_cast<volatile float&>(p->twistDrive.damping) = 0.0f;
    }
    p->twistDrive.forceLimit = s_infinity;
    p->slerpDrive.type = 0;
    if (named) {
        p->slerpDrive.spring = 0.0f;
        p->slerpDrive.damping = 0.0f;
    } else {
        static_cast<volatile float&>(p->slerpDrive.spring) = 0.0f;
        static_cast<volatile float&>(p->slerpDrive.damping) = 0.0f;
    }
    p->slerpDrive.forceLimit = s_infinity;
    static_cast<volatile float&>(p->drivePosition.x) = 0.0f;
    static_cast<volatile float&>(p->drivePosition.y) = 0.0f;
    static_cast<volatile float&>(p->drivePosition.z) = 0.0f;
}

// FUNCTION: 0x00830D00
unsigned int D6JointPrototype::GetFlags()
{
    int flags = field_0x1C0;
    if (flags == 1)
        return 1;
    return ((flags != 2) - 1) & 2;
}

// FUNCTION: 0x008324B0
D6JointPrototype::D6JointPrototype()
    : xMotion(2), yMotion(2), zMotion(2), swing1Motion(2), swing2Motion(2), twistMotion(2),
      driveOrientation((InitializeDrives(this, false), true))
{
    static_cast<volatile int&>(projectionMode) = 0;
    static_cast<volatile float&>(projectionDistance) = 0.1f;
    static_cast<volatile int&>(field_0x1C0) = -1;
    static_cast<volatile float&>(projectionAngle) = DAT_00B2740C;
    static_cast<volatile float&>(gearRatio) = 1.0f;
}

// FUNCTION: 0x00832650
void D6JointPrototype::GetMemoryFootprint(int* size, int* other)
{
    *size = sizeof(*this);
    *other = 0;
}

// Emitted by VC8 with the vftable.
// FUNCTION: 0x00832670 Physics::D6JointPrototype::`scalar deleting destructor'

// FUNCTION: 0x008326A0
D6JointPrototype::D6JointPrototype(const ECBase::ECString& name)
    : JointPrototype(name), driveOrientation((InitializeDrives(this, true), true))
{
    static_cast<volatile int&>(xMotion) = 2;
    static_cast<volatile float&>(projectionDistance) = 0.1f;
    static_cast<volatile int&>(yMotion) = 2;
    double limit = DAT_00B2740C;
    static_cast<volatile int&>(zMotion) = 2;
    static_cast<volatile float&>(projectionAngle) = static_cast<float>(limit);
    static_cast<volatile int&>(swing1Motion) = 2;
    _ReadWriteBarrier();
    static_cast<volatile int&>(swing2Motion) = 2;
    static_cast<volatile int&>(twistMotion) = 2;
    static_cast<volatile float&>(gearRatio) = 1.0f;
    static_cast<volatile int&>(projectionMode) = 0;
    static_cast<volatile int&>(field_0x1C0) = -1;
}

// FUNCTION: 0x00832D80
D6JointPrototype* D6JointPrototype::Clone()
{
    D6JointPrototype* dest = new D6JointPrototype(L"");
    CopyCommonFieldsTo(dest);
    dest->xMotion = xMotion;
    dest->yMotion = yMotion;
    dest->zMotion = zMotion;
    dest->swing1Motion = swing1Motion;
    dest->swing2Motion = swing2Motion;
    dest->twistMotion = twistMotion;
    dest->linearLimit = linearLimit;
    dest->swing1Limit = swing1Limit;
    dest->swing2Limit = swing2Limit;
    dest->twistLow = twistLow;
    dest->twistHigh = twistHigh;
    dest->xDrive = xDrive;
    dest->yDrive = yDrive;
    dest->zDrive = zDrive;
    dest->swingDrive = swingDrive;
    dest->twistDrive = twistDrive;
    dest->slerpDrive = slerpDrive;
    dest->drivePosition.v = drivePosition.v;
    dest->driveOrientation.x = driveOrientation.x;
    dest->driveOrientation.y = driveOrientation.y;
    dest->driveOrientation.z = driveOrientation.z;
    dest->driveOrientation.w = driveOrientation.w;
    dest->driveLinearVelocity = driveLinearVelocity;
    dest->driveAngularVelocity = driveAngularVelocity;
    dest->projectionMode = projectionMode;
    dest->projectionDistance = projectionDistance;
    dest->projectionAngle = projectionAngle;
    dest->gearRatio = gearRatio;
    dest->field_0x1C0 = field_0x1C0;
    // The executable repeats the assignment to the same inherited string.
    dest->name = name;
    dest->name = name;
    dest->name = name;
    dest->name = name;
    return dest;
}

}
