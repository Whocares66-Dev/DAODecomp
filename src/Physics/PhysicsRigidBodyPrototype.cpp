// ShapePrototype and RigidBodyPrototype methods (0x0081B280..0x0081C470, plus ICF-folded GetName 0x00439020).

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
#include "ECBase/ECDynArray.h"
#include "VC8StringOperations.h"
#include "ECBase/ECString.h"
#include <string.h>

template __declspec(noinline) void std::vector<Physics::RigidBodyPrototype *>::resize(unsigned);

// Folded in the exe with Stub::GetAddress_0x64 (0x00439020).
// FUNCTION: 0x00439020
const ECBase::ECString &Physics::RigidBodyPrototype::GetName() const
{
    return name;
}

// From src/Physics/0x0081B280_Physics_MeshShapePrototype_SetMesh.cpp
// FUNCTION: 0x0081B280
void Physics::MeshShapePrototype::SetMesh(MemoryStream *mesh)
{
    if (cookedMesh != 0)
    {
        delete cookedMesh;
        cookedMesh = mesh;
        return;
    }
    cookedMesh = mesh;
}

// Folded in the exe with Physics::MeshShapePrototype::SetMesh(MemoryStream *) (0x0081B280).
void Physics::ConvexShapePrototype::SetMesh(MemoryStream *mesh)
{
    if (cookedMesh != 0)
    {
        delete cookedMesh;
        cookedMesh = mesh;
        return;
    }
    cookedMesh = mesh;
}

// From src/Physics/0x0081B2C0_Physics_MeshShapePrototype_GetMesh.cpp
// FUNCTION: 0x0081B2C0
Physics::MemoryStream *Physics::MeshShapePrototype::GetMesh()
{
    return cookedMesh;
}

// Folded in the exe with Physics::MeshShapePrototype::GetMesh (0x0081B2C0).
Physics::MemoryStream *Physics::ConvexShapePrototype::GetMesh()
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
    : position(0.0f, 0.0f, 0.0f, 1.0f), rotation(0.0f, 0.0f, 0.0f, 1.0f), posePosition(0.0f, 0.0f, 0.0f, 1.0f),
      poseRotation(0.0f, 0.0f, 0.0f, 1.0f)
{
}

// From src/Physics/0x0081B3D0_Physics_ShapePrototype_SetPose.cpp
// FUNCTION: 0x0081B3D0
void Physics::ShapePrototype::SetPose(const Math::Vector4f &position, const Quaternion &rotation)
{
    posePosition = position;
    poseRotation = rotation;
    b70 = true;
}

// From src/Physics/0x0081B420_Physics_ShapePrototype_GetLocalPose.cpp
// FUNCTION: 0x0081B420
Math::Matrix4x4f Physics::ShapePrototype::GetLocalPose()
{
    if (b70)
    {
        float d;
        Math::Vector4f e0;
        Math::Matrix4x4f t0;
        Math::Matrix4x4f t1;
        Math::Matrix4x4f tmp;
        if (position.w != 0.0f)
        {
            d = 1.0f / position.w;
        }
        else
        {
            d = 1.0f;
        }
        e0.x = d * position.x;
        e0.y = position.y * d;
        e0.z = d * position.z;
        Math::Matrix4x4f::FromQuaternionTranslation(t0.v, &rotation.x, &e0.x);
        if (posePosition.w != 0.0f)
        {
            d = 1.0f / posePosition.w;
        }
        else
        {
            d = 1.0f;
        }
        e0.x = d * posePosition.x;
        e0.y = posePosition.y * d;
        e0.z = d * posePosition.z;
        Math::Matrix4x4f::FromQuaternionTranslation(t1.v, &poseRotation.x, &e0.x);
        localPose = *Math::Matrix4x4f::Multiply(&tmp, &t1, &t0);
    }
    Math::Matrix4x4f out;
    out = localPose;
    return out;
}

// From src/Physics/0x0081B560_Physics_MeshShapePrototype_MeshShapePrototype.cpp
// FUNCTION: 0x0081B560
Physics::MeshShapePrototype::MeshShapePrototype()
    : ShapePrototype(5, Math::Vector4f(0.0f, 0.0f, 0.0f, 1.0f), Quaternion(0.0f, 0.0f, 0.0f, 1.0f))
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
    : Physics::ShapePrototype(4, Math::Vector4f(0.0f, 0.0f, 0.0f, 1.0f), Quaternion(0.0f, 0.0f, 0.0f, 1.0f))
{
    numVertices = 0;
    numTriangles = 0;
    pointStrideBytes = 0;
    triangleIndexStride = 0;
    convexFlags = 0;
    points = 0;
    triangles = 0;
    cookedMesh = 0;
    smoothSphereCollisions = 0;
}

// Folded with Physics::MeshShapePrototype::GetMemoryFootprint (0x0081B2E0).
void Physics::ConvexShapePrototype::GetMemoryFootprint(int *sizeOut, int *extraOut)
{
    *sizeOut = 0;
    *extraOut = 0;
    *sizeOut += 0x110;
    *sizeOut = pointStrideBytes * numVertices + *sizeOut;
    *sizeOut = *sizeOut + triangleIndexStride * numTriangles * 3;
}

