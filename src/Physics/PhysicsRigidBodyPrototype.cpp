// ShapePrototype and RigidBodyPrototype methods (0x0081B280..0x0081C470, plus ICF-folded GetName 0x00439020).

#ifndef WIN32
#define WIN32
#endif
#include "Physics/BoxShapePrototype.h"
#include "Physics/CapsuleShapePrototype.h"
#include "Quaternion.h"
#include "Physics/SphereShapePrototype.h"
#include "Physics/MeshShapePrototype.h"
#include "Physics/MemoryStream.h"
#include "Physics/ConvexShapePrototype.h"
#include "Physics/RigidBodyPrototype.h"
#include "Math/Vector3f.h"
#include "Math/VectorUA4f.h"
#include "Physics/ShapePrototype.h"
#include "Physics/JointPrototype.h"
#include "Physics/MeshFootprint.h"
#include "ECBase/ECDynArrayOps.h"
#include "VC8StringOperations.h"
#include "ECBase/ECString.h"

struct Vec3T
{
    float x, y, z;
    int w;
    Vec3T(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
    float *p()
    {
        return &x;
    }
};

void *__cdecl memcpy(void *dst, const void *src, unsigned int count);

void __cdecl operator delete(void *) throw();

namespace Physics
{
class ConvexShapeData
{
  public:
    virtual void Release(int freeMemory);
};

RigidBodyPrototype *__cdecl MakeBoxBodyPrototype(const Vector3f *shapeArg, const Vector3f *position,
                                                 const Math::VectorUA4f *rotation);

RigidBodyPrototype *MakeCapsuleBody(float radius, float height, float *pos, const Math::VectorUA4f &orientation);

} // namespace Physics

template __declspec(noinline) void std::vector<Physics::RigidBodyPrototype *>::resize(unsigned);

__forceinline void CopyMatrix(Math::Matrix4x4f *d, const Math::Matrix4x4f *s)
{
    d->row[0] = s->row[0];
    d->row[1] = s->row[1];
    d->row[2] = s->row[2];
    d->row[3] = s->row[3];
}

// Folded in the exe with Stub::GetAddress_0x64 (0x00439020).
// FUNCTION: 0x00439020
const ECBase::ECString &Physics::RigidBodyPrototype::GetName() const
{
    return name;
}

// From src/Physics/0x0081B280_Physics_MeshShapePrototype_SetMesh.cpp
// FUNCTION: 0x0081B280
void Physics::MeshShapePrototype::SetMesh(void *mesh)
{
    if (cookedMesh != 0)
    {
        delete cookedMesh;
        cookedMesh = (MemoryStream *)mesh;
        return;
    }
    cookedMesh = (MemoryStream *)mesh;
}

// Folded in the exe with Physics::MeshShapePrototype::SetMesh(void *) (0x0081B280).
void Physics::MeshShapePrototype::SetMesh(const void *mesh)
{
    if (cookedMesh != 0)
    {
        delete cookedMesh;
        cookedMesh = (MemoryStream *)mesh;
        return;
    }
    cookedMesh = (MemoryStream *)mesh;
}

// From src/Physics/0x0081B2C0_Physics_MeshShapePrototype_GetMesh.cpp
// FUNCTION: 0x0081B2C0
Physics::MemoryStream *Physics::MeshShapePrototype::GetMesh()
{
    return cookedMesh;
}

// From src/Physics/0x0081B2D0_Physics_RigidBodyPrototype_SetName.cpp
// FUNCTION: 0x0081B2D0
void Physics::RigidBodyPrototype::SetName(const ECBase::ECString &n)
{
    name = n;
}

// From src/Physics/0x0081B2E0_Physics_MeshShapePrototype_GetMemoryFootprint.cpp
// FUNCTION: 0x0081B2E0
void Physics::MeshShapePrototype::GetMemoryFootprint(int *sizeOut, int *extraOut)
{
    *sizeOut = 0;
    *extraOut = 0;
    *sizeOut += 0x110;
    *sizeOut = vertexStrideBytes * vertexCount + *sizeOut;
    *sizeOut = *sizeOut + indexSizeBytes * triangleCount * 3;
}

// From src/Physics/0x0081B330_Physics_ShapePrototype_ShapePrototype.cpp
// FUNCTION: 0x0081B330
Physics::ShapePrototype::ShapePrototype()
{
}

// From src/Physics/0x0081B3D0_Physics_ShapePrototype_SetPose.cpp
// FUNCTION: 0x0081B3D0
void Physics::ShapePrototype::SetPose(const IntVec4 &a, const Math::Vec4a &b)
{
    if ((IntVec4 *)&v50 != &a)
    {
        *(IntVec4 *)&v50 = a;
    }
    v60.x = b.x;
    v60.y = b.y;
    v60.z = b.z;
    v60.w = b.w;
    flag = 1;
}

// From src/Physics/0x0081B420_Physics_ShapePrototype_GetLocalPose.cpp
// FUNCTION: 0x0081B420
Math::Matrix4x4f *Physics::ShapePrototype::GetLocalPose(Math::Matrix4x4f *__restrict out)
{
    if (b70)
    {
        float d;
        Math::Vec4a e0;
        Math::Matrix4x4f t0;
        Math::Matrix4x4f t1;
        Math::Matrix4x4f tmp;
        if (v30.w != 0.0f)
        {
            d = 1.0f / v30.w;
        }
        else
        {
            d = 1.0f;
        }
        e0.x = d * v30.x;
        e0.y = v30.y * d;
        e0.z = d * v30.z;
        Math::Matrix4x4f::FromQuaternionTranslation((float *)&t0, (float *)&v40, (float *)&e0);
        if (v50.w != 0.0f)
        {
            d = 1.0f / v50.w;
        }
        else
        {
            d = 1.0f;
        }
        e0.x = d * v50.x;
        e0.y = v50.y * d;
        e0.z = d * v50.z;
        Math::Matrix4x4f::FromQuaternionTranslation((float *)&t1, (float *)&v60, (float *)&e0);
        CopyMatrix(&m90, Math::Matrix4x4f::Multiply(&tmp, &t1, &t0));
    }
    CopyMatrix(out, &m90);
    return out;
}

// From src/Physics/0x0081B560_Physics_MeshShapePrototype_MeshShapePrototype.cpp
// FUNCTION: 0x0081B560
Physics::MeshShapePrototype::MeshShapePrototype()
    : ShapePrototype(5, Vec4f(0.0f, 0.0f, 0.0f, 1.0f), Vec4f(0.0f, 0.0f, 0.0f, 1.0f))
{
    vertexCount = 0;
    heightFieldVerticalExtent = 0.0f;
    triangleCount = 0;
    vertexStrideBytes = 0;
    indexSizeBytes = 0;
    meshFlags = 0;
    vertices = 0;
    triangleIndices = 0;
    cookedMesh = 0;
    smoothSphereCollisions = 0;
    heightFieldVerticalAxis = 0;
    hasHeightFieldAxis = 0;
}

// FUNCTION: 0x0081B600
Physics::ConvexShapePrototype::ConvexShapePrototype()
    : Physics::ShapePrototype(4, Vec4f(0.0f, 0.0f, 0.0f, 1.0f), Vec4f(0.0f, 0.0f, 0.0f, 1.0f))
{
    field_0xE0 = 0;
    field_0xE4 = 0;
    field_0xE8 = 0;
    field_0xEC = 0;
    field_0xF0 = 0;
    field_0xF4 = 0;
    field_0xF8 = 0;
    field_0xFC = 0;
    field_0x100 = 0;
}

// Folded with Physics::MeshShapePrototype::GetMemoryFootprint (0x0081B2E0).
void Physics::ConvexShapePrototype::GetMemoryFootprint(int *sizeOut, int *extraOut)
{
    *sizeOut = 0;
    *extraOut = 0;
    *sizeOut += 0x110;
    *sizeOut = field_0xE8 * field_0xE0 + *sizeOut;
    *sizeOut = *sizeOut + field_0xEC * field_0xE4 * 3;
}

// From src/Physics/0x0081B690_Physics_MeshShapePrototype_MeshShapePrototype.cpp
// FUNCTION: 0x0081B690
Physics::MeshShapePrototype::~MeshShapePrototype()
{
    delete (char *)vertices;
    delete (char *)triangleIndices;
    delete cookedMesh;
}

// From
// src/Physics/0x0081BDE0_Physics_MeshShapePrototype_scalardeletingdestructor.cpp

// From
// src/Physics/0x0081B720_Physics_ConvexShapePrototype_ConvexShapePrototype.cpp
// FUNCTION: 0x0081B720
Physics::ConvexShapePrototype::~ConvexShapePrototype()
{
    delete (char *)field_0xF4;
    delete (char *)field_0xF8;
    delete reinterpret_cast<MemoryStream *>(field_0xFC);
}

// From src/Physics/0x0081B7B0_Physics_ShapePrototype_CopyCommonFieldsTo.cpp
// FUNCTION: 0x0081B7B0
void Physics::ShapePrototype::CopyCommonFieldsTo(void *dest)
{
    char *s = (char *)this;
    char *d = (char *)dest;
    *(int *)(d + 4) = *(int *)(s + 4);
    ((ECBase::ECString *)(d + 8))->operator=(*(ECBase::ECString *)(s + 8));
    int *sp = (int *)(s + 0x30);
    int *dp = (int *)(d + 0x30);
    if (dp != sp)
    {
        dp[0] = sp[0];
        dp[1] = sp[1];
        dp[2] = sp[2];
        dp[3] = sp[3];
    }
    *(float *)(d + 0x40) = *(float *)(s + 0x40);
    int *sp50 = (int *)(s + 0x50);
    int *dp50 = (int *)(d + 0x50);
    *(float *)(d + 0x44) = *(float *)(s + 0x44);
    *(float *)(d + 0x48) = *(float *)(s + 0x48);
    *(float *)(d + 0x4c) = *(float *)(s + 0x4c);
    if (dp50 != sp50)
    {
        dp50[0] = sp50[0];
        dp50[1] = sp50[1];
        dp50[2] = sp50[2];
        dp50[3] = sp50[3];
    }
    *(float *)(d + 0x60) = *(float *)(s + 0x60);
    *(float *)(d + 0x64) = *(float *)(s + 0x64);
    *(float *)(d + 0x68) = *(float *)(s + 0x68);
    *(float *)(d + 0x6c) = *(float *)(s + 0x6c);
    *(unsigned char *)(d + 0x70) = *(unsigned char *)(s + 0x70);
    *(unsigned char *)(d + 0x71) = *(unsigned char *)(s + 0x71);
    ((ECBase::ECString *)(d + 0x74))->operator=(*(ECBase::ECString *)(s + 0x74));
    *(__m128 *)(d + 0x90) = *(__m128 *)(s + 0x90);
    *(__m128 *)(d + 0xa0) = *(__m128 *)(s + 0xa0);
    *(__m128 *)(d + 0xb0) = *(__m128 *)(s + 0xb0);
    *(__m128 *)(d + 0xc0) = *(__m128 *)(s + 0xc0);
    *(int *)(d + 0xd0) = *(int *)(s + 0xd0);
    *(int *)(d + 0xd4) = *(int *)(s + 0xd4);
}

// From src/Physics/0x0081B8C0_Physics_ShapePrototype_Clone.cpp
// FUNCTION: 0x0081B8C0
Physics::ShapePrototype *Physics::ShapePrototype::Clone()
{
    Physics::ShapePrototype *dest = new Physics::ShapePrototype();
    CopyCommonFieldsTo(dest);
    return dest;
}

// From src/Physics/0x0081B930_Physics_BoxShapePrototype_Clone.cpp
// FUNCTION: 0x0081B930
Physics::BoxShapePrototype *Physics::BoxShapePrototype::Clone()
{
    BoxShapePrototype *dest = new BoxShapePrototype(Vec3T(0.0f, 0.0f, 0.0f).p());
    CopyCommonFieldsTo(dest);
    *(__m128 *)&dest->vec0E0 = *(__m128 *)&this->vec0E0;
    return dest;
}

// From src/Physics/0x0081B9D0_Physics_CapsuleShapePrototype_Clone.cpp
// FUNCTION: 0x0081B9D0
Physics::CapsuleShapePrototype *Physics::CapsuleShapePrototype::Clone()
{
    CapsuleShapePrototype *dest = new CapsuleShapePrototype(0.0f, 0.0f);
    CopyCommonFieldsTo(dest);
    dest->radius = radius;
    dest->height = height;
    return dest;
}

// From src/Physics/0x0081BA70_Physics_SphereShapePrototype_Clone.cpp
// FUNCTION: 0x0081BA70
Physics::ShapePrototype *Physics::SphereShapePrototype::Clone()
{
    Physics::SphereShapePrototype *dest = new Physics::SphereShapePrototype(0.0f);
    CopyCommonFieldsTo(dest);
    dest->radius = this->radius;
    return dest;
}

// From src/Physics/0x0081BAF0_Physics_MeshShapePrototype_Clone.cpp
// FUNCTION: 0x0081BAF0
Physics::MeshShapePrototype *Physics::MeshShapePrototype::Clone()
{
    MeshShapePrototype *p = new MeshShapePrototype();
    CopyCommonFieldsTo(p);
    p->vertexCount = vertexCount;
    p->triangleCount = triangleCount;
    p->vertexStrideBytes = vertexStrideBytes;
    p->indexSizeBytes = indexSizeBytes;
    p->meshFlags = meshFlags;
    p->smoothSphereCollisions = smoothSphereCollisions;
    p->heightFieldVerticalExtent = heightFieldVerticalExtent;
    p->heightFieldVerticalAxis = heightFieldVerticalAxis;
    p->hasHeightFieldAxis = hasHeightFieldAxis;
    if (cookedMesh != 0)
    {
        p->cookedMesh = cookedMesh->Clone();
    }
    if ((unsigned)vertexStrideBytes > 0 && (unsigned)vertexCount > 0)
    {
        p->vertices = ::operator new(vertexStrideBytes * vertexCount);
        memcpy(p->vertices, vertices, vertexStrideBytes * vertexCount);
    }
    if ((unsigned)indexSizeBytes > 0 && (unsigned)triangleCount > 0)
    {
        p->triangleIndices = ::operator new(indexSizeBytes * triangleCount * 3);
        memcpy(p->triangleIndices, triangleIndices, triangleCount * indexSizeBytes * 3);
    }
    return p;
}

// From src/Physics/0x0081BC80_Physics_ConvexShapePrototype_Clone.cpp
// FUNCTION: 0x0081BC80
Physics::ConvexShapePrototype *Physics::ConvexShapePrototype::Clone()
{
    ConvexShapePrototype *result = new ConvexShapePrototype();
    ShapePrototype::CopyCommonFieldsTo(result);
    result->field_0xE0 = field_0xE0;
    result->field_0xE4 = field_0xE4;
    result->field_0xE8 = field_0xE8;
    result->field_0xEC = field_0xEC;
    result->field_0xF0 = field_0xF0;
    result->field_0x100 = field_0x100;
    if (field_0xFC != 0)
    {
        result->field_0xFC = (ShapeSubobject *)field_0xFC->Slot8();
    }
    if ((unsigned)field_0xE8 > 0u && (unsigned)field_0xE0 > 0u)
    {
        result->field_0xF4 = ::operator new(field_0xE8 * field_0xE0);
        memcpy(result->field_0xF4, field_0xF4, field_0xE8 * field_0xE0);
    }
    if ((unsigned)field_0xEC > 0u && (unsigned)field_0xE4 > 0u)
    {
        result->field_0xF8 = ::operator new(field_0xEC * field_0xE4 * 3);
        memcpy(result->field_0xF8, field_0xF8, field_0xE4 * field_0xEC * 3);
    }
    return result;
}

namespace Physics
{
// FUNCTION: 0x0081BDE0
MeshShapePrototype *MeshShapePrototype::ScalarDelete(unsigned char flags)
{
    this->MeshShapePrototype::~MeshShapePrototype();
    if (flags & 1)
        operator delete(this);
    return this;
}

} // namespace Physics

// From src/Physics/0x0081BE20_Physics_RigidBodyPrototype_GetMemoryFootprint.cpp
// FUNCTION: 0x0081BE20
void Physics::RigidBodyPrototype::GetMemoryFootprint(int *sizeOut, int *extraOut)
{
    int partSize, partExtra;
    *sizeOut = 0;
    *extraOut = 0;
    *sizeOut += sizeof(*this);

    int count0 = shapes.size();
    for (int i = 0; i < count0; ++i)
    {
        shapes[i]->GetMemoryFootprint(&partSize, &partExtra);
        *sizeOut += partSize;
        *extraOut += partExtra;
    }

    int count1 = joints.size();
    for (int i = 0; i < count1; ++i)
    {
        joints[i]->GetMemoryFootprint(&partSize, &partExtra);
        *sizeOut += partSize;
        *extraOut += partExtra;
    }

    int count2 = linked.size();
    for (int i = 0; i < count2; ++i)
    {
        linked[i]->Footprint()->GetMemoryFootprint(&partSize, &partExtra);
        *sizeOut += partSize;
        *extraOut += partExtra;
    }
}

// From src/Physics/0x0081BFA0_Physics_RigidBodyPrototype_RigidBodyPrototype.cpp
// FUNCTION: 0x0081BFA0
Physics::RigidBodyPrototype::RigidBodyPrototype()
    : position(reinterpret_cast<const Vector3 &>(Vector3f::Zero())), bodyType(-1), collisionResponseEnabled(true),
      density(10.0f), volume(0.0f), collisionGroup(0)
{
}

// From src/Physics/0x0081C080_Physics_RigidBodyPrototype_RigidBodyPrototype.cpp
// FUNCTION: 0x0081C080
Physics::RigidBodyPrototype::~RigidBodyPrototype()
{
    linked.DeleteAll(false);
    joints.DeleteAll(false);
    shapes.DeleteAll(false);
}

// From src/Physics/0x0081C120_Physics_RigidBodyPrototype_AddJoint.cpp
// FUNCTION: 0x0081C120
void Physics::RigidBodyPrototype::AddJoint(JointPrototype *joint)
{
    joints.push_back(joint);
}

// folded in the exe with Eclipse::IGraphicsInternal::RegisterObject (0x00529510)
void Physics::RigidBodyPrototype::AddShape(ShapePrototype *shape)
{
    shapes.push_back(shape);
}

// FUNCTION: 0x0081C130
Physics::RigidBodyPrototype *__cdecl Physics::MakeBoxBodyPrototype(const Vector3f *shapeArg, const Vector3f *position,
                                                                   const Math::VectorUA4f *rotation)
{
    RigidBodyPrototype *body = 0;
    BoxShapePrototype *shape = new BoxShapePrototype((float *)shapeArg);
    __declspec(align(16)) Math::Vec4a pose;
    pose.x = position->x;
    pose.y = position->y;
    pose.z = position->z;
    pose.w = 1.0f;
    shape->SetPose(*(const IntVec4 *)&pose, *(const Math::Vec4a *)rotation);
    body = new RigidBodyPrototype();
    body->AddShape(shape);
    return body;
}

// FUNCTION: 0x0081C210
Physics::RigidBodyPrototype *Physics::MakeCapsuleBody(float radius, float height, float *pos,
                                                      const Math::VectorUA4f &orientation)
{
    CapsuleShapePrototype *shape = new CapsuleShapePrototype(radius, height);
    __declspec(align(16)) Math::Vec4a pose;
    pose.x = pos[0];
    pose.y = pos[1];
    pose.z = pos[2];
    pose.w = 1.0f;
    shape->SetPose(reinterpret_cast<const IntVec4 &>(pose), *reinterpret_cast<const Math::Vec4a *>(&orientation));
    RigidBodyPrototype *body = new RigidBodyPrototype();
    body->AddShape(shape);
    return body;
}

// From src/Physics/0x0081C300_Physics_RigidBodyPrototype_SplitByShape.cpp
// FUNCTION: 0x0081C300
bool Physics::RigidBodyPrototype::SplitByShape(std::vector<RigidBodyPrototype *> &outVector)
{
    outVector.resize(0);
    if (joints.size())
        return false;
    if (linked.size())
        return false;
    if (shapes.size() < 2)
        return false;
    for (unsigned i = 0; i < shapes.size(); ++i)
    {
        RigidBodyPrototype *obj = new RigidBodyPrototype;
        obj->shapes.push_back(shapes[i]->Clone());
        obj->bodyType = bodyType;
        obj->collisionResponseEnabled = collisionResponseEnabled;
        obj->density = density;
        obj->volume = volume;
        obj->collisionGroup = collisionGroup;
        obj->SetName(name);
        outVector.push_back(obj);
    }
    return true;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
// FUNCTION: 0x0081C450 Physics::RigidBodyPrototype::`scalar deleting destructor'
