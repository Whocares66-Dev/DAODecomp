// ShapePrototype::Clone and RigidBodyPrototype methods (0x0081B930..0x0081C470).

#include "PCH/PhysicsPCH.h"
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
