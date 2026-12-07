// The original translation unit of the object 0x005AED20..0x005B0580 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#ifndef WIN32
#define WIN32
#endif
#include <new>
#include <xmmintrin.h>
#include "dao_vc8_intrin.h"
#include "VC8StringOperations.h"
#include "GraphicsStructures/PHYToBlueprintBuilder.h"
#include "GraphicsStructures/Object.h"
#include "Physics/ShapePrototype.h"
#include "Physics/BoxShapePrototype.h"
#include "Physics/CapsuleShapePrototype.h"
#include "Physics/ConvexShapePrototype.h"
#include "Physics/MeshShapePrototype.h"
#include "Physics/MemoryStream.h"
#include "Physics/SphereShapePrototype.h"
#include "Physics/RigidBodyPrototype.h"
#include "Physics/JointPrototype.h"
#include "Physics/D6JointPrototype.h"
#include "Physics/FixedJointPrototype.h"
#include "Physics/PointInPlaneJointPrototype.h"
#include "Physics/PointOnLineJointPrototype.h"
#include "Physics/PrismaticJointPrototype.h"
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Quaternion.h"
#include "Math/Vector3.h"
#include "Math/Matrix4x4f.h"
#include "Math/VectorUA4f.h"
#pragma intrinsic(_ReadWriteBarrier)

template <> void ECBase::PoolString::resize(ECBase::PoolString::size_type);

template __declspec(noinline) void std::vector<unsigned int>::resize(size_type);

template <> void std::vector<Physics::RigidBodyPrototype *>::push_back(Physics::RigidBodyPrototype *const &);

template <> ECBase::ECDynArray<unsigned int>::~ECDynArray() throw();

template <>
GraphicsStructures::ObjectBlueprint *Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint>::Get();

namespace Physics
{
void __stdcall CopyJointLimitSoftDesc(float *dest, float *src);

void __stdcall CopyJointSpringDesc(float *dest, float *src);

} // namespace Physics

