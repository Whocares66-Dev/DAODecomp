#ifndef WIN32
#define WIN32
#endif
#pragma include_alias(                                                                                                 \
    "NxMat34.h",                                                                                                       \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#pragma include_alias(                                                                                                 \
    "NxConvexForceFieldShapeDesc.h",                                                                                   \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Physics/include/NxConvexForceFieldShapeDesc.h")
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#pragma pop_macro("max")
#pragma pop_macro("min")

#include <string.h>
#include <xmmintrin.h>

#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Math/Matrix4x4f.h"
#include "Math/Vector3f.h"
#include "Multithreading/Mutex.h"
#include "Physics/ISimulatable.h"
#include "Physics/ISimulatableNode.h"
#include "Physics/RigidBodyPrototype.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsAllocator.h"
#include "Physics/PhysicsManager.h"
#include "Physics/PhysicsScene.h"
#include "Physics/RigidBodyPrototype.h"
#include "Physics/ShapePrototype.h"

namespace Physics
{
NxVec3 __cdecl ToNxVec3(const float *v);
NxMat34 __cdecl ToNxMat34(const float *m);
void __cdecl SetActorObjectId(NxActor *actor, unsigned int id);
void __cdecl SetActorOwner(NxActor *actor, PhysicsActor *owner);
void __cdecl SetShapeOwner(NxShape *shape, PhysicsActor *owner);
void __cdecl SetShapeVolume(NxShape *shape, float volume);
void __cdecl SetShapeAllowEmitterSpawn(NxShape *shape, unsigned char allow);
} // namespace Physics

namespace Physics
{
__forceinline const float *PositionOf(RigidBodyPrototype *p)
{
    return &p->position.x;
}
__forceinline int TypeOf(RigidBodyPrototype *p)
{
    return p->bodyType;
}
__forceinline bool RespondsTo(RigidBodyPrototype *p)
{
    return p->collisionResponseEnabled;
}
__forceinline void AddDescShape(NxActorDesc_Template<PhysicsAllocator> &d, NxShapeDesc *s)
{
    d.shapes.pushBack(s);
}
} // namespace Physics

// FUNCTION: 0x00820470
bool Physics::PhysicsActor::Create(RigidBodyPrototype *proto, void *owner, int group, bool forceStatic)
{
    ISimulatableNode *ownerNode = static_cast<ISimulatableNode *>(owner);
    unk20 = forceStatic;
    unk40 = TypeOf(proto);
    name = proto->GetName();
    jointPrototypes = proto->joints;
    node = ownerNode;

    ECBase::ECDynArray<RigidBodyPrototype *> bodies;
    if (proto->bodyType == 2 && proto->shapes.size() > 1)
    {
        proto->SplitByShape(bodies);
    }
    else
    {
        bodies.push_back(proto);
    }

    bool failed = false;
    for (unsigned int i = 0; i < bodies.size(); ++i)
    {
        RigidBodyPrototype *body = bodies[i];
        ECBase::ECDynArray<ShapePrototype *> &prototypes = body->shapes;
        ECBase::ECDynArray<NxShapeDesc *> shapeDescs;
        NxActorDesc_Template<PhysicsAllocator> desc;
        desc.globalPose.t = ToNxVec3(PositionOf(proto));
        bool shapesOK = true;
        for (ShapePrototype **it = prototypes.Begin(); it != prototypes.End(); ++it)
        {
            if (!CreateShapeDesc(&shapeDescs, *it))
            {
                shapesOK = false;
                continue;
            }
            NxShapeDesc *shape = shapeDescs.Back();
            if (group == 5)
            {
                shape->group = 5;
            }
            else if (group == 3)
            {
                shape->group = 3;
            }
            else if (group == 8)
            {
                shape->group = 8;
            }
            AddDescShape(desc, shape);
        }
        if (!shapesOK)
        {
            reinterpret_cast<ISimulatable *>(ownerNode->GetOwnerSimulatable())->GetAnimatable();
        }
        if (desc.shapes.size() == 0)
        {
            continue;
        }

        NxBodyDesc bodyDesc;
        if (!unk20 && body->bodyType != 2)
        {
            desc.body = &bodyDesc;
            desc.density = body->density;
            if (desc.density == 0.0f)
            {
                desc.density = 9.999999974752427e-07f;
            }
        }
        else
        {
            desc.body = 0;
        }
        desc.flags |= RespondsTo(body) ? 0 : NX_AF_DISABLE_RESPONSE;
        if (node)
        {
            Math::Matrix4x4f pose;
            node->GetWorldMatrix(&pose);
            desc.globalPose = ToNxMat34((float *)&pose);
        }
        desc.flags |= NX_AF_USER_ACTOR_PAIR_FILTERING;
        desc.group = (NxActorGroup)group;
        unk48 = group;

        int len = (int)body->GetName().size();
        if (len > 0)
        {
            desc.name = new char[len + 1];
            if (desc.name)
            {
                strcpy(const_cast<char *>(desc.name), body->GetName().ToNarrow().c_str());
            }
        }

        PhysicsScene *lockScene = scene;
        lockScene->mutex.Lock(-1);
        PhysicsManager::Get()->Lock(true);
        NxActor *actor = scene->nxScene->createActor(desc);
        if (!actor)
        {
            failed = true;
            continue;
        }
        actor->resetUserActorPairFiltering();
        unsigned int id = 0;
        if (node)
        {
            ISimulatable *sim = reinterpret_cast<ISimulatable *>(node->GetOwnerSimulatable());
            if (sim)
            {
                id = sim->vf20();
            }
        }
        SetActorObjectId(actor, id);
        SetActorOwner(actor, this);
        AddShapesOf(actor);

        unsigned int count = prototypes.size();
        NxShape *const *actorShapes = actor->getShapes();
        if (count == actor->getNbShapes())
        {
            for (unsigned int j = 0; j < count; ++j)
            {
                SetShapeOwner(actorShapes[j], this);
                float volume = prototypes[j]->volume;
                SetShapeVolume(actorShapes[j], volume);
                unsigned char allow = prototypes[j]->allowEmitterSpawn;
                SetShapeAllowEmitterSpawn(actorShapes[j], allow);
            }
        }
        if (IsKinematic())
        {
            actor->raiseBodyFlag(NX_BF_KINEMATIC);
        }
        shapeDescs.DeleteAll(true);
        PhysicsScene *currentScene = scene;
        PhysicsManager::Get()->Unlock();
        currentScene->mutex.Unlock();
        nxActors.push_back(actor);
    }
    if (bodies[0] != proto)
    {
        bodies.DeleteAll(false);
    }
    if (IsDynamic())
    {
        scene->AddDynamicActor(this);
    }
    return failed;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
#include "ECBase/ECDynArrayOps.h"
