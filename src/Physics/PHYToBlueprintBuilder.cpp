// The original translation unit of the object 0x005AED20..0x005B0580 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#ifndef WIN32
#define WIN32
#endif
#include <new>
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

extern template void ECBase::PoolString::resize(ECBase::PoolString::size_type);

template __declspec(noinline) void std::vector<GraphicsStructures::ObjectNodeBlueprint *>::resize(size_type);

extern template GraphicsStructures::ObjectBlueprint *Multithreading::SynchSafePointer<
    GraphicsStructures::ObjectBlueprint>::Get() const;

namespace
{
// PHY shape codes used by ReadPHYShape (0x00589DB0) and SetShapeType (0x005AF600).
enum PhyShapeType
{
    kNoShape = -1,
    kSphereShape = 1,
    kBoxShape = 2,
    kCapsuleShape = 3,
    kConvexShape = 4,
    kMeshShape = 5
};
} // namespace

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
    shapeType = kNoShape;
}

// From
// src/Physics/0x005AEDC0_GraphicsStructures_PHYToBlueprintBuilder_SetShapePose.cpp
// FUNCTION: 0x005AEDC0
void GraphicsStructures::PHYToBlueprintBuilder::SetShapePose(const Math::Vector4f *position, const Quaternion *rotation)
{
    if (shape)
        shape->SetPose(*position, *rotation);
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
        case kConvexShape:
            static_cast<Physics::ConvexShapePrototype *>(shape)->SetMesh(cookedStream);
            return;
        case kMeshShape:
            static_cast<Physics::MeshShapePrototype *>(shape)->SetMesh(cookedStream);
            return;
        }
        delete cookedStream;
        return;
    }
    delete cookedStream;
}

