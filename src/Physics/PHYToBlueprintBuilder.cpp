#include <new>
#include "VC8StringOperations.h"
#include "GraphicsStructures/PHYToBlueprintBuilder.h"
#include "Physics/BoxShapePrototype.h"
#include "Physics/CapsuleShapePrototype.h"
#include "Physics/ConvexShapePrototype.h"
#include "Physics/MeshShapePrototype.h"
#include "Physics/SphereShapePrototype.h"
__forceinline void *operator new(size_t, int *storage)
{
    return storage;
}
// Integer storage preserves the original compiler's stack-protection choice.
class PHYStringTemporary
{
    int storage[sizeof(ECBase::ECString) / sizeof(int)];

  public:
    __forceinline PHYStringTemporary(const wchar_t *text)
    {
        new (storage) ECBase::ECString(text);
    }
    __forceinline ~PHYStringTemporary()
    {
        reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::~ECString();
    }
    __forceinline operator const ECBase::ECString &() const
    {
        return *reinterpret_cast<const ECBase::ECString *>(storage);
    }
};
class JointDeleteView
{
  public:
    virtual void Release(int);
};
class CookedStream
{
  public:
    virtual void Process(int);
};
template __declspec(noinline) void ECBase::PoolString::resize(ECBase::PoolString::size_type);
template __declspec(noinline) void std::vector<unsigned int>::resize(size_type);
template __declspec(noinline) void std::vector<unsigned int>::push_back(const unsigned int &);
template <>
GraphicsStructures::ObjectBlueprint *Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint>::Get();
struct D6DriveData
{
    unsigned driveType;
    float spring, damping, forceLimit;
};
namespace Physics
{
__declspec(noinline) void __fastcall CopyJointLimitSoftDesc(void *, void *, float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}
__declspec(noinline) void __fastcall CopyJointSpringDesc(void *, void *, float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}
} // namespace Physics

// From
// src/Physics/0x0057F3F0_GraphicsStructures_PHYToBlueprintBuilder_GetBlueprint.cpp
// FUNCTION: 0x0057F3F0
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> GraphicsStructures::PHYToBlueprintBuilder::
    GetBlueprint()
{
    return Multithreading::SynchSafePointer<ObjectBlueprint>(data);
}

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
void GraphicsStructures::PHYToBlueprintBuilder::SetShapePose(void *a, void *b)
{
    if (shape)
        shape->SetPose(*reinterpret_cast<const IntVec4 *>(a), *reinterpret_cast<const Math::Vec4a *>(b));
}

// From
// src/Physics/0x005AEDD0_GraphicsStructures_PHYToBlueprintBuilder_SetShapeCookedData.cpp
// FUNCTION: 0x005AEDD0
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeCookedData(void *cookedStream)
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
            ((CookedStream *)cookedStream)->Process(1);
        }
        return;
    }
    if (cookedStream != 0)
    {
        ((CookedStream *)cookedStream)->Process(1);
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
    rigidBody->AddJoint((Physics::JointPrototype *)data28);
    data28 = 0;
    jointType = -1;
}

// From
// src/Physics/0x005AEEA0_GraphicsStructures_PHYToBlueprintBuilder_CancelJoint.cpp
// FUNCTION: 0x005AEEA0
void GraphicsStructures::PHYToBlueprintBuilder::CancelJoint()
{
    if (data28 != 0)
    {
        ((JointDeleteView *)data28)->Release(1);
        data28 = 0;
    }
    jointType = -1;
}

// From
// src/Physics/0x005AEED0_GraphicsStructures_PHYToBlueprintBuilder_SetD6LinearMotion.cpp
// FUNCTION: 0x005AEED0
void GraphicsStructures::PHYToBlueprintBuilder::SetD6LinearMotion(int a, int b, int c)
{
    if (data28 != 0)
    {
        data28->d6XMotion = a;
        data28->d6YMotion = b;
        data28->d6ZMotion = c;
    }
}

// From
// src/Physics/0x005AEF00_GraphicsStructures_PHYToBlueprintBuilder_SetD6SwingMotion.cpp
// FUNCTION: 0x005AEF00
void GraphicsStructures::PHYToBlueprintBuilder::SetD6SwingMotion(int a, int b)
{
    if (data28 != 0)
    {
        data28->d6Swing1Motion = a;
        data28->d6Swing2Motion = b;
    }
}

