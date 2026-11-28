#include <vector>
namespace Physics
{
class __declspec(novtable) IPhysicsCloth;
}

namespace std
{
template <> vector<unsigned>::size_type vector<unsigned>::size() const;
}
#include "Physics/PhysicsCloth.h"
#include "Physics/PhysicsScene.h"

namespace Physics
{
class PhysicsObject
{
  public:
    virtual ~PhysicsObject();
    PhysicsScene *scene;
    std::vector<unsigned int> actors;
    ShapeRef FindShapeByName(void *);
};
} // namespace Physics

#include "Physics/MemoryStream.h" // verified class header (tools/adopt.py)
// Supply the static member declaration from 0x008377B0_Math_Vector4f_Copy.cpp
// alongside the explicit Vector4f constructor in the shared header.
#define explicit                                                                                                       \
    static Vector4f *Copy(Vector4f *dst, const Vector4f *src);                                                         \
    explicit
#include "Math/Sphere.h"
#undef explicit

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

namespace Physics
{
struct MeshFootprint
{
    void *p0;
    int u4;
    int u8;
    int u0C;
    int u10;
    void *p14;
    void *p18;
    int u1C;
    int u20;
    void *p24;
    void *p28;
    int u2C;
    int u30;
    void *p34;
};
} // namespace Physics

struct DescOwner
{
    char pad0[0xe8];
    Physics::MemoryStream *stream;
};

class ClothMeshFactory
{
  public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void *CreateFromStream(void *buf);
};

typedef void *(__thiscall *Fn0)(void *);

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Physics
{
class PhysicsActor
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual unsigned int vf4C();
    virtual void *vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60(PhysicsActor *a, int b);
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C(int a, PhysicsActor *b, float *c);
    virtual NxActor *GetNxActor(unsigned a);
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C(unsigned int *f);
    virtual void vf90(unsigned int *f);
};
} // namespace Physics

struct Elem
{
    int type;
    int arg;
    void *name;
    int pad[6];
    int f24;
    float vec[4];
};

struct ElemVec
{
    int unk0;
    Elem *first;
    Elem *last;
    Elem &operator[](unsigned i)
    {
        unsigned n = first == 0 ? 0 : (unsigned)(last - first);
        if (!(i < n))
            _invalid_parameter_noinfo();
        return first[i];
    }
};

struct MeshDesc
{
    int pad0[0x36];
    ElemVec elems;
};

extern int DAT_00C39AAC;

namespace Physics
{
float *__cdecl ToNxVec3FromVector4(float *dst, const float *vector4);
}

__forceinline Elem &GetElement(ElemVec *ev, unsigned i)
{
    unsigned n = ev->first == 0 ? 0 : (unsigned)(ev->last - ev->first);
    if (i < n)
        return (*ev)[i];
    return *(Elem *)&DAT_00C39AAC;
}

struct ActorRange
{
    int proxy;
    unsigned *first;
    unsigned *last;
    unsigned &operator[](unsigned i)
    {
        unsigned n = first == 0 ? 0 : (unsigned)(last - first);
        if (!(i < n))
            _invalid_parameter_noinfo();
        return first[i];
    }
};
__forceinline Physics::PhysicsActor *&GetActor(std::vector<unsigned> *vec, unsigned i)
{
    ActorRange *range = reinterpret_cast<ActorRange *>(vec);
    unsigned n = range->first == 0 ? 0 : (unsigned)(range->last - range->first);
    if (i < n)
        return reinterpret_cast<Physics::PhysicsActor *&>((*range)[i]);
    return ECBase::ECDynArray<Physics::PhysicsActor *>::s_default;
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
NxVec3 ToNxVec3(const Vec3 &);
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
NxVec3 ToNxVec3(const Vec3 &v);
}

namespace Physics
{
NxMeshData __cdecl CopyNamedDesc(const void *src);
}

namespace Physics
{
struct ClothDescription
{
    int pad0[8];
    float thickness, density, bendingStiffness, stretchingStiffness, dampingCoefficient, friction, pressure, tearFactor,
        collisionResponseCoefficient, attachmentResponseCoefficient, attachmentTearFactor;
    unsigned solverIterations;
    float accelerationX, accelerationY, accelerationZ;
    int unk5C;
    float wakeUpCounter, sleepLinearVelocity;
    int unk68;
    unsigned unk6C;
    unsigned flags;
};
} // namespace Physics