// From
// src/Physics/0x005AEE20_GraphicsStructures_PHYToBlueprintBuilder_AddShape.cpp
// FUNCTION: 0x005AEE20
void GraphicsStructures::PHYToBlueprintBuilder::AddShape()
{
    rigidBody->AddShape(shape);
    shape = 0;
    shapeType = kNoShape;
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
    shapeType = kNoShape;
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
void GraphicsStructures::PHYToBlueprintBuilder::SetD6LinearMotion(int xMotion, int yMotion, int zMotion)
{
    if (joint != 0)
    {
        static_cast<Physics::D6JointPrototype *>(joint)->xMotion = xMotion;
        static_cast<Physics::D6JointPrototype *>(joint)->yMotion = yMotion;
        static_cast<Physics::D6JointPrototype *>(joint)->zMotion = zMotion;
    }
}

// From
// src/Physics/0x005AEF00_GraphicsStructures_PHYToBlueprintBuilder_SetD6SwingMotion.cpp
// FUNCTION: 0x005AEF00
void GraphicsStructures::PHYToBlueprintBuilder::SetD6SwingMotion(int swing1Motion, int swing2Motion)
{
    if (joint != 0)
    {
        static_cast<Physics::D6JointPrototype *>(joint)->swing1Motion = swing1Motion;
        static_cast<Physics::D6JointPrototype *>(joint)->swing2Motion = swing2Motion;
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
        Physics::D6JointPrototype::Drive *drive;
        switch (index)
        {
        case 0:
            drive = &prototype->xDrive;
            break;
        case 1:
            drive = &prototype->yDrive;
            break;
        case 2:
            drive = &prototype->zDrive;
            break;
        case 3:
            drive = &prototype->swingDrive;
            break;
        case 4:
            drive = &prototype->twistDrive;
            break;
        case 5:
            drive = &prototype->slerpDrive;
            break;
        default:
            return;
        }
        drive->spring = spring;
        drive->type = driveType;
        drive->damping = damping;
        drive->forceLimit = forceLimit;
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
void GraphicsStructures::PHYToBlueprintBuilder::SetD6Flags(int flags)
{
    if (joint)
        static_cast<Physics::D6JointPrototype *>(joint)->flags = flags;
}

// From
// src/Physics/0x005AF040_GraphicsStructures_PHYToBlueprintBuilder_SetDistanceLimits.cpp
// FUNCTION: 0x005AF040
void GraphicsStructures::PHYToBlueprintBuilder::SetDistanceLimits(float minDistance, float maxDistance)
{
    if (joint != 0)
    {
        static_cast<Physics::DistanceJointPrototype *>(joint)->minDistance = minDistance;
        static_cast<Physics::DistanceJointPrototype *>(joint)->maxDistance = maxDistance;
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
void GraphicsStructures::PHYToBlueprintBuilder::SetPulleyStiffness(float stiffness)
{
    if (joint)
        static_cast<Physics::PulleyJointPrototype *>(joint)->stiffness = stiffness;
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
void GraphicsStructures::PHYToBlueprintBuilder::SetRevoluteProjection(int mode, float distance, float angle)
{
    if (joint)
    {
        static_cast<Physics::RevoluteJointPrototype *>(joint)->options.projectionMode = mode;
        static_cast<Physics::RevoluteJointPrototype *>(joint)->projectionDistance = distance;
        static_cast<Physics::RevoluteJointPrototype *>(joint)->projectionAngle = angle;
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
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalProjectionMode(float distance, int mode)
{
    if (joint != 0)
    {
        static_cast<Physics::SphericalJointPrototype *>(joint)->twist.projectionDistance = distance;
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

// FUNCTION: 0x005AF380
Physics::PrismaticJointPrototype::PrismaticJointPrototype() : JointPrototype()
{
}

// From src/Physics/0x005AF3D0_Physics_BoxShapePrototype_BoxShapePrototype.cpp
// FUNCTION: 0x005AF3D0
Physics::BoxShapePrototype::BoxShapePrototype()
    : Physics::ShapePrototype(kBoxShape, Math::Vector4f(0.0f, 0.0f, 0.0f, 1.0f), Quaternion(0.0f, 0.0f, 0.0f, 1.0f)),
      dimensions(1.0f, 1.0f, 1.0f)
{
}

// From
// src/Physics/0x005AF440_Physics_CapsuleShapePrototype_CapsuleShapePrototype.cpp
// FUNCTION: 0x005AF440
Physics::CapsuleShapePrototype::CapsuleShapePrototype()
    : ShapePrototype(kCapsuleShape, Math::Vector4f(0.0f, 0.0f, 1.5f, 1.0f),
                     *Quaternion().FromAxisAngle(Vector3f(1.0f, 0.0f, 0.0f).simd.m128_f32, s_capsuleAxisRotation))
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
Physics::SphereShapePrototype::SphereShapePrototype()
    : ShapePrototype(kSphereShape, Math::Vector4f(0, 0, 0, 1), Quaternion(0, 0, 0, 1))
{
    radius = 1.0f;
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
void GraphicsStructures::PHYToBlueprintBuilder::SetObjectVolume(float volume)
{
    data.Get()->volume = volume;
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
    case kBoxShape:
        shape = new Physics::BoxShapePrototype();
        break;
    case kCapsuleShape:
        shape = new Physics::CapsuleShapePrototype();
        break;
    case kSphereShape:
        shape = new Physics::SphereShapePrototype();
        break;
    case kMeshShape:
        shape = new Physics::MeshShapePrototype();
        break;
    case kConvexShape:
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
        case kSphereShape:
            static_cast<Physics::SphereShapePrototype *>(shape)->radius = radius;
            break;
        case kCapsuleShape: {
            static_cast<Physics::CapsuleShapePrototype *>(shape)->radius = radius;
            Physics::CapsuleShapePrototype *capsule = static_cast<Physics::CapsuleShapePrototype *>(shape);
            capsule->v30 = Math::Vector4f(0.0f, 0.0f, capsule->height * 0.5f + radius, 1.0f);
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
    if (shape != 0 && shapeType == kCapsuleShape)
    {
        static_cast<Physics::CapsuleShapePrototype *>(shape)->height = height;
        Physics::CapsuleShapePrototype *capsule = static_cast<Physics::CapsuleShapePrototype *>(shape);
        capsule->v30 = Math::Vector4f(0.0f, 0.0f, height * 0.5f + capsule->radius, 1.0f);
    }
}

// From
// src/Physics/0x005AF860_GraphicsStructures_PHYToBlueprintBuilder_SetShapeBoxDimensions.cpp
// FUNCTION: 0x005AF860
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeBoxDimensions(float x, float y, float z)
{
    if (shape != 0 && shapeType == kBoxShape)
    {
        static_cast<Physics::BoxShapePrototype *>(shape)->dimensions = Vector3f(x, y, z);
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

static inline void SetMaterialName(GraphicsStructures::PHYToBlueprintBuilder *self, const ECBase::ECString &name)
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
    if (shape != 0 && shapeType == kMeshShape)
    {
        Physics::MeshShapePrototype *mesh = static_cast<Physics::MeshShapePrototype *>(shape);
        if (axis != 0)
        {
            mesh->hasHeightFieldAxis = true;
        }
        mesh->heightFieldVerticalAxis = axis;
    }
}

// From
// src/Physics/0x005AF9B0_GraphicsStructures_PHYToBlueprintBuilder_SetShapeMeshHeightFieldExtent.cpp
// FUNCTION: 0x005AF9B0
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeMeshHeightFieldExtent(float extent)
{
    if (shape && shapeType == kMeshShape)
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
void GraphicsStructures::PHYToBlueprintBuilder::SetJointLocalAnchors(const Vector3f *anchorA, const Vector3f *anchorB)
{
    Physics::JointPrototype *prototype = joint;
    if (prototype)
    {
        prototype->localAnchorA = *anchorA;
        prototype->localAnchorB = *anchorB;
    }
}

// From
// src/Physics/0x005AFC80_GraphicsStructures_PHYToBlueprintBuilder_SetJointLocalAxes.cpp
// FUNCTION: 0x005AFC80
void GraphicsStructures::PHYToBlueprintBuilder::SetJointLocalAxes(const Vector3f *axisA, const Vector3f *axisB)
{
    Physics::JointPrototype *prototype = joint;
    if (prototype)
    {
        prototype->localAxisA = *axisA;
        prototype->localAxisB = *axisB;
    }
}

// From
// src/Physics/0x005AFCB0_GraphicsStructures_PHYToBlueprintBuilder_SetJointLocalNormals.cpp
// FUNCTION: 0x005AFCB0
void GraphicsStructures::PHYToBlueprintBuilder::SetJointLocalNormals(const Vector3f *normalA, const Vector3f *normalB)
{
    Physics::JointPrototype *prototype = joint;
    if (prototype)
    {
        prototype->localNormalA = *normalA;
        prototype->localNormalB = *normalB;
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
        static_cast<Physics::D6JointPrototype *>(joint)->driveOrientation = orientation;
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
void GraphicsStructures::PHYToBlueprintBuilder::SetD6DriveLinearVelocity(const Math::Vector4f &velocity)
{
    if (joint)
        static_cast<Physics::D6JointPrototype *>(joint)->driveLinearVelocity.simd = velocity.v;
}

// From
// src/Physics/0x005AFDC0_GraphicsStructures_PHYToBlueprintBuilder_SetD6DriveAngularVelocity.cpp
// FUNCTION: 0x005AFDC0
void GraphicsStructures::PHYToBlueprintBuilder::SetD6DriveAngularVelocity(const Math::Vector4f &velocity)
{
    if (joint)
        static_cast<Physics::D6JointPrototype *>(joint)->driveAngularVelocity.simd = velocity.v;
}

// From
// src/Physics/0x005AFDE0_GraphicsStructures_PHYToBlueprintBuilder_SetPulleyPoints.cpp
// FUNCTION: 0x005AFDE0
void GraphicsStructures::PHYToBlueprintBuilder::SetPulleyPoints(const Vector3f *pointA, const Vector3f *pointB)
{
    if (joint != 0)
    {
        static_cast<Physics::PulleyJointPrototype *>(joint)->pulleyA = *pointA;
        static_cast<Physics::PulleyJointPrototype *>(joint)->pulleyB = *pointB;
    }
}

// From
// src/Physics/0x005AFE20_GraphicsStructures_PHYToBlueprintBuilder_SetSphericalSwingAxis.cpp
// FUNCTION: 0x005AFE20
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalSwingAxis(const Math::Vector4f &axis)
{
    if (joint != 0)
        static_cast<Physics::SphericalJointPrototype *>(joint)->swingAxis.simd = axis.v;
}

// FUNCTION: 0x005AFE40
void GraphicsStructures::PHYToBlueprintBuilder::CopyJointLimitSoftDesc(Physics::D6JointPrototype::SoftLimit &dest,
                                                                       const Math::Vector4f &src)
{
    dest.value = src.x;
    dest.restitution = src.y;
    dest.spring = src.z;
    dest.damping = src.w;
}

// All five overloads fold to 0x005AFE70. Spring and limit descriptors
// have different fields but each copies the first three input components.
// FUNCTION: 0x005AFE70
void GraphicsStructures::PHYToBlueprintBuilder::CopyJointSpringDesc(Vector3 &dest, const Math::Vector4f &src)
{
    dest.x = src.x;
    dest.y = src.y;
    dest.z = src.z;
}

void GraphicsStructures::PHYToBlueprintBuilder::CopyJointSpringDesc(Physics::RevoluteJointPrototype::Limit &dest,
                                                                    const Vector3f &src)
{
    dest.value = src.x;
    dest.restitution = src.y;
    dest.hardness = src.z;
}

void GraphicsStructures::PHYToBlueprintBuilder::CopyJointSpringDesc(Physics::SphericalJointPrototype::Limit &dest,
                                                                    const Vector3f &src)
{
    dest.value = src.x;
    dest.restitution = src.y;
    dest.hardness = src.z;
}

void GraphicsStructures::PHYToBlueprintBuilder::CopyJointSpringDesc(Physics::SphericalJointPrototype::Limit &dest,
                                                                    const Math::Vector4f &src)
{
    dest.value = src.x;
    dest.restitution = src.y;
    dest.hardness = src.z;
}

void GraphicsStructures::PHYToBlueprintBuilder::CopyJointSpringDesc(Physics::SphericalJointPrototype::Spring &dest,
                                                                    const Math::Vector4f &src)
{
    dest.spring = src.x;
    dest.damper = src.y;
    dest.targetValue = src.z;
}

// From
// src/Physics/0x005AFE90_GraphicsStructures_PHYToBlueprintBuilder_SetD6LinearLimit.cpp

// FUNCTION: 0x005AFE90
void GraphicsStructures::PHYToBlueprintBuilder::SetD6LinearLimit(const Math::Vector4f &desc)
{
    if (joint)
    {
        CopyJointLimitSoftDesc(static_cast<Physics::D6JointPrototype *>(joint)->linearLimit, desc);
    }
}

// From
// src/Physics/0x005AFEB0_GraphicsStructures_PHYToBlueprintBuilder_SetD6SwingLimits.cpp
// FUNCTION: 0x005AFEB0
void GraphicsStructures::PHYToBlueprintBuilder::SetD6SwingLimits(const Math::Vector4f &swing1,
                                                                 const Math::Vector4f &swing2)
{
    if (joint)
    {
        CopyJointLimitSoftDesc(static_cast<Physics::D6JointPrototype *>(joint)->swing1Limit, swing1);
        CopyJointLimitSoftDesc(static_cast<Physics::D6JointPrototype *>(joint)->swing2Limit, swing2);
    }
}

// From
// src/Physics/0x005AFEF0_GraphicsStructures_PHYToBlueprintBuilder_SetD6TwistLimits.cpp
// FUNCTION: 0x005AFEF0
void GraphicsStructures::PHYToBlueprintBuilder::SetD6TwistLimits(const Math::Vector4f &low, const Math::Vector4f &high)
{
    if (joint)
    {
        CopyJointLimitSoftDesc(static_cast<Physics::D6JointPrototype *>(joint)->twistLow, low);
        CopyJointLimitSoftDesc(static_cast<Physics::D6JointPrototype *>(joint)->twistHigh, high);
    }
}

// FUNCTION: 0x005AFF30
void GraphicsStructures::PHYToBlueprintBuilder::SetDistanceSpring(const Math::Vector4f &desc)
{
    if (joint)
    {
        CopyJointSpringDesc(static_cast<Physics::DistanceJointPrototype *>(joint)->spring, desc);
    }
}

// From
// src/Physics/0x005AFF50_GraphicsStructures_PHYToBlueprintBuilder_SetRevoluteLimits.cpp
// FUNCTION: 0x005AFF50
void GraphicsStructures::PHYToBlueprintBuilder::SetRevoluteLimits(const Vector3f *low, const Vector3f *high)
{
    if (joint)
    {
        CopyJointSpringDesc(static_cast<Physics::RevoluteJointPrototype *>(joint)->lowLimit, *low);
        CopyJointSpringDesc(static_cast<Physics::RevoluteJointPrototype *>(joint)->highLimit, *high);
    }
}

// FUNCTION: 0x005AFF90
void GraphicsStructures::PHYToBlueprintBuilder::SetRevoluteSpring(const Math::Vector4f &desc)
{
    if (joint)
    {
        CopyJointSpringDesc(static_cast<Physics::RevoluteJointPrototype *>(joint)->spring, desc);
    }
}

// From
// src/Physics/0x005AFFB0_GraphicsStructures_PHYToBlueprintBuilder_SetSphericalTwistLimits.cpp
// FUNCTION: 0x005AFFB0
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalTwistLimits(const Vector3f *low, const Vector3f *high)
{
    if (joint != 0)
    {
        CopyJointSpringDesc(static_cast<Physics::SphericalJointPrototype *>(joint)->twist.low, *low);
        CopyJointSpringDesc(static_cast<Physics::SphericalJointPrototype *>(joint)->twist.high, *high);
    }
}

// FUNCTION: 0x005AFFF0
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalSwingLimit(const Math::Vector4f &desc)
{
    if (joint)
    {
        CopyJointSpringDesc(static_cast<Physics::SphericalJointPrototype *>(joint)->swingLimit, desc);
    }
}

// FUNCTION: 0x005B0010
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalTwistSpring(const Math::Vector4f &desc)
{
    if (joint)
    {
        CopyJointSpringDesc(static_cast<Physics::SphericalJointPrototype *>(joint)->springs.twist, desc);
    }
}

// FUNCTION: 0x005B0030
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalSwingSpring(const Math::Vector4f &desc)
{
    if (joint)
    {
        CopyJointSpringDesc(static_cast<Physics::SphericalJointPrototype *>(joint)->springs.swing, desc);
    }
}

// FUNCTION: 0x005B0050
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalJointSpring(const Math::Vector4f &desc)
{
    if (joint)
    {
        CopyJointSpringDesc(static_cast<Physics::SphericalJointPrototype *>(joint)->springs.joint, desc);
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
    node->physicsDescription->SetName((rootName + sep) + *node->GetName());
}

// FUNCTION: 0x005B00D0
void GraphicsStructures::PHYToBlueprintBuilder::EndCollisionObject()
{
    ObjectNodeBlueprint *node = *list.rbegin();
    node->physicsDescription = rigidBody;
    SetNodeRigidBodyName(node, data.Get()->name, ECBase::ECString(L"."));
    rigidBody = 0;
}

// From
// src/Physics/0x005B01F0_GraphicsStructures_PHYToBlueprintBuilder_BeginNode.cpp
// FUNCTION: 0x005B01F0
void GraphicsStructures::PHYToBlueprintBuilder::BeginNode(const ECBase::ECString &name)
{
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
GraphicsStructures::PHYToBlueprintBuilder::PHYToBlueprintBuilder() : data(0), list(0)
{
    shapeType = kNoShape;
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
        list.push_back(data.Get()->rootNodeBlueprint);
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
            data = 0;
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
