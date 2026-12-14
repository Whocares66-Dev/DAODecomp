#include "PCH/PhysicsPCH.h"
#ifndef WIN32
#define WIN32
#endif
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#include <cloth/NxCloth.h>
#include <cloth/NxClothMesh.h>
#include <NxStream.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include <vector>
#include "Physics/PhysicsCloth.h"
#include "Physics/PhysicsScene.h"
#include "Physics/PhysicsObject.h"
#include "Physics/PhysicsActor.h"
#include "Physics/MemoryStreamAdapters.h"
#include "Physics/MemoryStream.h"
#include "Math/Sphere.h"
#include "Math/Matrix4x4f.h"
#include "Physics/MeshFootprint.h"
#include "GraphicsStructures/ClothDescription.h"
#include "Physics/NxConversions.h"

// FUNCTION: 0x00AD3810 `dynamic initializer for 'ECBase::ECDynArray<GraphicsStructures::ClothAttachment>::s_default''
// FUNCTION: 0x00AD8A70 `dynamic atexit destructor for 'ECBase::ECDynArray<GraphicsStructures::ClothAttachment>::s_default''

namespace Physics
{
NxGroupsMask __cdecl ToNxGroupsMask(const NxGroupsMask &mask);
NxMeshData __cdecl CopyNamedDesc(const MeshFootprint *src);
} // namespace Physics

// From src/Physics/0x00830240_Physics_PhysicsCloth_FreeMeshData.cpp
// FUNCTION: 0x00830240
void Physics::PhysicsCloth::FreeMeshData()
{
    if (meshData != 0)
    {
        ::operator delete(meshData->verticesPosBegin);
        ::operator delete(meshData->numVerticesPtr);
        ::operator delete(meshData->indicesBegin);
        ::operator delete(meshData->numIndicesPtr);
        ::operator delete(meshData->parentIndicesBegin);
        ::operator delete(meshData->numParentIndicesPtr);
        ::operator delete(meshData);
        meshData = 0;
    }
}

// From src/Physics/0x008302B0_Physics_PhysicsCloth_PutToSleep.cpp
// FUNCTION: 0x008302B0
void Physics::PhysicsCloth::PutToSleep()
{
    nxCloth->putToSleep();
}

// From src/Physics/0x008302C0_Physics_PhysicsCloth_IsDynamic.cpp
// FUNCTION: 0x008302C0
bool Physics::PhysicsCloth::IsDynamic()
{
    return !(nxCloth->getFlags() & NX_CLF_STATIC);
}

// From src/Physics/0x008302E0_Physics_PhysicsCloth_SetStatic.cpp
// FUNCTION: 0x008302E0
void Physics::PhysicsCloth::SetStatic()
{
    nxCloth->setFlags(nxCloth->getFlags() | NX_CLF_STATIC);
}

// From src/Physics/0x00830310_Physics_PhysicsCloth_ClearStatic.cpp
// FUNCTION: 0x00830310
void Physics::PhysicsCloth::ClearStatic()
{
    nxCloth->setFlags(nxCloth->getFlags() & ~NX_CLF_STATIC);
}

// From src/Physics/0x00830340_Physics_PhysicsCloth_GetMemoryFootprint.cpp
// FUNCTION: 0x00830340
void Physics::PhysicsCloth::GetMemoryFootprint(int *size, int *other)
{
    *size = 0;
    *other = 0;
}

// From src/Physics/0x00830360_Physics_PhysicsCloth_PhysicsCloth.cpp
// FUNCTION: 0x00830360
Physics::PhysicsCloth::PhysicsCloth(GraphicsStructures::ClothDescription *description, MeshFootprint *meshData,
                                    PhysicsObject *physicsObject, ISimulatableNode *simulatableNode)
{
    this->description = description;
    this->meshData = meshData;
    this->physicsObject = physicsObject;
    this->scene = physicsObject->scene;
    this->simulatableNode = simulatableNode;
    this->nxCloth = 0;
    this->nxClothMesh = 0;
    this->collisionGroup = 2;
}

// From src/Physics/0x008303A0_Physics_PhysicsCloth_PhysicsCloth.cpp
// FUNCTION: 0x008303A0
Physics::PhysicsCloth::~PhysicsCloth()
{
    if (simulatableNode != 0)
    {
        simulatableNode->ClearPhysicsActor();
    }
    FreeMeshData();
}

// From src/Physics/0x00830410_Physics_PhysicsCloth_WakeUp.cpp
// FUNCTION: 0x00830410
void Physics::PhysicsCloth::WakeUp()
{
    nxCloth->wakeUp(description->wakeUpCounter);
}

// From src/Physics/0x00830430_Physics_PhysicsCloth_CreateClothMesh.cpp
// FUNCTION: 0x00830430
bool Physics::PhysicsCloth::CreateClothMesh()
{
    if (nxClothMesh != 0)
    {
        return false;
    }
    Physics::MemoryStream *ms = description->clothMeshStream;
    if (ms == 0)
    {
        return false;
    }
    Physics::MemoryReadStream buf = ms->MakeReadStream();
    NxClothMesh *res = scene->nxScene->getPhysicsSDK().createClothMesh(buf);
    nxClothMesh = res;
    return res != 0;
}

