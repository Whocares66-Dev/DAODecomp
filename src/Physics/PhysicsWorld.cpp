// The original translation unit of the object 0x008362B0..0x00837640 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "VC8StringOperations.h"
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

#include "Physics/CylindricalJoint.h"
#include "Physics/CylindricalJointPrototype.h"

namespace Physics
{
NxVec3 __cdecl ToNxVec3(const float *v);

}

#include "Physics/SphericalJointPrototype.h"
#include "Physics/SphericalJoint.h"

namespace Physics
{
NxJointLimitDesc ToNxJointLimitDesc(const float *value);

__forceinline SphericalJointPrototype::Limit::Limit()
{
}

__forceinline SphericalJointPrototype::Limit::Limit(float value, float restitution, float hardness)
    : value(value), restitution(restitution), hardness(hardness)
{
}

__forceinline SphericalJointPrototype::TwistSettings::TwistSettings() : projectionDistance(0.01f)
{
    low.value = 0.0f;
    low.restitution = 0.0f;
    high.value = 0.0f;
    high.restitution = 0.0f;
    low.hardness = 1.0f;
    high.hardness = 1.0f;
}

__forceinline SphericalJointPrototype::TwistSettings::TwistSettings(float distance) : projectionDistance(distance)
{
    low.hardness = 1.0f;
    high.hardness = 1.0f;
    low.value = 0.0f;
    low.restitution = 0.0f;
    high.value = 0.0f;
    high.restitution = 0.0f;
}

__forceinline SphericalJointPrototype::Springs::Springs()
{
    twist.spring = 0.0f;
    twist.damper = 0.0f;
    twist.targetValue = 0.0f;
    swing.spring = 0.0f;
    swing.damper = 0.0f;
    swing.targetValue = 0.0f;
    joint.spring = 0.0f;
    joint.damper = 0.0f;
    joint.targetValue = 0.0f;
}

} // namespace Physics

#include "Physics/PulleyJointPrototype.h"
#include "Physics/PulleyJoint.h"

namespace Physics
{
NxMotorDesc ToNxMotorDesc(const float *value);

}

#include "Physics/FixedJoint.h"
#include "Physics/FixedJointPrototype.h"

namespace Physics
{
// From
// src/Physics/0x005AF270_Physics_FixedJointPrototype_FixedJointPrototype.cpp

}

#include "Physics/PhysicsWorld.h"
#include "EC/ITimer.h"
#include "Physics/PhysicsManager.h"
#include "Physics/PhysicsObject.h"
#include "Physics/DebugLineBatch.h"
#include "ECBase/ECDynArrayOps.h"

extern const float g_physicsGravityZ = -9.8f;

__forceinline void AddScene(std::vector<unsigned int> &v, const unsigned int &value, NxScene *sdk,
                            Physics::PhysicsScene *scene)
{
    sdk->userData = scene;
    v.push_back(value);
}

// From src/Physics/0x008370C0_Physics_PhysicsWorld_BeginUpdate.cpp

#include "Physics/PointInPlaneJoint.h"
#include "Physics/PointInPlaneJointPrototype.h"
#include "Physics/PointOnLineJoint.h"
#include "Physics/PointOnLineJointPrototype.h"
#include "Physics/PrismaticJoint.h"
#include "Physics/PrismaticJointPrototype.h"

inline Physics::PrismaticJointPrototype::PrismaticJointPrototype(const ECBase::ECString &name) : JointPrototype(name)
{
}

inline Physics::PrismaticJointPrototype::~PrismaticJointPrototype()
{
}

#include "Physics/IPhysicsWorld.h"

void operator delete(void *) throw();