// From
// src/Physics/0x005AEF30_GraphicsStructures_PHYToBlueprintBuilder_SetD6TwistMotionOrDistanceFlags.cpp
// FUNCTION: 0x005AEF30
void GraphicsStructures::PHYToBlueprintBuilder::SetD6TwistMotionOrDistanceFlags(unsigned int motion)
{
    if (data28)
        data28->d6TwistFlags = motion;
}

// Folded with SetD6TwistMotionOrDistanceFlags (0x005AEF30).
void GraphicsStructures::PHYToBlueprintBuilder::SetDistanceFlags(unsigned int flags)
{
    if (data28)
        data28->d6TwistFlags = flags;
}

// From
// src/Physics/0x005AEF50_GraphicsStructures_PHYToBlueprintBuilder_SetD6Drive.cpp
// FUNCTION: 0x005AEF50
void GraphicsStructures::PHYToBlueprintBuilder::SetD6Drive(unsigned int index, unsigned int driveType, float spring,
                                                           float damping, float forceLimit)
{
    int base = (int)data28;
    if (base != 0)
    {
        D6DriveData *d;
        switch (index)
        {
        case 0:
            d = (D6DriveData *)(base + 0x108);
            break;
        case 1:
            d = (D6DriveData *)(base + 0x118);
            break;
        case 2:
            d = (D6DriveData *)(base + 0x128);
            break;
        case 3:
            d = (D6DriveData *)(base + 0x138);
            break;
        case 4:
            d = (D6DriveData *)(base + 0x148);
            break;
        case 5:
            d = (D6DriveData *)(base + 0x158);
            break;
        default:
            return;
        }
        d->spring = spring;
        d->driveType = driveType;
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
    if (data28)
    {
        data28->projectionMode = projectionMode;
        data28->distance = distance;
        data28->angle = angle;
    }
}

// From
// src/Physics/0x005AF000_GraphicsStructures_PHYToBlueprintBuilder_SetD6GearRatio.cpp
// FUNCTION: 0x005AF000
void GraphicsStructures::PHYToBlueprintBuilder::SetD6GearRatio(float gearRatio)
{
    if (data28)
        data28->gearRatio = gearRatio;
}

// From
// src/Physics/0x005AF020_GraphicsStructures_PHYToBlueprintBuilder_SetD6Flags.cpp
// FUNCTION: 0x005AF020
void GraphicsStructures::PHYToBlueprintBuilder::SetD6Flags(int value)
{
    if (data28)
        data28->d6Flags = value;
}

// From
// src/Physics/0x005AF040_GraphicsStructures_PHYToBlueprintBuilder_SetDistanceLimits.cpp
// FUNCTION: 0x005AF040
void GraphicsStructures::PHYToBlueprintBuilder::SetDistanceLimits(float a, float b)
{
    if (data28 != 0)
    {
        data28->distanceMin = a;
        data28->distanceMax = b;
    }
}

// From
// src/Physics/0x005AF070_GraphicsStructures_PHYToBlueprintBuilder_SetPulleyDistance.cpp
// FUNCTION: 0x005AF070
void GraphicsStructures::PHYToBlueprintBuilder::SetPulleyDistance(float distance)
{
    if (data28)
        data28->pulleyDistance = distance;
}

// From
// src/Physics/0x005AF090_GraphicsStructures_PHYToBlueprintBuilder_SetPulleyStiffness.cpp
// FUNCTION: 0x005AF090
void GraphicsStructures::PHYToBlueprintBuilder::SetPulleyStiffness(float v)
{
    if (data28)
        data28->pulleyStiffness = v;
}

// From
// src/Physics/0x005AF0B0_GraphicsStructures_PHYToBlueprintBuilder_SetPulleyRatio.cpp
// FUNCTION: 0x005AF0B0
void GraphicsStructures::PHYToBlueprintBuilder::SetPulleyRatio(float ratio)
{
    if (data28)
        data28->pulleyRatio = ratio;
}

// From
// src/Physics/0x005AF0D0_GraphicsStructures_PHYToBlueprintBuilder_SetPulleyMotor.cpp
// FUNCTION: 0x005AF0D0
void GraphicsStructures::PHYToBlueprintBuilder::SetPulleyMotor(float velocityTarget, float maxForce, bool freeSpin)
{
    if (data28)
    {
        data28->velocityTarget = velocityTarget;
        data28->maxForceMotor = maxForce;
        data28->freeSpin = freeSpin;
    }
}

// From
// src/Physics/0x005AF100_GraphicsStructures_PHYToBlueprintBuilder_SetPulleyFlags.cpp
// FUNCTION: 0x005AF100
void GraphicsStructures::PHYToBlueprintBuilder::SetPulleyFlags(unsigned int flags)
{
    if (data28)
        data28->pulleyFlags = flags;
}

// From
// src/Physics/0x005AF120_GraphicsStructures_PHYToBlueprintBuilder_SetRevoluteProjection.cpp
// FUNCTION: 0x005AF120
void GraphicsStructures::PHYToBlueprintBuilder::SetRevoluteProjection(int mode, float a, float b)
{
    if (data28)
    {
        data28->projectionModeRevolute = mode;
        data28->projectionA = a;
        data28->projectionB = b;
    }
}

// From
// src/Physics/0x005AF150_GraphicsStructures_PHYToBlueprintBuilder_SetRevoluteMotor.cpp
// FUNCTION: 0x005AF150
void GraphicsStructures::PHYToBlueprintBuilder::SetRevoluteMotor(float velocityTarget, float maxForce, bool freeSpin)
{
    if (data28 != 0)
    {
        data28->revoluteVelocityTarget = velocityTarget;
        data28->revoluteMaxForce = maxForce;
        data28->revoluteFreeSpin = freeSpin;
    }
}

// From
// src/Physics/0x005AF180_GraphicsStructures_PHYToBlueprintBuilder_SetRevoluteFlags.cpp
// FUNCTION: 0x005AF180
void GraphicsStructures::PHYToBlueprintBuilder::SetRevoluteFlags(unsigned flags)
{
    if (data28)
        data28->revoluteFlags = flags;
}

// From
// src/Physics/0x005AF1A0_GraphicsStructures_PHYToBlueprintBuilder_SetSphericalProjectionMode.cpp
// FUNCTION: 0x005AF1A0
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalProjectionMode(float value, int mode)
{
    if (data28 != 0)
    {
        data28->sphericalProjection = value;
        data28->sphericalProjectionMode = mode;
    }
}

// From
// src/Physics/0x005AF1D0_GraphicsStructures_PHYToBlueprintBuilder_SetSphericalFlags.cpp
// FUNCTION: 0x005AF1D0
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalFlags(unsigned flags)
{
    if (data28)
        data28->sphericalFlagsFC = flags;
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
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeName(void *wideName)
{
    if (shape != 0)
    {
        PHYStringTemporary s((const wchar_t *)wideName);
        Physics::ShapePrototype *target = shape;
        target->name8 = s;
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

// From
// src/Physics/0x005AF8C0_GraphicsStructures_PHYToBlueprintBuilder_SetShapePhysicsMaterialName.cpp
// FUNCTION: 0x005AF8C0
void GraphicsStructures::PHYToBlueprintBuilder::SetShapePhysicsMaterialName(void *wideName)
{
    if (shape != 0)
    {
        PHYStringTemporary local((const wchar_t *)wideName);
        Physics::ShapePrototype *target = shape;
        target->name74 = local;
        target->b71 = true;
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
        data28 = (PHYToBlueprintData *)new Physics::CylindricalJointPrototype();
        return;
    case 1:
        data28 = (PHYToBlueprintData *)new Physics::D6JointPrototype();
        return;
    case 2:
        data28 = (PHYToBlueprintData *)new Physics::DistanceJointPrototype();
        return;
    case 3:
        data28 = (PHYToBlueprintData *)new Physics::FixedJointPrototype();
        return;
    case 4:
        data28 = (PHYToBlueprintData *)new Physics::PointInPlaneJointPrototype();
        return;
    case 5:
        data28 = (PHYToBlueprintData *)new Physics::PointOnLineJointPrototype();
        return;
    case 6:
        data28 = (PHYToBlueprintData *)new Physics::PrismaticJointPrototype();
        return;
    case 7:
        data28 = (PHYToBlueprintData *)new Physics::PulleyJointPrototype();
        return;
    case 8:
        data28 = (PHYToBlueprintData *)new Physics::RevoluteJointPrototype();
        return;
    case 9:
        data28 = (PHYToBlueprintData *)new Physics::SphericalJointPrototype();
        return;
    default:
        jointType = -1;
        return;
    }
}

// From
// src/Physics/0x005AFC30_GraphicsStructures_PHYToBlueprintBuilder_SetJointTarget.cpp
// FUNCTION: 0x005AFC30
void GraphicsStructures::PHYToBlueprintBuilder::SetJointTarget(void *wideTarget)
{
    if (data28)
        data28->target.Assign((const wchar_t *)wideTarget);
}

// From
// src/Physics/0x005AFC50_GraphicsStructures_PHYToBlueprintBuilder_SetJointLocalAnchors.cpp
// FUNCTION: 0x005AFC50
void GraphicsStructures::PHYToBlueprintBuilder::SetJointLocalAnchors(void *a, void *b)
{
    PHYBlueprintJointData *d = (PHYBlueprintJointData *)data28;
    if (d)
    {
        d->localAnchorA = *(const __m128 *)a;
        d->localAnchorB = *(const __m128 *)b;
    }
}

// From
// src/Physics/0x005AFC80_GraphicsStructures_PHYToBlueprintBuilder_SetJointLocalAxes.cpp
// FUNCTION: 0x005AFC80
void GraphicsStructures::PHYToBlueprintBuilder::SetJointLocalAxes(void *a, void *b)
{
    __m128 *p = (__m128 *)data28;
    if (p)
    {
        p[3] = *(const __m128 *)a;
        p[4] = *(const __m128 *)b;
    }
}

// From
// src/Physics/0x005AFCB0_GraphicsStructures_PHYToBlueprintBuilder_SetJointLocalNormals.cpp
// FUNCTION: 0x005AFCB0
void GraphicsStructures::PHYToBlueprintBuilder::SetJointLocalNormals(void *a, void *b)
{
    __m128 *p = (__m128 *)data28;
    if (p)
    {
        p[1] = *(const __m128 *)a;
        p[2] = *(const __m128 *)b;
    }
}

// From
// src/Physics/0x005AFCE0_GraphicsStructures_PHYToBlueprintBuilder_SetJointMaxForce.cpp
// FUNCTION: 0x005AFCE0
void GraphicsStructures::PHYToBlueprintBuilder::SetJointMaxForce(float maxForce)
{
    if (data28)
        data28->maxForce = maxForce;
}

// From
// src/Physics/0x005AFD00_GraphicsStructures_PHYToBlueprintBuilder_SetJointMaxTorque.cpp
// FUNCTION: 0x005AFD00
void GraphicsStructures::PHYToBlueprintBuilder::SetJointMaxTorque(float torque)
{
    if (data28)
        data28->maxTorque = torque;
}

// From
// src/Physics/0x005AFD20_GraphicsStructures_PHYToBlueprintBuilder_SetJointCollisionEnabled.cpp
// FUNCTION: 0x005AFD20
void GraphicsStructures::PHYToBlueprintBuilder::SetJointCollisionEnabled(bool enabled)
{
    if (data28)
        data28->jointCollisionEnabled = enabled;
}

// From
// src/Physics/0x005AFD40_GraphicsStructures_PHYToBlueprintBuilder_SetD6DriveOrientation.cpp
// FUNCTION: 0x005AFD40
void GraphicsStructures::PHYToBlueprintBuilder::SetD6DriveOrientation(const Quaternion &orientation)
{
    PHYToBlueprintData *d = data28;
    if (d)
    {
        const float *s = (const float *)&orientation;
        d->d6Orientation[0] = s[0];
        d->d6Orientation[1] = s[1];
        d->d6Orientation[2] = s[2];
        d->d6Orientation[3] = s[3];
    }
}

// From
// src/Physics/0x005AFD80_GraphicsStructures_PHYToBlueprintBuilder_SetD6DrivePosition.cpp
// FUNCTION: 0x005AFD80
void GraphicsStructures::PHYToBlueprintBuilder::SetD6DrivePosition(const Math::Vector4f &position)
{
    PHYToBlueprintBuilderData *d = (PHYToBlueprintBuilderData *)data28;
    if (d)
    {
        d->d6Position = position.v;
    }
}

// From
// src/Physics/0x005AFDA0_GraphicsStructures_PHYToBlueprintBuilder_SetD6DriveLinearVelocity.cpp
// FUNCTION: 0x005AFDA0
void GraphicsStructures::PHYToBlueprintBuilder::SetD6DriveLinearVelocity(const Math::Vector4f &v)
{
    if (data28)
    {
        data28->d6LinearVelocity = v.v;
    }
}

// From
// src/Physics/0x005AFDC0_GraphicsStructures_PHYToBlueprintBuilder_SetD6DriveAngularVelocity.cpp
// FUNCTION: 0x005AFDC0
void GraphicsStructures::PHYToBlueprintBuilder::SetD6DriveAngularVelocity(const Math::Vector4f &v)
{
    PHYD6Drive *d = (PHYD6Drive *)data28;
    if (d)
    {
        d->angularVelocity = v.v;
    }
}

// From
// src/Physics/0x005AFDE0_GraphicsStructures_PHYToBlueprintBuilder_SetPulleyPoints.cpp
// FUNCTION: 0x005AFDE0
void GraphicsStructures::PHYToBlueprintBuilder::SetPulleyPoints(const __m128 *a, const __m128 *b)
{
    if (data28 != 0)
    {
        data28->pulleyPointA = *a;
        data28->pulleyPointB = *b;
    }
}

// From
// src/Physics/0x005AFE20_GraphicsStructures_PHYToBlueprintBuilder_SetSphericalSwingAxis.cpp
// FUNCTION: 0x005AFE20
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalSwingAxis(const Math::Vector4f &axis)
{
    char *jointData = (char *)data28;
    if (jointData != 0)
    {
        __m128 v = axis.v;
        *(__m128 *)(jointData + 0xa0) = v;
    }
}

// From
// src/Physics/0x005AFEB0_GraphicsStructures_PHYToBlueprintBuilder_SetD6SwingLimits.cpp
// FUNCTION: 0x005AFEB0
void GraphicsStructures::PHYToBlueprintBuilder::SetD6SwingLimits(float *a, float *b)
{
    if (data28)
    {
        Physics::CopyJointLimitSoftDesc(this, this, (float *)((char *)data28 + 0xc8), a);
        Physics::CopyJointLimitSoftDesc(this, this, (float *)((char *)data28 + 0xd8), b);
    }
}

// From
// src/Physics/0x005AFEF0_GraphicsStructures_PHYToBlueprintBuilder_SetD6TwistLimits.cpp
// FUNCTION: 0x005AFEF0
void GraphicsStructures::PHYToBlueprintBuilder::SetD6TwistLimits(float *a, float *b)
{
    if (data28)
    {
        Physics::CopyJointLimitSoftDesc(this, this, (float *)((char *)data28 + 0xe8), a);
        Physics::CopyJointLimitSoftDesc(this, this, (float *)((char *)data28 + 0xf8), b);
    }
}

// From
// src/Physics/0x005AFF50_GraphicsStructures_PHYToBlueprintBuilder_SetRevoluteLimits.cpp
// FUNCTION: 0x005AFF50
void GraphicsStructures::PHYToBlueprintBuilder::SetRevoluteLimits(float *a, float *b)
{
    if (data28)
    {
        Physics::CopyJointSpringDesc(this, this, (float *)((char *)data28 + 0xa0), a);
        Physics::CopyJointSpringDesc(this, this, (float *)((char *)data28 + 0xac), b);
    }
}

// From
// src/Physics/0x005AFFB0_GraphicsStructures_PHYToBlueprintBuilder_SetSphericalTwistLimits.cpp
// FUNCTION: 0x005AFFB0
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalTwistLimits(float *a, float *b)
{
    if (data28 != 0)
    {
        Physics::CopyJointSpringDesc(this, this, (float *)((char *)data28 + 0xb4), a);
        a = (float *)((char *)data28 + 0xc0);
        Physics::CopyJointSpringDesc(this, this, a, b);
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
    data28 = 0;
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
void GraphicsStructures::PHYToBlueprintBuilder::BeginRoot(void *wideName)
{
    if (data.target != 0)
    {
        if (data.Get()->name != (const wchar_t *)wideName)
            data = (ObjectBlueprint *)0;
        if (data.target != 0)
            return;
    }
    GraphicsStructures::ObjectBlueprint *bp = new GraphicsStructures::ObjectBlueprint();
    data = bp;
    data.Get()->name.Assign((const wchar_t *)wideName);
}

// From
// src/Physics/0x005AFE90_GraphicsStructures_PHYToBlueprintBuilder_SetD6LinearLimit.cpp
namespace Physics
{
void __fastcall CopyJointLimitSoftDesc(void *, void *, float *d, float *s);
}

// FUNCTION: 0x005AFE90
void GraphicsStructures::PHYToBlueprintBuilder::SetD6LinearLimit(const Math::Vector4f &desc)
{
    if (data28)
    {
        Physics::CopyJointLimitSoftDesc(this, (void *)&desc, (float *)((char *)data28 + 0xb8), (float *)&desc);
    }
}

// From
// src/Physics/0x005AFF30_GraphicsStructures_PHYToBlueprintBuilder_SetDistanceSpring.cpp
namespace Physics
{
void __fastcall CopyJointSpringDesc(void *, void *, float *d, float *s);
}

// FUNCTION: 0x005AFF30
void GraphicsStructures::PHYToBlueprintBuilder::SetDistanceSpring(const Math::Vector4f &desc)
{
    if (data28)
    {
        Physics::CopyJointSpringDesc(this, (void *)&desc, (float *)((char *)data28 + 0xa8), (float *)&desc);
    }
}

// From
// src/Physics/0x005AFF90_GraphicsStructures_PHYToBlueprintBuilder_SetRevoluteSpring.cpp
namespace Physics
{
void __fastcall CopyJointSpringDesc(void *, void *, float *d, float *s);
}

// FUNCTION: 0x005AFF90
void GraphicsStructures::PHYToBlueprintBuilder::SetRevoluteSpring(const Math::Vector4f &desc)
{
    if (data28)
    {
        Physics::CopyJointSpringDesc(this, (void *)&desc, (float *)((char *)data28 + 0xc4), (float *)&desc);
    }
}

// From
// src/Physics/0x005AFFF0_GraphicsStructures_PHYToBlueprintBuilder_SetSphericalSwingLimit.cpp
namespace Physics
{
void __fastcall CopyJointSpringDesc(void *, void *, float *d, float *s);
}

// FUNCTION: 0x005AFFF0
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalSwingLimit(const Math::Vector4f &desc)
{
    if (data28)
    {
        Physics::CopyJointSpringDesc(this, (void *)&desc, (float *)((char *)data28 + 0xcc), (float *)&desc);
    }
}

// From
// src/Physics/0x005B0010_GraphicsStructures_PHYToBlueprintBuilder_SetSphericalTwistSpring.cpp
namespace Physics
{
void __fastcall CopyJointSpringDesc(void *, void *, float *d, float *s);
}

// FUNCTION: 0x005B0010
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalTwistSpring(const Math::Vector4f &desc)
{
    if (data28)
    {
        Physics::CopyJointSpringDesc(this, (void *)&desc, (float *)((char *)data28 + 0xd8), (float *)&desc);
    }
}

// From
// src/Physics/0x005B0030_GraphicsStructures_PHYToBlueprintBuilder_SetSphericalSwingSpring.cpp
namespace Physics
{
void __fastcall CopyJointSpringDesc(void *, void *, float *d, float *s);
}

// FUNCTION: 0x005B0030
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalSwingSpring(const Math::Vector4f &desc)
{
    if (data28)
    {
        Physics::CopyJointSpringDesc(this, (void *)&desc, (float *)((char *)data28 + 0xe4), (float *)&desc);
    }
}

// From
// src/Physics/0x005B0050_GraphicsStructures_PHYToBlueprintBuilder_SetSphericalJointSpring.cpp
namespace Physics
{
void __fastcall CopyJointSpringDesc(void *, void *, float *d, float *s);
}

// FUNCTION: 0x005B0050
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalJointSpring(const Math::Vector4f &desc)
{
    if (data28)
    {
        Physics::CopyJointSpringDesc(this, (void *)&desc, (float *)((char *)data28 + 0xf0), (float *)&desc);
    }
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeFadeable(bool)
{
}
