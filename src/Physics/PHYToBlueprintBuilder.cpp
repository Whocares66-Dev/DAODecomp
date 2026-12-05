// The original translation unit of the object 0x005AED20..0x005B0580 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// Physics' free functions: the PhysX conversions and the actor / shape
// user-record accessors, in ascending exe address order.
#ifndef WIN32
#define WIN32
#endif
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

#include "Physics/JointPrototype.h"
#include "Physics/D6JointPrototype.h"
#include "Physics/D6Joint.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsScene.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
#include <limits>
#pragma intrinsic(_ReadWriteBarrier)

extern const float DAT_00B2740C;

namespace Physics
{
NxVec3 ToNxVec3(const float *value);

void *__cdecl ToNxQuat(void *out, void *in);

NxJointLimitSoftDesc ToNxJointLimitSoftDesc(const void *value);

NxJointDriveDesc ToNxJointDriveDesc(const void *value);

int ToNxD6JointMotion(int *motion);

int ToNxJointProjectionMode(int *mode);

// Startup-constructed empty string preceding Physics::s_infinity (0x00C39AB4; init 0x00AD3810, atexit 0x00AD8A70).
#pragma bss_seg(push, ".bss$jp")

static ECBase::ECString s_physicsDefaultName;

#pragma bss_seg(pop)

static const float s_infinity = std::numeric_limits<float>::infinity();

// Called after the drive members and position have been constructed, before
// orientation. The two constructors schedule the zero stores differently.
__forceinline void D6JointPrototype::InitializeDrives(D6JointPrototype *__restrict p, bool named)
{
    static_cast<volatile float &>(p->xDrive.spring) = 0.0f;
    static_cast<volatile float &>(p->xDrive.damping) = 0.0f;
    p->xDrive.type = 0;
    p->xDrive.forceLimit = s_infinity;
    p->yDrive.type = 0;
    static_cast<volatile float &>(p->yDrive.spring) = 0.0f;
    static_cast<volatile float &>(p->yDrive.damping) = 0.0f;
    p->yDrive.forceLimit = s_infinity;
    p->zDrive.type = 0;
    static_cast<volatile float &>(p->zDrive.spring) = 0.0f;
    static_cast<volatile float &>(p->zDrive.damping) = 0.0f;
    p->zDrive.forceLimit = s_infinity;
    p->swingDrive.type = 0;
    static_cast<volatile float &>(p->swingDrive.spring) = 0.0f;
    static_cast<volatile float &>(p->swingDrive.damping) = 0.0f;
    p->swingDrive.forceLimit = s_infinity;
    if (named)
    {
        p->twistDrive.type = 0;
        p->twistDrive.spring = 0.0f;
        p->twistDrive.damping = 0.0f;
    }
    else
    {
        p->twistDrive.type = 0;
        static_cast<volatile float &>(p->twistDrive.spring) = 0.0f;
        static_cast<volatile float &>(p->twistDrive.damping) = 0.0f;
    }
    p->twistDrive.forceLimit = s_infinity;
    p->slerpDrive.type = 0;
    if (named)
    {
        p->slerpDrive.spring = 0.0f;
        p->slerpDrive.damping = 0.0f;
    }
    else
    {
        static_cast<volatile float &>(p->slerpDrive.spring) = 0.0f;
        static_cast<volatile float &>(p->slerpDrive.damping) = 0.0f;
    }
    p->slerpDrive.forceLimit = s_infinity;
    static_cast<volatile float &>(p->drivePosition.x) = 0.0f;
    static_cast<volatile float &>(p->drivePosition.y) = 0.0f;
    static_cast<volatile float &>(p->drivePosition.z) = 0.0f;
}

} // namespace Physics

#include "Physics/FixedJoint.h"
#include "Physics/FixedJointPrototype.h"

// The executable folds this override into JointPrototype::GetMemoryFootprint.
void Physics::FixedJointPrototype::GetMemoryFootprint(int *size, int *other)
{
    *size = sizeof(*this);
    *other = 0;
}