// From src/Physics/0x00830240_Physics_PhysicsCloth_FreeMeshData.cpp
// FUNCTION: 0x00830240
void Physics::PhysicsCloth::FreeMeshData()
{
    if (footprint != 0)
    {
        ::operator delete(footprint->p0);
        ::operator delete(footprint->p14);
        ::operator delete(footprint->p18);
        ::operator delete(footprint->p24);
        ::operator delete(footprint->p28);
        ::operator delete(footprint->p34);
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
Physics::PhysicsCloth::PhysicsCloth(void *description, void *meshData, Physics::PhysicsObject *physicsObject,
                                    void *simulatableNode)
{
    this->description = (ClothDescription *)description;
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
    Physics::MemoryStream *ms = ((DescOwner *)description)->stream;
    if (ms == 0)
    {
        return false;
    }
    Physics::MemoryReadStream buf = ms->MakeReadStream();
    PhysicsScene *sc = scene;
    void *obj = sc->sceneObject;
    void **vt = *(void ***)obj;
    Fn0 f = (Fn0)vt[0x55];
    ClothMeshFactory *r = (ClothMeshFactory *)f(obj);
    void *res = r->CreateFromStream(&buf);
    nxClothMesh = (NxClothMesh *)res;
    return res != 0;
}

// From src/Physics/0x008304F0_Physics_PhysicsCloth_AttachToShapes.cpp
// FUNCTION: 0x008304F0
void Physics::PhysicsCloth::AttachToShapes()
{
    PhysicsCloth *self = this;
    ElemVec *ev = &((MeshDesc *)self->description)->elems;
    unsigned flagsA = 0;
    unsigned flagsB = 0;
    PhysicsActor *shapeA = 0;
    float vecA[3];
    unsigned count;
    if (ev->first == 0)
        count = 0;
    else
        count = (unsigned)(ev->last - ev->first);
    unsigned i = 0;
    if (count > 0)
    {
        do
        {
            Elem *e = &GetElement(ev, i);
            if (e->type == 1)
            {
                std::vector<unsigned int> *vec = &((PhysicsObject *)self->physicsObject)->actors;
                unsigned j = 0;
                unsigned n = vec->size();
                if (n > 0)
                {
                    do
                    {
                        Physics::PhysicsActor **pa = &GetActor(vec, j);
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
                                    self->nxCloth->attachToShape(p1, e->arg);
                                    NxGroupsMask flags1 = p1->getGroupsMask();
                                    flags1.bits0 |= 0x800000;
                                    p1->setGroupsMask(flags1);
                                    ++k;
                                    cnt = actor->getNbShapes();
                                } while (k < cnt);
                            }
                            PhysicsActor **el = &GetActor(vec, j);
                            actor = (*el)->GetNxActor(iter);
                            iter = iter + 1;
                        }
                        ++j;
                    } while (j < (unsigned)vec->size());
                }
            }
            else
            {
                ShapeRef shape = self->physicsObject->FindShapeByName(&e->name);
                if (shape.ptr == 0)
                    return;
                if (e->type == 2)
                {
                    self->nxCloth->attachToShape(shape.ptr, e->arg);
                }
                else
                {
                    self->nxCloth->attachVertexToShape(e->f24, shape.ptr, *(NxVec3 *)ToNxVec3FromVector4(vecA, e->vec),
                                                       e->arg);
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
    outSphere->Set((const __m128 *)&ToNxVec3(*(Vec3 *)&center), &r);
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
    desc.solverIterations = description->solverIterations;
    desc.externalAcceleration = ToNxVec3(Vec3(&description->accelerationX));
    desc.wakeUpCounter = description->wakeUpCounter;
    desc.sleepLinearVelocity = description->sleepLinearVelocity;
    desc.groupsMask = *reinterpret_cast<NxGroupsMask *>(
        Math::Vector4f::Copy(&Math::Vector4f(), (const Math::Vector4f *)&GroupMaskVector(description->unk6C)));
    desc.flags = (description->flags & ~0x208) | 4;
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
