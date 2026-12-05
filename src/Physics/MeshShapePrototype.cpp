// The original translation unit of the object 0x0081B280..0x0081B930 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/PhysicsPCH.h"
#include "Physics/MeshShapePrototype.h"
#include "Physics/MemoryStream.h"

void *__cdecl memcpy(void *dst, const void *src, unsigned int count);

void __cdecl operator delete(void *) throw();

#include "Physics/RigidBodyPrototype.h"
#include "Physics/ShapePrototype.h"
#include "Physics/JointPrototype.h"
#include "ECBase/ECString.h"
#include "VC8StringOperations.h"
#include "Physics/ConvexShapePrototype.h"

__forceinline void CopyMatrix(Math::Matrix4x4f *d, const Math::Matrix4x4f *s)
{
    d->row[0] = s->row[0];
    d->row[1] = s->row[1];
    d->row[2] = s->row[2];
    d->row[3] = s->row[3];
}

namespace Physics
{
class ConvexShapeData
{
  public:
    virtual void Release(int freeMemory);
};

} // namespace Physics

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