namespace Physics
{
NxVec3 __cdecl ToNxVec3(const float *v);

// From
// src/Physics/0x005AF270_Physics_FixedJointPrototype_FixedJointPrototype.cpp

} // namespace Physics

#include "Physics/PointInPlaneJoint.h"
#include "Physics/PointInPlaneJointPrototype.h"

// The executable folds this override into JointPrototype::GetMemoryFootprint.
void Physics::PointInPlaneJointPrototype::GetMemoryFootprint(int *size, int *other)
{
    *size = sizeof(*this);
    *other = 0;
}

#include "Physics/PointOnLineJoint.h"
#include "Physics/PointOnLineJointPrototype.h"

// The executable folds this override into JointPrototype::GetMemoryFootprint.
void Physics::PointOnLineJointPrototype::GetMemoryFootprint(int *size, int *other)
{
    *size = sizeof(*this);
    *other = 0;
}

#include "Physics/PrismaticJoint.h"
#include "Physics/PrismaticJointPrototype.h"

// The executable folds this override into JointPrototype::GetMemoryFootprint.
void Physics::PrismaticJointPrototype::GetMemoryFootprint(int *size, int *other)
{
    *size = sizeof(*this);
    *other = 0;
}

#include "Quaternion.h"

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
};

#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#include <NxController.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include "Physics/RigidBodyPrototype.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Physics/ActorUserRecord.h"
#include "Physics/ShapeUserRecord.h"
#include "Physics/ISimulatable.h"
#include "Physics/Contact.h"
#include "GraphicsStructures/Object.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include "Math/Matrix4x4f.h"
#include "Math/VectorUA4f.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashMap.h"
#include "Physics/MaterialPrototype.h"
#include "SmartData/Attribute.h"
#include "GeodesicSphere.h"
#include "Physics/PhysicsCloth.h"
#include "Physics/MeshFootprint.h"
#include "Console/Console.h"
#include "Physics/PhysicsNxActorVariableSet.h"
#include "Physics/ShapePrototype.h"

// The records are built in place without an unwind entry (no matching placement
// delete): the exe's setters call the constructor on operator new's result with
// no exception frame.
inline void *__cdecl operator new(size_t, Physics::ActorUserRecord *where) throw()
{
    return where;
}

inline void *__cdecl operator new(size_t, Physics::ShapeUserRecord *where) throw()
{
    return where;
}