namespace Physics
{
// FUNCTION: 0x008362B0
void *D6JointPrototype::CreateJoint(ActorRef *a, ActorRef *b)
{
    NxD6JointDesc desc;
    PhysicsActor *actorA = reinterpret_cast<PhysicsActor *>(a);
    PhysicsActor *actorB = reinterpret_cast<PhysicsActor *>(b);
    NxActor *actor0 = actorA->GetNxActor(0);
    NxActor *actor1 = actorB->GetNxActor(0);
    PhysicsScene *owner = actorA->scene;
    NxScene *scene = owner->nxScene;
    desc.actor[0] = actor0;
    desc.actor[1] = actor1;
    desc.localNormal[0] = ToNxVec3(&localAxisA.x);
    desc.localNormal[1] = ToNxVec3(&localAxisB.x);
    desc.localAxis[0] = ToNxVec3(&localNormalA.x);
    desc.localAxis[1] = ToNxVec3(&localNormalB.x);
    desc.localAnchor[0] = ToNxVec3(&localAnchorA.x);
    desc.localAnchor[1] = ToNxVec3(&localAnchorB.x);
    desc.maxForce = maxForce;
    desc.maxTorque = maxTorque;
    desc.jointFlags |= (collisionEnabled == 1);
    desc.xMotion = static_cast<NxD6JointMotion>(ToNxD6JointMotion(&xMotion));
    desc.yMotion = static_cast<NxD6JointMotion>(ToNxD6JointMotion(&yMotion));
    desc.zMotion = static_cast<NxD6JointMotion>(ToNxD6JointMotion(&zMotion));
    desc.swing1Motion = static_cast<NxD6JointMotion>(ToNxD6JointMotion(&swing1Motion));
    desc.swing2Motion = static_cast<NxD6JointMotion>(ToNxD6JointMotion(&swing2Motion));
    desc.twistMotion = static_cast<NxD6JointMotion>(ToNxD6JointMotion(&twistMotion));
    desc.linearLimit = ToNxJointLimitSoftDesc(&linearLimit);
    desc.swing1Limit = ToNxJointLimitSoftDesc(&swing1Limit);
    desc.swing2Limit = ToNxJointLimitSoftDesc(&swing2Limit);
    desc.twistLimit.low = ToNxJointLimitSoftDesc(&twistLow);
    desc.twistLimit.high = ToNxJointLimitSoftDesc(&twistHigh);
    desc.xDrive = ToNxJointDriveDesc(&xDrive);
    desc.yDrive = ToNxJointDriveDesc(&yDrive);
    desc.zDrive = ToNxJointDriveDesc(&zDrive);
    desc.swingDrive = ToNxJointDriveDesc(&swingDrive);
    desc.twistDrive = ToNxJointDriveDesc(&twistDrive);
    desc.slerpDrive = ToNxJointDriveDesc(&slerpDrive);
    desc.drivePosition = ToNxVec3(&drivePosition.x);
    {
        NxQuat q;
        desc.driveOrientation = *static_cast<NxQuat *>(ToNxQuat(&q, &driveOrientation.x));
    }
    desc.driveLinearVelocity = ToNxVec3(&driveLinearVelocity.x);
    desc.driveAngularVelocity = ToNxVec3(&driveAngularVelocity.x);
    desc.projectionMode = static_cast<NxJointProjectionMode>(ToNxJointProjectionMode(&projectionMode));
    desc.projectionDistance = projectionDistance;
    desc.projectionAngle = projectionAngle;
    desc.gearRatio = gearRatio;
    desc.flags = GetFlags();
    if (!desc.isValid())
        return 0;
    NxJoint *joint = scene->createJoint(desc);
    return new D6Joint(joint);
}

} // namespace Physics

// FUNCTION: 0x00836DD0
Physics::JointPrototype *Physics::FixedJointPrototype::Clone()
{
    JointPrototype *result = new FixedJointPrototype(L"");
    CopyCommonFieldsTo(result);
    return result;
}

// FUNCTION: 0x00836E80
Physics::JointPrototype *Physics::PointInPlaneJointPrototype::Clone()
{
    JointPrototype *n = new PointInPlaneJointPrototype(L"");
    CopyCommonFieldsTo(n);
    return n;
}

// FUNCTION: 0x00836F30
Physics::JointPrototype *Physics::PointOnLineJointPrototype::Clone()
{
    JointPrototype *r = new PointOnLineJointPrototype(L"");
    this->CopyCommonFieldsTo(r);
    return r;
}

// FUNCTION: 0x00836FE0
Physics::JointPrototype *Physics::PrismaticJointPrototype::Clone()
{
    JointPrototype *result = new PrismaticJointPrototype(L"");
    CopyCommonFieldsTo(result);
    return result;
}

// From src/Physics/0x00837090_Physics_IPhysicsWorld_IPhysicsWorld.cpp
// FUNCTION: 0x00837090 Physics::IPhysicsWorld::~IPhysicsWorld

// From
// src/Physics/0x008370A0_Physics_IPhysicsWorld_scalardeletingdestructor.cpp
// FUNCTION: 0x008370A0
Physics::IPhysicsWorld *Physics::IPhysicsWorld::DeletingDestructor(unsigned char flags)
{
    this->IPhysicsWorld::~IPhysicsWorld();
    if (flags & 1)
    {
        operator delete(this);
    }
    return this;
}

// FUNCTION: 0x008370C0
void Physics::PhysicsWorld::BeginUpdate()
{
    updatePending = true;
    unk14 = 0;
    unk18 = 0;
    PhysicsManager::Get()->GetTimer()->Update(0.0f);
}

// From src/Physics/0x008370F0_Physics_PhysicsWorld_StepScene.cpp
// FUNCTION: 0x008370F0
void Physics::PhysicsWorld::StepScene(Physics::PhysicsScene *scene)
{
    if (scene != 0 && this->updatePending)
    {
        scene->mutex.Lock(-1);
        scene->Simulate();
        scene->FetchResults();
        scene->PostFetchResults();
        scene->mutex.Unlock();
    }
}