// From src/Physics/0x0081B690_Physics_MeshShapePrototype_MeshShapePrototype.cpp
// FUNCTION: 0x0081B690
Physics::MeshShapePrototype::~MeshShapePrototype()
{
    void *vertexData = vertices;
    ::operator delete(vertexData);
    void *indexData = triangleIndices;
    ::operator delete(indexData);
    delete cookedMesh;
}

// From
// src/Physics/0x0081BDE0_Physics_MeshShapePrototype_scalardeletingdestructor.cpp

// From
// src/Physics/0x0081B720_Physics_ConvexShapePrototype_ConvexShapePrototype.cpp
// FUNCTION: 0x0081B720
Physics::ConvexShapePrototype::~ConvexShapePrototype()
{
    void *vertexData = points;
    ::operator delete(vertexData);
    void *indexData = triangles;
    ::operator delete(indexData);
    delete cookedMesh;
}

// From src/Physics/0x0081B7B0_Physics_ShapePrototype_CopyCommonFieldsTo.cpp
// FUNCTION: 0x0081B7B0
void Physics::ShapePrototype::CopyCommonFieldsTo(ShapePrototype *dest)
{
    dest->kind = kind;
    dest->name8 = name8;
    dest->position = position;
    dest->rotation.x = rotation.x;
    dest->rotation.y = rotation.y;
    dest->rotation.z = rotation.z;
    dest->rotation.w = rotation.w;
    dest->posePosition = posePosition;
    dest->poseRotation.x = poseRotation.x;
    dest->poseRotation.y = poseRotation.y;
    dest->poseRotation.z = poseRotation.z;
    dest->poseRotation.w = poseRotation.w;
    dest->b70 = b70;
    dest->b71 = b71;
    dest->name74 = name74;
    dest->localPose = localPose;
    dest->collisionMask = collisionMask;
    dest->collisionGroup = collisionGroup;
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
    BoxShapePrototype *dest = new BoxShapePrototype(Vector3f());
    CopyCommonFieldsTo(dest);
    dest->dimensions = dimensions;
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
    if (vertexStrideBytes > 0 && vertexCount > 0)
    {
        p->vertices = ::operator new(vertexStrideBytes * vertexCount);
        memcpy(p->vertices, vertices, vertexStrideBytes * vertexCount);
    }
    if (indexSizeBytes > 0 && triangleCount > 0)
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
    result->numVertices = numVertices;
    result->numTriangles = numTriangles;
    result->pointStrideBytes = pointStrideBytes;
    result->triangleIndexStride = triangleIndexStride;
    result->convexFlags = convexFlags;
    result->smoothSphereCollisions = smoothSphereCollisions;
    if (cookedMesh != 0)
    {
        result->cookedMesh = cookedMesh->Clone();
    }
    if (pointStrideBytes > 0u && numVertices > 0u)
    {
        result->points = ::operator new(pointStrideBytes * numVertices);
        memcpy(result->points, points, pointStrideBytes * numVertices);
    }
    if (triangleIndexStride > 0u && numTriangles > 0u)
    {
        result->triangles = ::operator new(triangleIndexStride * numTriangles * 3);
        memcpy(result->triangles, triangles, numTriangles * triangleIndexStride * 3);
    }
    return result;
}

// FUNCTION: 0x0081BDE0 Physics::MeshShapePrototype::`scalar deleting destructor'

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
        linked[i]->GetMemoryFootprint(&partSize, &partExtra);
        *sizeOut += partSize;
        *extraOut += partExtra;
    }
}

// From src/Physics/0x0081BFA0_Physics_RigidBodyPrototype_RigidBodyPrototype.cpp
// FUNCTION: 0x0081BFA0
Physics::RigidBodyPrototype::RigidBodyPrototype()
    : position(Vector3f::Zero()), bodyType(-1), collisionResponseEnabled(true), density(10.0f), volume(0.0f),
      collisionGroup(0)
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

namespace Physics
{
// FUNCTION: 0x0081C130
RigidBodyPrototype *__cdecl MakeBoxBodyPrototype(const Vector3f *shapeArg, const Vector3f *position,
                                                 const Quaternion *rotation)
{
    RigidBodyPrototype *body = 0;
    BoxShapePrototype *shape = new BoxShapePrototype(*shapeArg);
    Math::Vector4f pose;
    pose.x = position->x;
    pose.y = position->y;
    pose.z = position->z;
    pose.w = 1.0f;
    shape->SetPose(pose, *rotation);
    body = new RigidBodyPrototype();
    body->AddShape(shape);
    return body;
}

// FUNCTION: 0x0081C210
RigidBodyPrototype *MakeCapsuleBody(float radius, float height, const Vector3f &pos, const Quaternion &orientation)
{
    CapsuleShapePrototype *shape = new CapsuleShapePrototype(radius, height);
    Math::Vector4f pose;
    pose.x = pos.x;
    pose.y = pos.y;
    pose.z = pos.z;
    pose.w = 1.0f;
    shape->SetPose(pose, orientation);
    RigidBodyPrototype *body = new RigidBodyPrototype();
    body->AddShape(shape);
    return body;
}
} // namespace Physics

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

// FUNCTION: 0x0081C450 Physics::RigidBodyPrototype::`scalar deleting destructor'