namespace Physics
{
class PhysicsObject;

GeodesicSphere *GetGeodesicSphere();

void __stdcall CopyJointLimitSoftDesc(float *dest, float *src);

void __stdcall CopyJointSpringDesc(float *dest, float *src);

RigidBodyPrototype *__cdecl MakeBoxBodyPrototype(const Vector3f *shapeArg, const Vector3f *position,
                                                 const Math::VectorUA4f *rotation);

RigidBodyPrototype *MakeCapsuleBody(float radius, float height, float *pos, const Math::VectorUA4f &orientation);

void *__cdecl GetControllerUser(NxActor *actor);

PhysicsActor *__cdecl GetActorOwner(NxActor *actor);

int __cdecl GetActorSoundMaterial(NxActor *actor);

int __cdecl GetActorRoomId(NxActor *actor);

void __cdecl SetActorObjectId(NxActor *actor, int objectId);

void __cdecl SetActorOwner(NxActor *actor, void *owner);

void __cdecl SetActorSoundMaterial(NxActor *actor, int soundMaterial);

void __cdecl SetActorRoomId(NxActor *actor, int roomId);

float __cdecl GetShapeVolume(NxShape *shape);

unsigned char __cdecl GetShapeAllowEmitterSpawn(NxShape *shape);

void *__cdecl GetShapeOwner(NxShape *shape);

void __cdecl SetShapeVolume(NxShape *shape, float volume);

void __cdecl SetShapeAllowEmitterSpawn(NxShape *shape, unsigned char allow);

void __cdecl SetShapeOwner(NxShape *shape, void *owner);

void __cdecl DestroyActorUserRecord(NxActor *actor);

void __cdecl DestroyShapeUserRecord(NxShape *shape);

unsigned int __cdecl GetActorObjectId(NxActor *actor);

// the table in ecx (a thiscall caller's this), edx unused, the key on the stack
void __fastcall EraseAndDeleteMaterialRecord(ECBase::ECHashMap<unsigned int, MaterialPrototype *> *table,
                                             const unsigned int *unused, const unsigned int &key);

// the shape slot in ecx (a thiscall caller's this), the margin on the stack
NxShapeDesc *__fastcall MakeTriggerBoxShapeDesc(NxShape *const &shape, float margin);

int __cdecl ToNxJointProjectionMode(int *mode);

int __cdecl ToNxD6JointMotion(int *motion);

int ToNxEnum(int *p);

int __cdecl ToNxPlatform(int *platform);

NxHeightFieldAxis __cdecl ToNxControllerUpAxis(int *axis);

int __cdecl ToNxControllerAction(int *action);

unsigned int __cdecl FromNxTriggerFlags(unsigned int *flags);

unsigned long long __cdecl FromNxControllersHit(const NxControllersHit *hit);

NxJointLimitDesc __cdecl ToNxJointLimitDesc(const float *in);

NxJointDriveDesc __cdecl ToNxJointDriveDesc(const void *in);

NxJointLimitSoftDesc __cdecl ToNxJointLimitSoftDesc(const void *in);

NxMotorDesc __cdecl ToNxMotorDesc(const float *in);

NxMeshData __cdecl CopyNamedDesc(const void *src);

double *__cdecl ToNxExtendedVec3(double *out, const float *in);

float *__cdecl ToNxVec3FromDoubles(float *out, const double *src);

float *__cdecl ToNxVec3FromVector4(float *dst, const float *vector4);

NxMat34 __cdecl ToNxMat34(const float *src);

void *__cdecl FromNxMat34(void *outMatrix, void *nxMat34);

} // namespace Physics

template __declspec(noinline) void std::vector<Physics::RigidBodyPrototype *>::resize(unsigned);

#include "GraphicsStructures/ObjectNodeUsePoint.h"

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

// FUNCTION: 0x005AFF90
void GraphicsStructures::PHYToBlueprintBuilder::SetRevoluteSpring(const Math::Vector4f &desc)
{
    if (data28)
    {
        Physics::CopyJointSpringDesc(this, (void *)&desc, (float *)((char *)data28 + 0xc4), (float *)&desc);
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

// FUNCTION: 0x005AFFF0
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalSwingLimit(const Math::Vector4f &desc)
{
    if (data28)
    {
        Physics::CopyJointSpringDesc(this, (void *)&desc, (float *)((char *)data28 + 0xcc), (float *)&desc);
    }
}

// FUNCTION: 0x005B0010
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalTwistSpring(const Math::Vector4f &desc)
{
    if (data28)
    {
        Physics::CopyJointSpringDesc(this, (void *)&desc, (float *)((char *)data28 + 0xd8), (float *)&desc);
    }
}

// FUNCTION: 0x005B0030
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalSwingSpring(const Math::Vector4f &desc)
{
    if (data28)
    {
        Physics::CopyJointSpringDesc(this, (void *)&desc, (float *)((char *)data28 + 0xe4), (float *)&desc);
    }
}

// FUNCTION: 0x005B0050
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalJointSpring(const Math::Vector4f &desc)
{
    if (data28)
    {
        Physics::CopyJointSpringDesc(this, (void *)&desc, (float *)((char *)data28 + 0xf0), (float *)&desc);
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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeFadeable(bool)
{
}

// FUNCTION: 0x005B0560
int GraphicsStructures::ObjectNodeUsePoint::GetKind()
{
    return 15;
}
