#include "PCH/PhysicsPCH.h"
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias(                                                                                                 \
    "NxMat34.h",                                                                                                       \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
// clang-format off
#pragma include_alias(<NxMat34.h>, <C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h>)
// clang-format on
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
#include "Physics/MemoryStream.h"
#include "Math/Sphere.h"
#include "Physics/MeshFootprint.h"
#include "GraphicsStructures/ClothDescription.h"
namespace Physics
{
class __declspec(novtable) IPhysicsCloth;
}

// the PhysX groups mask built from the description's bits (a plain 16-byte
// value; copied through Vector4f::Copy)
struct GroupMaskVector : NxGroupsMask
{
    explicit GroupMaskVector(unsigned bits)
    {
        bits0 = bits;
        bits1 = 0;
        bits2 = 0;
        bits3 = 0;
    }
};

namespace ECMemory
{
}

extern "C" void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x00AD3810 `dynamic initializer for 'ECBase::ECDynArray<GraphicsStructures::ClothAttachment>::s_default''
// FUNCTION: 0x00AD8A70 `dynamic atexit destructor for 'ECBase::ECDynArray<GraphicsStructures::ClothAttachment>::s_default''
template <> GraphicsStructures::ClothAttachment ECBase::ECDynArray<GraphicsStructures::ClothAttachment>::s_default;

namespace Physics
{
float *__cdecl ToNxVec3FromVector4(float *dst, const float *vector4);
}

__forceinline GraphicsStructures::ClothAttachment &GetElement(
    ECBase::ECDynArray<GraphicsStructures::ClothAttachment> *ev, unsigned i)
{
    unsigned n = ev->size();
    if (i < n)
        return (*ev)[i];
    return ECBase::ECDynArray<GraphicsStructures::ClothAttachment>::s_default;
}

struct Vec3
{
    float x, y, z;
    Vec3(const float *p) : x(p[0]), y(p[1]), z(p[2])
    {
    }
};

namespace Physics
{
NxVec3 __cdecl ToNxVec3(const float *v);
}

namespace Math
{
struct __declspec(align(16)) Matrix4x4
{
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
};
} // namespace Math

namespace Physics
{
NxMat34 __cdecl ToNxMat34(const float *src);
}

namespace Physics
{
NxMeshData __cdecl CopyNamedDesc(const void *src);
}

// From src/Physics/0x00830240_Physics_PhysicsCloth_FreeMeshData.cpp
// FUNCTION: 0x00830240
void Physics::PhysicsCloth::FreeMeshData()
{
    if (footprint != 0)
    {
        ::operator delete(footprint->verticesPosBegin);
        ::operator delete(footprint->numVerticesPtr);
        ::operator delete(footprint->indicesBegin);
        ::operator delete(footprint->numIndicesPtr);
        ::operator delete(footprint->parentIndicesBegin);
        ::operator delete(footprint->numParentIndicesPtr);
        ::operator delete(footprint);
        footprint = 0;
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
    return !(nxCloth->getFlags() & 2);
}

// From src/Physics/0x008302E0_Physics_PhysicsCloth_SetStatic.cpp
// FUNCTION: 0x008302E0
void Physics::PhysicsCloth::SetStatic()
{
    nxCloth->setFlags(nxCloth->getFlags() | 2);
}

// From src/Physics/0x00830310_Physics_PhysicsCloth_ClearStatic.cpp
// FUNCTION: 0x00830310
void Physics::PhysicsCloth::ClearStatic()
{
    nxCloth->setFlags(nxCloth->getFlags() & 0xfffffffd);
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
Physics::PhysicsCloth::PhysicsCloth(GraphicsStructures::ClothDescription *description, Physics::MeshFootprint *meshData, Physics::PhysicsObject *physicsObject,
                                    void *simulatableNode)
{
    this->description = description;
    this->meshData = meshData;
    this->physicsObject = physicsObject;
    this->scene = physicsObject->scene;
    this->simulatableNode = (SimulatableNode *)simulatableNode;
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
        simulatableNode->release();
    }
    FreeMeshData();
}

static inline void WakeUpCloth(NxCloth *cloth, float wakeUpCounter);
static inline NxClothMesh *CreateNxClothMesh(NxScene *nxScene, NxStream &buf);

// From src/Physics/0x00830410_Physics_PhysicsCloth_WakeUp.cpp
// FUNCTION: 0x00830410
void Physics::PhysicsCloth::WakeUp()
{
    WakeUpCloth(nxCloth, description->wakeUpCounter);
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
    NxClothMesh *res = CreateNxClothMesh(scene->nxScene, buf);
    nxClothMesh = res;
    return res != 0;
}

// From src/Physics/0x008304F0_Physics_PhysicsCloth_AttachToShapes.cpp
// FUNCTION: 0x008304F0
void Physics::PhysicsCloth::AttachToShapes()
{
    PhysicsCloth *self = this;
    ECBase::ECDynArray<GraphicsStructures::ClothAttachment> *ev = &self->description->attachments;
    unsigned flagsA = 0;
    unsigned flagsB = 0;
    PhysicsActor *shapeA = 0;
    float vecA[3];
    unsigned count = ev->size();
    unsigned i = 0;
    if (count > 0)
    {
        do
        {
            GraphicsStructures::ClothAttachment *e = &GetElement(ev, i);
            if (e->type == 1)
            {
                ECBase::ECDynArray<PhysicsActor *> *actors = &self->physicsObject->actors;
                for (unsigned j = 0; j < actors->size(); ++j)
                {
                    Physics::PhysicsActor **pa = &(*actors)[j];
                    NxActor *actor = (*pa)->GetNxActor(0);
                    int iter = 1;
                    while (actor != 0)
                    {
                        unsigned k = 0;
                        if (actor->getNbShapes() > 0)
                        {
                            unsigned cnt;
                            do
                            {
                                NxShape *const *arr = actor->getShapes();
                                NxShape *p1 = arr[k];
                                self->nxCloth->attachToShape(p1, e->flags);
                                NxGroupsMask flags1 = p1->getGroupsMask();
                                flags1.bits0 |= 0x800000;
                                p1->setGroupsMask(flags1);
                                ++k;
                                cnt = actor->getNbShapes();
                            } while (k < cnt);
                        }
                        PhysicsActor **el = &(*actors)[j];
                        actor = (*el)->GetNxActor(iter);
                        iter = iter + 1;
                    }
                }
            }
            else
            {
                ShapeRef shape = self->physicsObject->FindShapeByName(&e->shapeName);
                if (shape.ptr == 0)
                    return;
                if (e->type == 2)
                {
                    self->nxCloth->attachToShape(shape.ptr, e->flags);
                }
                else
                {
                    self->nxCloth->attachVertexToShape(e->vertexId, shape.ptr,
                                                       *(NxVec3 *)ToNxVec3FromVector4(vecA, &e->localPos.x), e->flags);
                }
                NxGroupsMask flags2 = shape.ptr->getGroupsMask();
                flags2.bits0 |= 0x800000;
                shape.ptr->setGroupsMask(flags2);
            }
            ++i;
        } while (i < count);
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
    outSphere->Set((const __m128 *)&ToNxVec3(&center.x), &r);
}

// From src/Physics/0x008308B0_Physics_PhysicsCloth_CreateNxCloth.cpp
// FUNCTION: 0x008308B0
bool Physics::PhysicsCloth::CreateNxCloth()
{
    if (nxCloth)
        return false;
    Math::Matrix4x4 transform;
    simulatableNode->GetTransform(&transform);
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
    desc.solverIterations = (unsigned)const_cast<const int &>(description->solverIterations);
    {
        Vec3 extAccel(&description->externalAccelerationX);
        desc.externalAcceleration = ToNxVec3(&extAccel.x);
    }
    desc.wakeUpCounter = description->wakeUpCounter;
    desc.sleepLinearVelocity = description->sleepLinearVelocity;
    {
        Math::Vector4f gm;
        GroupMaskVector src((unsigned)const_cast<const int &>(description->groupsMaskBits));
        memcpy(&desc.groupsMask, Math::Vector4f::Copy(&gm, (const Math::Vector4f *)&src), sizeof(desc.groupsMask));
    }
    desc.flags = ((unsigned)const_cast<const int &>(description->flags) & ~0x208) | 4;
    desc.meshData = CopyNamedDesc(meshData);
    desc.collisionGroup = (NxCollisionGroup)collisionGroup;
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
bool Physics::PhysicsCloth::Create(int arg)
{
    if (description == 0)
        return false;
    if (physicsObject == 0)
        return false;
    if (simulatableNode == 0)
        return false;
    if (!CreateClothMesh())
        return false;
    collisionGroup = arg;
    return CreateNxCloth() ? true : false;
}

static inline void WakeUpCloth(NxCloth *cloth, float wakeUpCounter)
{
    cloth->wakeUp(wakeUpCounter);
}

static inline NxClothMesh *CreateNxClothMesh(NxScene *nxScene, NxStream &buf)
{
    return nxScene->getPhysicsSDK().createClothMesh(buf);
}