class Axis3
{
  public:
    float x, y, z, w;
    Axis3(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
    __forceinline operator const float *() const
    {
        return &x;
    }
};

class __declspec(align(16)) AlignedQuaternion : public Quaternion
{
  public:
    AlignedQuaternion()
    {
    }
    ~AlignedQuaternion()
    {
    }
};

// From
// src/Physics/0x005AED20_GraphicsStructures_PHYToBlueprintBuilder_GetXml.cpp
// FUNCTION: 0x005AED20
void GraphicsStructures::PHYToBlueprintBuilder::GetXml(ECBase::ECString *outWString)
{
    outWString->resize(0);
}

// From
// src/Physics/0x005AED30_GraphicsStructures_PHYToBlueprintBuilder_BeginCollisionObject.cpp
// FUNCTION: 0x005AED30
void GraphicsStructures::PHYToBlueprintBuilder::BeginCollisionObject()
{
    rigidBody = new Physics::RigidBodyPrototype();
}

// From
// src/Physics/0x005AEDB0_GraphicsStructures_PHYToBlueprintBuilder_BeginShape.cpp
// FUNCTION: 0x005AEDB0
void GraphicsStructures::PHYToBlueprintBuilder::BeginShape()
{
    shapeType = -1;
}

// From
// src/Physics/0x005AEDC0_GraphicsStructures_PHYToBlueprintBuilder_SetShapePose.cpp
// FUNCTION: 0x005AEDC0
void GraphicsStructures::PHYToBlueprintBuilder::SetShapePose(const Math::Vector4f *position, const Quaternion *rotation)
{
    if (shape)
        shape->SetPose(*reinterpret_cast<const IntVec4 *>(position), *reinterpret_cast<const Math::Vec4a *>(rotation));
}

// From
// src/Physics/0x005AEDD0_GraphicsStructures_PHYToBlueprintBuilder_SetShapeCookedData.cpp
// FUNCTION: 0x005AEDD0
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeCookedData(Physics::MemoryStream *cookedStream)
{
    if (shape != 0)
    {
        switch (shapeType)
        {
        case 4:
            static_cast<Physics::MeshShapePrototype *>(shape)->SetMesh((const void *)cookedStream);
            return;
        case 5:
            static_cast<Physics::MeshShapePrototype *>(shape)->SetMesh(cookedStream);
            return;
        }
        if (cookedStream != 0)
        {
            delete cookedStream;
        }
        return;
    }
    if (cookedStream != 0)
    {
        delete cookedStream;
    }
}

// From
// src/Physics/0x005AEE20_GraphicsStructures_PHYToBlueprintBuilder_AddShape.cpp
// FUNCTION: 0x005AEE20
void GraphicsStructures::PHYToBlueprintBuilder::AddShape()
{
    rigidBody->AddShape(shape);
    shape = 0;
    shapeType = -1;
}

// From
// src/Physics/0x005AEE40_GraphicsStructures_PHYToBlueprintBuilder_CancelShape.cpp
// FUNCTION: 0x005AEE40
void GraphicsStructures::PHYToBlueprintBuilder::CancelShape()
{
    if (shape)
    {
        delete shape;
        shape = 0;
    }
    shapeType = -1;
}

// From
// src/Physics/0x005AEE70_GraphicsStructures_PHYToBlueprintBuilder_BeginJoint.cpp
// FUNCTION: 0x005AEE70
void GraphicsStructures::PHYToBlueprintBuilder::BeginJoint()
{
    jointType = -1;
}

// From
// src/Physics/0x005AEE80_GraphicsStructures_PHYToBlueprintBuilder_AddJoint.cpp
// FUNCTION: 0x005AEE80
void GraphicsStructures::PHYToBlueprintBuilder::AddJoint()
{
    rigidBody->AddJoint(joint);
    joint = 0;
    jointType = -1;
}

// From
// src/Physics/0x005AEEA0_GraphicsStructures_PHYToBlueprintBuilder_CancelJoint.cpp
// FUNCTION: 0x005AEEA0
void GraphicsStructures::PHYToBlueprintBuilder::CancelJoint()
{
    if (joint != 0)
    {
        delete joint;
        joint = 0;
    }
    jointType = -1;
}

// From
// src/Physics/0x005AEED0_GraphicsStructures_PHYToBlueprintBuilder_SetD6LinearMotion.cpp
// FUNCTION: 0x005AEED0
void GraphicsStructures::PHYToBlueprintBuilder::SetD6LinearMotion(int a, int b, int c)
{
    if (joint != 0)
    {
        static_cast<Physics::D6JointPrototype *>(joint)->xMotion = a;
        static_cast<Physics::D6JointPrototype *>(joint)->yMotion = b;
        static_cast<Physics::D6JointPrototype *>(joint)->zMotion = c;
    }
}

// From
// src/Physics/0x005AEF00_GraphicsStructures_PHYToBlueprintBuilder_SetD6SwingMotion.cpp
// FUNCTION: 0x005AEF00
void GraphicsStructures::PHYToBlueprintBuilder::SetD6SwingMotion(int a, int b)
{
    if (joint != 0)
    {
        static_cast<Physics::D6JointPrototype *>(joint)->swing1Motion = a;
        static_cast<Physics::D6JointPrototype *>(joint)->swing2Motion = b;
    }
}

// From
// src/Physics/0x005AEF30_GraphicsStructures_PHYToBlueprintBuilder_SetD6TwistMotionOrDistanceFlags.cpp
// FUNCTION: 0x005AEF30
void GraphicsStructures::PHYToBlueprintBuilder::SetD6TwistMotionOrDistanceFlags(unsigned int motion)
{
    if (joint)
        static_cast<Physics::D6JointPrototype *>(joint)->twistMotion = motion;
}

// Folded with SetD6TwistMotionOrDistanceFlags (0x005AEF30).
void GraphicsStructures::PHYToBlueprintBuilder::SetDistanceFlags(unsigned int flags)
{
    if (joint)
        static_cast<Physics::DistanceJointPrototype *>(joint)->flags = flags;
}

// From
// src/Physics/0x005AEF50_GraphicsStructures_PHYToBlueprintBuilder_SetD6Drive.cpp
// FUNCTION: 0x005AEF50
void GraphicsStructures::PHYToBlueprintBuilder::SetD6Drive(unsigned int index, unsigned int driveType, float spring,
                                                           float damping, float forceLimit)
{
    if (joint != 0)
    {
        Physics::D6JointPrototype *prototype = static_cast<Physics::D6JointPrototype *>(joint);
        Physics::D6JointPrototype::Drive *d;
        switch (index)
        {
        case 0:
            d = &prototype->xDrive;
            break;
        case 1:
            d = &prototype->yDrive;
            break;
        case 2:
            d = &prototype->zDrive;
            break;
        case 3:
            d = &prototype->swingDrive;
            break;
        case 4:
            d = &prototype->twistDrive;
            break;
        case 5:
            d = &prototype->slerpDrive;
            break;
        default:
            return;
        }
        d->spring = spring;
        d->type = driveType;
        d->damping = damping;
        d->forceLimit = forceLimit;
    }
}

// From
// src/Physics/0x005AEFD0_GraphicsStructures_PHYToBlueprintBuilder_SetD6Projection.cpp
// FUNCTION: 0x005AEFD0
void GraphicsStructures::PHYToBlueprintBuilder::SetD6Projection(unsigned int projectionMode, float distance,
                                                                float angle)
{
    if (joint)
    {
        static_cast<Physics::D6JointPrototype *>(joint)->projectionMode = projectionMode;
        static_cast<Physics::D6JointPrototype *>(joint)->projectionDistance = distance;
        static_cast<Physics::D6JointPrototype *>(joint)->projectionAngle = angle;
    }
}

// From
// src/Physics/0x005AF000_GraphicsStructures_PHYToBlueprintBuilder_SetD6GearRatio.cpp
// FUNCTION: 0x005AF000
void GraphicsStructures::PHYToBlueprintBuilder::SetD6GearRatio(float gearRatio)
{
    if (joint)
        static_cast<Physics::D6JointPrototype *>(joint)->gearRatio = gearRatio;
}

// From
// src/Physics/0x005AF020_GraphicsStructures_PHYToBlueprintBuilder_SetD6Flags.cpp
// FUNCTION: 0x005AF020
void GraphicsStructures::PHYToBlueprintBuilder::SetD6Flags(int value)
{
    if (joint)
        static_cast<Physics::D6JointPrototype *>(joint)->flags = value;
}

// From
// src/Physics/0x005AF040_GraphicsStructures_PHYToBlueprintBuilder_SetDistanceLimits.cpp
// FUNCTION: 0x005AF040
void GraphicsStructures::PHYToBlueprintBuilder::SetDistanceLimits(float a, float b)
{
    if (joint != 0)
    {
        static_cast<Physics::DistanceJointPrototype *>(joint)->minDistance = a;
        static_cast<Physics::DistanceJointPrototype *>(joint)->maxDistance = b;
    }
}

// From
// src/Physics/0x005AF070_GraphicsStructures_PHYToBlueprintBuilder_SetPulleyDistance.cpp
// FUNCTION: 0x005AF070
void GraphicsStructures::PHYToBlueprintBuilder::SetPulleyDistance(float distance)
{
    if (joint)
        static_cast<Physics::PulleyJointPrototype *>(joint)->distance = distance;
}

// From
// src/Physics/0x005AF090_GraphicsStructures_PHYToBlueprintBuilder_SetPulleyStiffness.cpp
// FUNCTION: 0x005AF090
void GraphicsStructures::PHYToBlueprintBuilder::SetPulleyStiffness(float v)
{
    if (joint)
        static_cast<Physics::PulleyJointPrototype *>(joint)->stiffness = v;
}

// From
// src/Physics/0x005AF0B0_GraphicsStructures_PHYToBlueprintBuilder_SetPulleyRatio.cpp
// FUNCTION: 0x005AF0B0
void GraphicsStructures::PHYToBlueprintBuilder::SetPulleyRatio(float ratio)
{
    if (joint)
        static_cast<Physics::PulleyJointPrototype *>(joint)->ratio = ratio;
}

// From
// src/Physics/0x005AF0D0_GraphicsStructures_PHYToBlueprintBuilder_SetPulleyMotor.cpp
// FUNCTION: 0x005AF0D0
void GraphicsStructures::PHYToBlueprintBuilder::SetPulleyMotor(float velocityTarget, float maxForce, bool freeSpin)
{
    if (joint)
    {
        static_cast<Physics::PulleyJointPrototype *>(joint)->motor.velocity = velocityTarget;
        static_cast<Physics::PulleyJointPrototype *>(joint)->motor.maxForce = maxForce;
        static_cast<Physics::PulleyJointPrototype *>(joint)->motor.freeSpin = freeSpin;
    }
}

// From
// src/Physics/0x005AF100_GraphicsStructures_PHYToBlueprintBuilder_SetPulleyFlags.cpp
// FUNCTION: 0x005AF100
void GraphicsStructures::PHYToBlueprintBuilder::SetPulleyFlags(unsigned int flags)
{
    if (joint)
        static_cast<Physics::PulleyJointPrototype *>(joint)->flags = flags;
}

// From
// src/Physics/0x005AF120_GraphicsStructures_PHYToBlueprintBuilder_SetRevoluteProjection.cpp
// FUNCTION: 0x005AF120
void GraphicsStructures::PHYToBlueprintBuilder::SetRevoluteProjection(int mode, float a, float b)
{
    if (joint)
    {
        static_cast<Physics::RevoluteJointPrototype *>(joint)->options.projectionMode = mode;
        static_cast<Physics::RevoluteJointPrototype *>(joint)->projectionDistance = a;
        static_cast<Physics::RevoluteJointPrototype *>(joint)->projectionAngle = b;
    }
}

// From
// src/Physics/0x005AF150_GraphicsStructures_PHYToBlueprintBuilder_SetRevoluteMotor.cpp
// FUNCTION: 0x005AF150
void GraphicsStructures::PHYToBlueprintBuilder::SetRevoluteMotor(float velocityTarget, float maxForce, bool freeSpin)
{
    if (joint != 0)
    {
        static_cast<Physics::RevoluteJointPrototype *>(joint)->motor.velocity = velocityTarget;
        static_cast<Physics::RevoluteJointPrototype *>(joint)->motor.maxForce = maxForce;
        static_cast<Physics::RevoluteJointPrototype *>(joint)->motor.freeSpin = freeSpin;
    }
}

// From
// src/Physics/0x005AF180_GraphicsStructures_PHYToBlueprintBuilder_SetRevoluteFlags.cpp
// FUNCTION: 0x005AF180
void GraphicsStructures::PHYToBlueprintBuilder::SetRevoluteFlags(unsigned flags)
{
    if (joint)
        static_cast<Physics::RevoluteJointPrototype *>(joint)->options.flags = flags;
}

// From
// src/Physics/0x005AF1A0_GraphicsStructures_PHYToBlueprintBuilder_SetSphericalProjectionMode.cpp
// FUNCTION: 0x005AF1A0
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalProjectionMode(float value, int mode)
{
    if (joint != 0)
    {
        static_cast<Physics::SphericalJointPrototype *>(joint)->twist.projectionDistance = value;
        static_cast<Physics::SphericalJointPrototype *>(joint)->projectionMode = mode;
    }
}

// From
// src/Physics/0x005AF1D0_GraphicsStructures_PHYToBlueprintBuilder_SetSphericalFlags.cpp
// FUNCTION: 0x005AF1D0
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalFlags(unsigned flags)
{
    if (joint)
        static_cast<Physics::SphericalJointPrototype *>(joint)->flags = flags;
}

namespace Physics
{
// From src/Physics/0x005AF1F0_Physics_JointPrototype_JointPrototype.cpp
// FUNCTION: 0x005AF1F0
JointPrototype::~JointPrototype()
{
}

// The compiler's scalar deleting destructor, emitted with the vftable in this
// file.
// FUNCTION: 0x005AF250 Physics::JointPrototype::`scalar deleting destructor'

// FUNCTION: 0x005AF270
Physics::FixedJointPrototype::FixedJointPrototype()
{
}

// FUNCTION: 0x005AF290
void JointPrototype::GetMemoryFootprint(int *size, int *second)
{
    *size = sizeof(*this);
    *second = 0;
}

// The executable folds these overrides into JointPrototype::GetMemoryFootprint.
void FixedJointPrototype::GetMemoryFootprint(int *size, int *other)
{
    *size = sizeof(*this);
    *other = 0;
}

void PointInPlaneJointPrototype::GetMemoryFootprint(int *size, int *other)
{
    *size = sizeof(*this);
    *other = 0;
}

void PointOnLineJointPrototype::GetMemoryFootprint(int *size, int *other)
{
    *size = sizeof(*this);
    *other = 0;
}

void PrismaticJointPrototype::GetMemoryFootprint(int *size, int *other)
{
    *size = sizeof(*this);
    *other = 0;
}

// The compiler's scalar deleting destructor, emitted with the vftable in this
// file.
// FUNCTION: 0x005AF2B0 Physics::FixedJointPrototype::`scalar deleting destructor'

} // namespace Physics

// FUNCTION: 0x005AF2E0
Physics::PointInPlaneJointPrototype::PointInPlaneJointPrototype()
{
}

// The compiler's scalar deleting destructor, emitted with the vftable in this
// file.
// FUNCTION: 0x005AF300 Physics::PointInPlaneJointPrototype::`scalar deleting destructor'

// FUNCTION: 0x005AF330
Physics::PointOnLineJointPrototype::PointOnLineJointPrototype()
{
}

// The compiler's scalar deleting destructor, emitted with the vftable in this
// file.
// FUNCTION: 0x005AF350 Physics::PointOnLineJointPrototype::`scalar deleting destructor'

inline Physics::PrismaticJointPrototype::~PrismaticJointPrototype()
{
}

// FUNCTION: 0x005AF380
Physics::PrismaticJointPrototype::PrismaticJointPrototype() : JointPrototype()
{
}

// From src/Physics/0x005AF3D0_Physics_BoxShapePrototype_BoxShapePrototype.cpp
// FUNCTION: 0x005AF3D0
Physics::BoxShapePrototype::BoxShapePrototype()
    : Physics::ShapePrototype(2, Vec4f(0.0f, 0.0f, 0.0f, 1.0f), Vec4f(0.0f, 0.0f, 0.0f, 1.0f))
{
    float *dims = reinterpret_cast<float *>(&this->vec0E0);
    dims[0] = 1.0f;
    dims[1] = 1.0f;
    dims[2] = 1.0f;
}

// From
// src/Physics/0x005AF440_Physics_CapsuleShapePrototype_CapsuleShapePrototype.cpp
// FUNCTION: 0x005AF440
Physics::CapsuleShapePrototype::CapsuleShapePrototype()
    : ShapePrototype(3, Vec4f(0.0f, 0.0f, 1.5f, 1.0f),
                     *reinterpret_cast<const Vec4f *>(
                         AlignedQuaternion().FromAxisAngle(Axis3(1.0f, 0.0f, 0.0f), s_capsuleAxisRotation)))
{
    radius = 1.0f;
    height = 1.0f;
}

const float Physics::CapsuleShapePrototype::s_capsuleAxisRotation = -1.5707964f;

// Folded with Physics::BoxShapePrototype::GetMemoryFootprint (0x0052D490).
void Physics::CapsuleShapePrototype::GetMemoryFootprint(int *size, int *extra)
{
    *size = 0xf0;
    *extra = 0;
}

// From
// src/Physics/0x005AF4C0_Physics_SphereShapePrototype_SphereShapePrototype.cpp
// FUNCTION: 0x005AF4C0
Physics::SphereShapePrototype::SphereShapePrototype() : ShapePrototype(1, Vec4f(0, 0, 0, 1), Vec4f(0, 0, 0, 1))
{
    unkE0 = 1.0f;
}

// Folded with Physics::BoxShapePrototype::GetMemoryFootprint (0x0052D490).
void Physics::SphereShapePrototype::GetMemoryFootprint(int *size, int *extra)
{
    *size = 0xf0;
    *extra = 0;
}

// From
// src/Physics/0x005AF520_GraphicsStructures_PHYToBlueprintBuilder_SetObjectVolume.cpp
// FUNCTION: 0x005AF520
void GraphicsStructures::PHYToBlueprintBuilder::SetObjectVolume(float value)
{
    data.Get()->volume = value;
}

// From
// src/Physics/0x005AF540_GraphicsStructures_PHYToBlueprintBuilder_SetCollisionObjectDensity.cpp
// FUNCTION: 0x005AF540
void GraphicsStructures::PHYToBlueprintBuilder::SetCollisionObjectDensity(float density)
{
    rigidBody->density = density;
}

// From
// src/Physics/0x005AF550_GraphicsStructures_PHYToBlueprintBuilder_SetCollisionObjectVolume.cpp
// FUNCTION: 0x005AF550
void GraphicsStructures::PHYToBlueprintBuilder::SetCollisionObjectVolume(float volume)
{
    rigidBody->volume = volume;
}

// From
// src/Physics/0x005AF560_GraphicsStructures_PHYToBlueprintBuilder_SetCollisionObjectType.cpp
// FUNCTION: 0x005AF560
void GraphicsStructures::PHYToBlueprintBuilder::SetCollisionObjectType(int type)
{
    rigidBody->bodyType = type;
}

// From
// src/Physics/0x005AF570_GraphicsStructures_PHYToBlueprintBuilder_SetCollisionObjectCollisionGroup.cpp
// FUNCTION: 0x005AF570
void GraphicsStructures::PHYToBlueprintBuilder::SetCollisionObjectCollisionGroup(unsigned int group)
{
    rigidBody->collisionGroup = group;
}

// From
// src/Physics/0x005AF580_GraphicsStructures_PHYToBlueprintBuilder_SetShapeName.cpp
// FUNCTION: 0x005AF580
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeName(const wchar_t *wideName)
{
    if (shape != 0)
    {
        Physics::ShapePrototype *target;
        (target = shape)->name8 = wideName;
    }
}

// From
// src/Physics/0x005AF600_GraphicsStructures_PHYToBlueprintBuilder_SetShapeType.cpp
// FUNCTION: 0x005AF600
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeType(int type)
{
    shapeType = type;
    switch (type)
    {
    case 2:
        shape = new Physics::BoxShapePrototype();
        break;
    case 3:
        shape = new Physics::CapsuleShapePrototype();
        break;
    case 1:
        shape = new Physics::SphereShapePrototype();
        break;
    case 5:
        shape = new Physics::MeshShapePrototype();
        break;
    case 4:
        shape = new Physics::ConvexShapePrototype();
        break;
    }
}

// From
// src/Physics/0x005AF730_GraphicsStructures_PHYToBlueprintBuilder_SetShapeAllowEmitterSpawn.cpp
// FUNCTION: 0x005AF730
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeAllowEmitterSpawn(bool allow)
{
    if (shape)
        shape->allowEmitterSpawn = allow;
}

// From
// src/Physics/0x005AF750_GraphicsStructures_PHYToBlueprintBuilder_SetShapeRadius.cpp
// FUNCTION: 0x005AF750
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeRadius(float radius)
{
    if (shape)
    {
        switch (shapeType)
        {
        case 1:
            static_cast<Physics::SphereShapePrototype *>(shape)->radius = radius;
            break;
        case 3: {
            static_cast<Physics::CapsuleShapePrototype *>(shape)->radius = radius;
            Physics::CapsuleShapePrototype *capsule = static_cast<Physics::CapsuleShapePrototype *>(shape);
            Math::Vec4a v;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = capsule->height * 0.5f + radius;
            v.w = 1.0f;
            Math::Vec4a *dst = reinterpret_cast<Math::Vec4a *>(&capsule->v30);
            if (dst != &v)
            {
                *dst = v;
            }
            break;
        }
        }
    }
}

// From
// src/Physics/0x005AF7E0_GraphicsStructures_PHYToBlueprintBuilder_SetShapeHeight.cpp
// FUNCTION: 0x005AF7E0
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeHeight(float height)
{
    if (shape != 0 && shapeType == 3)
    {
        static_cast<Physics::CapsuleShapePrototype *>(shape)->height = height;
        Physics::CapsuleShapePrototype *capsule = static_cast<Physics::CapsuleShapePrototype *>(shape);
        Math::Vec4a v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = height * 0.5f + capsule->radius;
        v.w = 1.0f;
        Math::Vec4a *dst = reinterpret_cast<Math::Vec4a *>(&capsule->v30);
        if (dst != &v)
        {
            *dst = v;
        }
    }
}

// From
// src/Physics/0x005AF860_GraphicsStructures_PHYToBlueprintBuilder_SetShapeBoxDimensions.cpp
// FUNCTION: 0x005AF860
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeBoxDimensions(float x, float y, float z)
{
    if (shape != 0 && shapeType == 2)
    {
        float v[4];
        v[0] = x;
        v[1] = y;
        v[2] = z;
        static_cast<Physics::BoxShapePrototype *>(shape)->vec0E0 = *(__m128 *)v;
    }
}

// From
// src/Physics/0x005AF8A0_GraphicsStructures_PHYToBlueprintBuilder_SetShapeCollisionMask.cpp
// FUNCTION: 0x005AF8A0
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeCollisionMask(unsigned int maskBits0)
{
    if (shape)
        shape->collisionMask = maskBits0;
}

static __forceinline void SetMaterialName(GraphicsStructures::PHYToBlueprintBuilder *self, const ECBase::ECString &name)
{
    Physics::ShapePrototype *target = self->shape;
    target->name74 = name;
    target->b71 = true;
}

// From
// src/Physics/0x005AF8C0_GraphicsStructures_PHYToBlueprintBuilder_SetShapePhysicsMaterialName.cpp
// FUNCTION: 0x005AF8C0
void GraphicsStructures::PHYToBlueprintBuilder::SetShapePhysicsMaterialName(const wchar_t *wideName)
{
    if (shape != 0)
    {
        SetMaterialName(this, wideName);
    }
}

// From
// src/Physics/0x005AF940_GraphicsStructures_PHYToBlueprintBuilder_SetShapeVolume.cpp
// FUNCTION: 0x005AF940
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeVolume(float volume)
{
    if (shape)
        shape->volume = volume;
}

// From
// src/Physics/0x005AF960_GraphicsStructures_PHYToBlueprintBuilder_SetShapeCollisionGroup.cpp
// FUNCTION: 0x005AF960
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeCollisionGroup(unsigned int group)
{
    if (shape)
        shape->collisionGroup = group;
}

// From
// src/Physics/0x005AF980_GraphicsStructures_PHYToBlueprintBuilder_SetShapeMeshHeightFieldAxis.cpp
// FUNCTION: 0x005AF980
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeMeshHeightFieldAxis(int axis)
{
    if (shape != 0 && shapeType == 5)
    {
        Physics::MeshShapePrototype *s = static_cast<Physics::MeshShapePrototype *>(shape);
        if (axis != 0)
        {
            s->hasHeightFieldAxis = true;
        }
        s->heightFieldVerticalAxis = axis;
    }
}

// From
// src/Physics/0x005AF9B0_GraphicsStructures_PHYToBlueprintBuilder_SetShapeMeshHeightFieldExtent.cpp
// FUNCTION: 0x005AF9B0
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeMeshHeightFieldExtent(float extent)
{
    if (shape && shapeType == 5)
    {
        static_cast<Physics::MeshShapePrototype *>(shape)->heightFieldVerticalExtent = extent;
    }
}

// From
// src/Physics/0x005AF9D0_GraphicsStructures_PHYToBlueprintBuilder_SetJointType.cpp
// FUNCTION: 0x005AF9D0
void GraphicsStructures::PHYToBlueprintBuilder::SetJointType(int type)
{
    jointType = type;
    switch (type)
    {
    case 0:
        joint = new Physics::CylindricalJointPrototype();
        return;
    case 1:
        joint = new Physics::D6JointPrototype();
        return;
    case 2:
        joint = new Physics::DistanceJointPrototype();
        return;
    case 3:
        joint = new Physics::FixedJointPrototype();
        return;
    case 4:
        joint = new Physics::PointInPlaneJointPrototype();
        return;
    case 5:
        joint = new Physics::PointOnLineJointPrototype();
        return;
    case 6:
        joint = new Physics::PrismaticJointPrototype();
        return;
    case 7:
        joint = new Physics::PulleyJointPrototype();
        return;
    case 8:
        joint = new Physics::RevoluteJointPrototype();
        return;
    case 9:
        joint = new Physics::SphericalJointPrototype();
        return;
    default:
        jointType = -1;
        return;
    }
}

// From
// src/Physics/0x005AFC30_GraphicsStructures_PHYToBlueprintBuilder_SetJointTarget.cpp
// FUNCTION: 0x005AFC30
void GraphicsStructures::PHYToBlueprintBuilder::SetJointTarget(const wchar_t *wideTarget)
{
    if (joint)
        joint->name.Assign(wideTarget);
}

// From
// src/Physics/0x005AFC50_GraphicsStructures_PHYToBlueprintBuilder_SetJointLocalAnchors.cpp
// FUNCTION: 0x005AFC50
void GraphicsStructures::PHYToBlueprintBuilder::SetJointLocalAnchors(const Vector3f *a, const Vector3f *b)
{
    Physics::JointPrototype *d = joint;
    if (d)
    {
        d->localAnchorA.v = a->simd;
        d->localAnchorB.v = b->simd;
    }
}

// From
// src/Physics/0x005AFC80_GraphicsStructures_PHYToBlueprintBuilder_SetJointLocalAxes.cpp
// FUNCTION: 0x005AFC80
void GraphicsStructures::PHYToBlueprintBuilder::SetJointLocalAxes(const Vector3f *a, const Vector3f *b)
{
    Physics::JointPrototype *d = joint;
    if (d)
    {
        d->localAxisA.v = a->simd;
        d->localAxisB.v = b->simd;
    }
}

// From
// src/Physics/0x005AFCB0_GraphicsStructures_PHYToBlueprintBuilder_SetJointLocalNormals.cpp
// FUNCTION: 0x005AFCB0
void GraphicsStructures::PHYToBlueprintBuilder::SetJointLocalNormals(const Vector3f *a, const Vector3f *b)
{
    Physics::JointPrototype *d = joint;
    if (d)
    {
        d->localNormalA.v = a->simd;
        d->localNormalB.v = b->simd;
    }
}

// From
// src/Physics/0x005AFCE0_GraphicsStructures_PHYToBlueprintBuilder_SetJointMaxForce.cpp
// FUNCTION: 0x005AFCE0
void GraphicsStructures::PHYToBlueprintBuilder::SetJointMaxForce(float maxForce)
{
    if (joint)
        joint->maxForce = maxForce;
}

// From
// src/Physics/0x005AFD00_GraphicsStructures_PHYToBlueprintBuilder_SetJointMaxTorque.cpp
// FUNCTION: 0x005AFD00
void GraphicsStructures::PHYToBlueprintBuilder::SetJointMaxTorque(float torque)
{
    if (joint)
        joint->maxTorque = torque;
}

// From
// src/Physics/0x005AFD20_GraphicsStructures_PHYToBlueprintBuilder_SetJointCollisionEnabled.cpp
// FUNCTION: 0x005AFD20
void GraphicsStructures::PHYToBlueprintBuilder::SetJointCollisionEnabled(bool enabled)
{
    if (joint)
        joint->collisionEnabled = enabled;
}

// From
// src/Physics/0x005AFD40_GraphicsStructures_PHYToBlueprintBuilder_SetD6DriveOrientation.cpp
// FUNCTION: 0x005AFD40
void GraphicsStructures::PHYToBlueprintBuilder::SetD6DriveOrientation(const Quaternion &orientation)
{
    if (joint)
    {
        Math::VectorUA4f &o = static_cast<Physics::D6JointPrototype *>(joint)->driveOrientation;
        o.x = orientation.x;
        o.y = orientation.y;
        o.z = orientation.z;
        o.w = orientation.w;
    }
}

// From
// src/Physics/0x005AFD80_GraphicsStructures_PHYToBlueprintBuilder_SetD6DrivePosition.cpp
// FUNCTION: 0x005AFD80
void GraphicsStructures::PHYToBlueprintBuilder::SetD6DrivePosition(const Math::Vector4f &position)
{
    if (joint)
        static_cast<Physics::D6JointPrototype *>(joint)->drivePosition.v = position.v;
}

// From
// src/Physics/0x005AFDA0_GraphicsStructures_PHYToBlueprintBuilder_SetD6DriveLinearVelocity.cpp
// FUNCTION: 0x005AFDA0
void GraphicsStructures::PHYToBlueprintBuilder::SetD6DriveLinearVelocity(const Math::Vector4f &v)
{
    if (joint)
        static_cast<Physics::D6JointPrototype *>(joint)->driveLinearVelocity.v = v.v;
}

// From
// src/Physics/0x005AFDC0_GraphicsStructures_PHYToBlueprintBuilder_SetD6DriveAngularVelocity.cpp
// FUNCTION: 0x005AFDC0
void GraphicsStructures::PHYToBlueprintBuilder::SetD6DriveAngularVelocity(const Math::Vector4f &v)
{
    if (joint)
        static_cast<Physics::D6JointPrototype *>(joint)->driveAngularVelocity.v = v.v;
}

// From
// src/Physics/0x005AFDE0_GraphicsStructures_PHYToBlueprintBuilder_SetPulleyPoints.cpp
// FUNCTION: 0x005AFDE0
void GraphicsStructures::PHYToBlueprintBuilder::SetPulleyPoints(const __m128 *a, const __m128 *b)
{
    if (joint != 0)
    {
        static_cast<Physics::PulleyJointPrototype *>(joint)->pulleyA.v = *a;
        static_cast<Physics::PulleyJointPrototype *>(joint)->pulleyB.v = *b;
    }
}

// From
// src/Physics/0x005AFE20_GraphicsStructures_PHYToBlueprintBuilder_SetSphericalSwingAxis.cpp
// FUNCTION: 0x005AFE20
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalSwingAxis(const Math::Vector4f &axis)
{
    if (joint != 0)
        static_cast<Physics::SphericalJointPrototype *>(joint)->swingAxis.v = axis.v;
}

namespace Physics
{
__declspec(noinline) void __fastcall CopyJointLimitSoftDesc(void *, const void *, float *d, const float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

__declspec(noinline) void __fastcall CopyJointSpringDesc(void *, const void *, float *d, const float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}
} // namespace Physics

// FUNCTION: 0x005AFE40
void __stdcall Physics::CopyJointLimitSoftDesc(float *dest, float *src)
{
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
    dest[3] = src[3];
}

// FUNCTION: 0x005AFE70
void __stdcall Physics::CopyJointSpringDesc(float *dest, float *src)
{
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
}

// From
// src/Physics/0x005AFE90_GraphicsStructures_PHYToBlueprintBuilder_SetD6LinearLimit.cpp

namespace Physics
{
void __fastcall CopyJointLimitSoftDesc(void *, const void *, float *d, const float *s);

}

// FUNCTION: 0x005AFE90
void GraphicsStructures::PHYToBlueprintBuilder::SetD6LinearLimit(const Math::Vector4f &desc)
{
    if (joint)
    {
        Physics::CopyJointLimitSoftDesc(this, &desc, &static_cast<Physics::D6JointPrototype *>(joint)->linearLimit.value, &desc.x);
    }
}

// From
// src/Physics/0x005AFEB0_GraphicsStructures_PHYToBlueprintBuilder_SetD6SwingLimits.cpp
// FUNCTION: 0x005AFEB0
void GraphicsStructures::PHYToBlueprintBuilder::SetD6SwingLimits(float *a, float *b)
{
    if (joint)
    {
        Physics::CopyJointLimitSoftDesc(this, this, &static_cast<Physics::D6JointPrototype *>(joint)->swing1Limit.value, a);
        Physics::CopyJointLimitSoftDesc(this, this, &static_cast<Physics::D6JointPrototype *>(joint)->swing2Limit.value, b);
    }
}

// From
// src/Physics/0x005AFEF0_GraphicsStructures_PHYToBlueprintBuilder_SetD6TwistLimits.cpp
// FUNCTION: 0x005AFEF0
void GraphicsStructures::PHYToBlueprintBuilder::SetD6TwistLimits(float *a, float *b)
{
    if (joint)
    {
        Physics::CopyJointLimitSoftDesc(this, this, &static_cast<Physics::D6JointPrototype *>(joint)->twistLow.value, a);
        Physics::CopyJointLimitSoftDesc(this, this, &static_cast<Physics::D6JointPrototype *>(joint)->twistHigh.value, b);
    }
}

namespace Physics
{
void __fastcall CopyJointSpringDesc(void *, const void *, float *d, const float *s);

}

// FUNCTION: 0x005AFF30
void GraphicsStructures::PHYToBlueprintBuilder::SetDistanceSpring(const Math::Vector4f &desc)
{
    if (joint)
    {
        Physics::CopyJointSpringDesc(this, &desc, &static_cast<Physics::DistanceJointPrototype *>(joint)->spring.x, &desc.x);
    }
}

// From
// src/Physics/0x005AFF50_GraphicsStructures_PHYToBlueprintBuilder_SetRevoluteLimits.cpp
// FUNCTION: 0x005AFF50
void GraphicsStructures::PHYToBlueprintBuilder::SetRevoluteLimits(float *a, float *b)
{
    if (joint)
    {
        Physics::CopyJointSpringDesc(this, this, &static_cast<Physics::RevoluteJointPrototype *>(joint)->lowLimit.value, a);
        Physics::CopyJointSpringDesc(this, this, &static_cast<Physics::RevoluteJointPrototype *>(joint)->highLimit.value, b);
    }
}

// FUNCTION: 0x005AFF90
void GraphicsStructures::PHYToBlueprintBuilder::SetRevoluteSpring(const Math::Vector4f &desc)
{
    if (joint)
    {
        Physics::CopyJointSpringDesc(this, &desc, &static_cast<Physics::RevoluteJointPrototype *>(joint)->spring.x, &desc.x);
    }
}

// From
// src/Physics/0x005AFFB0_GraphicsStructures_PHYToBlueprintBuilder_SetSphericalTwistLimits.cpp
// FUNCTION: 0x005AFFB0
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalTwistLimits(float *a, float *b)
{
    if (joint != 0)
    {
        Physics::CopyJointSpringDesc(this, this, &static_cast<Physics::SphericalJointPrototype *>(joint)->twist.low.value, a);
        a = &static_cast<Physics::SphericalJointPrototype *>(joint)->twist.high.value;
        Physics::CopyJointSpringDesc(this, this, a, b);
    }
}

// FUNCTION: 0x005AFFF0
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalSwingLimit(const Math::Vector4f &desc)
{
    if (joint)
    {
        Physics::CopyJointSpringDesc(this, &desc, &static_cast<Physics::SphericalJointPrototype *>(joint)->swingLimit.value, &desc.x);
    }
}

// FUNCTION: 0x005B0010
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalTwistSpring(const Math::Vector4f &desc)
{
    if (joint)
    {
        Physics::CopyJointSpringDesc(this, &desc, &static_cast<Physics::SphericalJointPrototype *>(joint)->springs.twist.spring, &desc.x);
    }
}

// FUNCTION: 0x005B0030
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalSwingSpring(const Math::Vector4f &desc)
{
    if (joint)
    {
        Physics::CopyJointSpringDesc(this, &desc, &static_cast<Physics::SphericalJointPrototype *>(joint)->springs.swing.spring, &desc.x);
    }
}

// FUNCTION: 0x005B0050
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalJointSpring(const Math::Vector4f &desc)
{
    if (joint)
    {
        Physics::CopyJointSpringDesc(this, &desc, &static_cast<Physics::SphericalJointPrototype *>(joint)->springs.joint.spring, &desc.x);
    }
}

// From
// src/Physics/0x005B0070_GraphicsStructures_PHYToBlueprintBuilder_PHYToBlueprintBuilder.cpp
// FUNCTION: 0x005B0070
GraphicsStructures::PHYToBlueprintBuilder::~PHYToBlueprintBuilder()
{
}

// From
// src/Physics/0x005B00D0_GraphicsStructures_PHYToBlueprintBuilder_EndCollisionObject.cpp
static __forceinline void SetNodeRigidBodyName(GraphicsStructures::ObjectNodeBlueprint *node,
                                               const ECBase::ECString &rootName, const ECBase::ECString &sep)
{
    reinterpret_cast<Physics::RigidBodyPrototype *>(node->physicsDescription)
        ->SetName((rootName + sep) + *node->GetAddress_0xC0());
}

// FUNCTION: 0x005B00D0
void GraphicsStructures::PHYToBlueprintBuilder::EndCollisionObject()
{
    std::vector<ObjectNodeBlueprint *> &list = *(std::vector<ObjectNodeBlueprint *> *)&this->list;
    ObjectNodeBlueprint *node = *list.rbegin();
    node->physicsDescription = reinterpret_cast<PhysicsDescription *>(rigidBody);
    SetNodeRigidBodyName(node, data.Get()->name, ECBase::ECString(L"."));
    rigidBody = 0;
}

// From
// src/Physics/0x005B01F0_GraphicsStructures_PHYToBlueprintBuilder_BeginNode.cpp
// FUNCTION: 0x005B01F0
void GraphicsStructures::PHYToBlueprintBuilder::BeginNode(const ECBase::ECString &name)
{
    std::vector<ObjectNodeBlueprint *> &list = *(std::vector<ObjectNodeBlueprint *> *)&this->list;
    ObjectNodeBlueprint *parent = *list.rbegin();
    if (parent)
    {
        if (parent->name == name)
            return;
        unsigned count = parent->children.size();
        for (unsigned i = 0; i < count; ++i)
        {
            if (parent->children[i]->name == name)
            {
                list.push_back(parent->children[i]);
                return;
            }
        }
    }

    ObjectNodeMeshBlueprint *node = new ObjectNodeMeshBlueprint();
    node->name = name;
    if (parent)
        parent->children.push_back(node);
    list.push_back(node);
}

// From
// src/Physics/0x005B0370_GraphicsStructures_PHYToBlueprintBuilder_EndNode.cpp
// FUNCTION: 0x005B0370
void GraphicsStructures::PHYToBlueprintBuilder::EndNode()
{
    list.resize(list.size() - 1);
}

// From
// src/Physics/0x005B03A0_GraphicsStructures_PHYToBlueprintBuilder_PHYToBlueprintBuilder.cpp
// FUNCTION: 0x005B03A0
GraphicsStructures::PHYToBlueprintBuilder::PHYToBlueprintBuilder() : data((void *)0), list(0)
{
    shapeType = -1;
    jointType = -1;
    rigidBody = 0;
    shape = 0;
    joint = 0;
}

// From
// src/Physics/0x005B0420_GraphicsStructures_PHYToBlueprintBuilder_SetBlueprint.cpp
// FUNCTION: 0x005B0420
void GraphicsStructures::PHYToBlueprintBuilder::SetBlueprint(Multithreading::SynchSafePointer<ObjectBlueprint> bp)
{
    data = bp;
    if (data.Get()->rootNodeBlueprint != 0)
    {
        list.push_back(reinterpret_cast<const unsigned int &>(data.Get()->rootNodeBlueprint));
    }
}

// From
// src/Physics/0x005B04A0_GraphicsStructures_PHYToBlueprintBuilder_BeginRoot.cpp
// FUNCTION: 0x005B04A0
void GraphicsStructures::PHYToBlueprintBuilder::BeginRoot(const wchar_t *wideName)
{
    if (data.target != 0)
    {
        if (data.Get()->name != wideName)
            data = (ObjectBlueprint *)0;
        if (data.target != 0)
            return;
    }
    GraphicsStructures::ObjectBlueprint *bp = new GraphicsStructures::ObjectBlueprint();
    data = bp;
    data.Get()->name.Assign(wideName);
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeFadeable(bool)
{
}