// From src/Physics/0x008304F0_Physics_PhysicsCloth_AttachToShapes.cpp
// FUNCTION: 0x008304F0
void Physics::PhysicsCloth::AttachToShapes()
{
    ECBase::ECDynArray<GraphicsStructures::ClothAttachment> &attachments = description->attachments;
    unsigned count = attachments.size();
    for (unsigned i = 0; i < count; ++i)
    {
        GraphicsStructures::ClothAttachment &attachment = attachments[i];
        if (attachment.type == 1)
        {
            ECBase::ECDynArray<PhysicsActor *> &actors = physicsObject->actors;
            for (unsigned j = 0; j < actors.size(); ++j)
            {
                NxActor *actor = actors[j]->GetNxActor(0);
                int actorIndex = 1;
                while (actor != 0)
                {
                    for (unsigned k = 0; k < actor->getNbShapes(); ++k)
                    {
                        NxShape *shape = actor->getShapes()[k];
                        nxCloth->attachToShape(shape, attachment.flags);
                        NxGroupsMask mask = shape->getGroupsMask();
                        mask.bits0 |= 0x800000;
                        shape->setGroupsMask(mask);
                    }
                    actor = actors[j]->GetNxActor(actorIndex);
                    ++actorIndex;
                }
            }
        }
        else
        {
            ShapeRef shape = physicsObject->FindShapeByName(&attachment.shapeName);
            if (shape.ptr == 0)
                return;
            if (attachment.type == 2)
            {
                nxCloth->attachToShape(shape.ptr, attachment.flags);
            }
            else
            {
                nxCloth->attachVertexToShape(attachment.vertexId, shape.ptr, ToNxVec3FromVector4(attachment.localPos),
                                             attachment.flags);
            }
            NxGroupsMask mask = shape.ptr->getGroupsMask();
            mask.bits0 |= 0x800000;
            shape.ptr->setGroupsMask(mask);
        }
    }
}

// From src/Physics/0x00830780_Physics_PhysicsCloth_GetBoundingSphere.cpp
// FUNCTION: 0x00830780
void Physics::PhysicsCloth::GetBoundingSphere(Math::Sphere *outSphere)
{
    NxBounds3 b;
    nxCloth->getWorldBounds(b);
    __declspec(align(16)) NxVec3 half;
    NxVec3 center;
    b.getExtents(half);
    b.getCenter(center);
    float r = half.magnitude();
    outSphere->Set(&ToNxVec3(center).simd, &r);
}

// From src/Physics/0x008308B0_Physics_PhysicsCloth_CreateNxCloth.cpp
// FUNCTION: 0x008308B0
bool Physics::PhysicsCloth::CreateNxCloth()
{
    if (nxCloth)
        return false;
    Math::Matrix4x4f transform;
    simulatableNode->GetWorldMatrix(&transform);
    NxClothDesc desc;
    desc.globalPose = ToNxMat34(&transform.m00);
    desc.thickness = description->thickness;
    desc.density = description->density;
    desc.bendingStiffness = description->bendingStiffness;
    desc.stretchingStiffness = description->stretchingStiffness;
    desc.dampingCoefficient = description->dampingCoefficient;
    desc.friction = description->friction;
    desc.pressure = description->pressure;
    desc.tearFactor = description->tearFactor;
    desc.collisionResponseCoefficient = description->collisionResponseCoefficient;
    desc.attachmentResponseCoefficient = description->attachmentResponseCoefficient;
    desc.attachmentTearFactor = description->attachmentTearFactor;
    desc.solverIterations = description->solverIterations;
    {
        NxVec3 extAccel(&description->externalAcceleration.x);
        desc.externalAcceleration = ToNxVec3(&extAccel.x);
    }
    desc.wakeUpCounter = description->wakeUpCounter;
    desc.sleepLinearVelocity = description->sleepLinearVelocity;
    {
        NxGroupsMask mask;
        mask.bits0 = description->groupsMaskBits;
        mask.bits1 = 0;
        mask.bits2 = 0;
        mask.bits3 = 0;
        desc.groupsMask = ToNxGroupsMask(mask);
    }
    desc.flags = (description->flags & ~(NX_CLF_COLLISION_TWOWAY | NX_CLF_SELFCOLLISION)) | NX_CLF_DISABLE_COLLISION;
    desc.meshData = CopyNamedDesc(meshData);
    desc.collisionGroup = static_cast<NxCollisionGroup>(collisionGroup);
    desc.clothMesh = nxClothMesh;
    desc.userData = this;
    nxCloth = scene->nxScene->createCloth(desc);
    if (!nxCloth)
        return false;
    nxCloth->userData = this;
    return true;
}

// From src/Physics/0x00830CB0_Physics_PhysicsCloth_Create.cpp
// FUNCTION: 0x00830CB0
bool Physics::PhysicsCloth::Create(int group)
{
    if (description == 0)
        return false;
    if (physicsObject == 0)
        return false;
    if (simulatableNode == 0)
        return false;
    if (!CreateClothMesh())
        return false;
    collisionGroup = group;
    return CreateNxCloth() ? true : false;
}