// From src/Physics/0x00837130_Physics_PhysicsWorld_UpdateScene.cpp
// FUNCTION: 0x00837130
void Physics::PhysicsWorld::UpdateScene(void *scene)
{
    StepScene((PhysicsScene *)scene);
    UpdateDebugLines(scene);
    this->updatePending = false;
}

// From src/Physics/0x00837160_Physics_PhysicsWorld_vfunction5.cpp
// FUNCTION: 0x00837160
void Physics::PhysicsWorld::vfunction5(void *a, void *obj)
{
    ((PhysicsObject *)obj)->FindActorByLooseName(*(const ECBase::ECString *)a);
}

// From src/Physics/0x00837180_Physics_PhysicsWorld_vfunction6.cpp
// FUNCTION: 0x00837180
void Physics::PhysicsWorld::vfunction6(void *a, void *obj)
{
    ((Physics::PhysicsObject *)obj)->ReleaseActor(a);
}

// From src/Physics/0x008371A0_Physics_PhysicsWorld_UpdateDebugLines.cpp
// FUNCTION: 0x008371A0
void Physics::PhysicsWorld::UpdateDebugLines(void *scene)
{
    unsigned int cnt;
    void *a;
    void *b;
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    if (scene != 0 && mgr->IsDebugVisualizationEnabled())
    {
        mgr->Lock(1);
        Physics::DebugLineBatch *batch = Physics::DebugLineBatch::Get();
        batch->Clear();
        int idx = mgr->GetSceneIndex((PhysicsScene *)scene);
        if (idx >= 0)
        {
            cnt = 0;
            a = 0;
            b = 0;
            mgr->GetDebugRenderable(idx, &cnt, (Vector3f **)&a, (unsigned int **)&b);
            if (cnt > 0)
                batch->AddLines(cnt, a, b);
            mgr->Unlock();
        }
    }
}

// From src/Physics/0x00837250_Physics_PhysicsWorld_AddImpulseToAllActors.cpp
// FUNCTION: 0x00837250
void Physics::PhysicsWorld::AddImpulseToAllActors(unsigned int index, float *a, float *b)
{
    scenes[index]->AddImpulseToAllActors(a, b);
}

// From src/Physics/0x008372B0_Physics_PhysicsWorld_AddRadialImpulse.cpp
// FUNCTION: 0x008372B0
void Physics::PhysicsWorld::AddRadialImpulse(unsigned int index, const float *position, float magnitude, float radius)
{
    scenes[index]->AddRadialImpulse(position, magnitude, radius);
}

// From src/Physics/0x00837300_Physics_PhysicsWorld_ReleaseScene.cpp
// FUNCTION: 0x00837300
void Physics::PhysicsWorld::ReleaseScene(IPhysicsScene *scene)
{
    if (scene != 0)
    {
        delete scene;
    }
    void *p = scene;
    scenes.RemoveValue((PhysicsScene *)p);
}

// From src/Physics/0x00837330_Physics_PhysicsWorld_PhysicsWorld.cpp
// FUNCTION: 0x00837330
Physics::PhysicsWorld::PhysicsWorld(void *arg) : scenes(0)
{
    physicsSdk = (NxPhysicsSDK *)arg;
    unk14 = 0;
    unk18 = 0;
    updatePending = false;
}

// From src/Physics/0x008373A0_Physics_PhysicsWorld_PhysicsWorld.cpp
// FUNCTION: 0x008373A0
Physics::PhysicsWorld::~PhysicsWorld()
{
    scenes.DeleteAll(false);
}

// From src/Physics/0x00837410_Physics_PhysicsWorld_CreateScene.cpp
// FUNCTION: 0x00837410
Physics::PhysicsScene *Physics::PhysicsWorld::CreateScene(int flag)
{
    static const float s_maxTimestepSeconds = 1.0f / 30.0f;
    NxScene *sdkScene;
    {
        NxSceneDesc desc;
        desc.gravity.x = 0.0f;
        desc.gravity.y = 0.0f;
        desc.gravity.z = g_physicsGravityZ;
        desc.maxTimestep = s_maxTimestepSeconds;
        desc.maxIter = 1;
        desc.flags = 0x40;

        PhysicsManager *mgr = PhysicsManager::Get();
        mgr->Lock(1);
        sdkScene = physicsSdk->createScene(desc);
        mgr = PhysicsManager::Get();
        mgr->Unlock();
    }
    NxMaterial *h = sdkScene->getMaterialFromIndex(0);
    h->setRestitution(0.5f);
    h->setStaticFriction(0.5f);
    h->setDynamicFriction(0.5f);

    PhysicsScene *scene = new PhysicsScene(sdkScene, this, (bool &)flag);
    AddScene((std::vector<unsigned int> &)scenes, (unsigned int)scene, sdkScene, scene);
    return scene;
}

// Folded with ECBase::ECDynArray<Physics::PhysicsActor *>::DeleteAll (0x0081EEB0).
template void ECBase::ECDynArray<Physics::PhysicsScene *>::DeleteAll(bool);
