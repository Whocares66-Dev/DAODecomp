#include "Physics/MeshShapePrototype.h"
#include "Physics/MemoryStream.h"

namespace ECMemory
{
}

void *__cdecl memcpy(void *dst, const void *src, unsigned int count);

void __cdecl operator delete(void *) throw();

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

// From src/Physics/0x0081B2C0_Physics_MeshShapePrototype_GetMesh.cpp
// FUNCTION: 0x0081B2C0
Physics::MemoryStream *Physics::MeshShapePrototype::GetMesh()
{
    return cookedMesh;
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

// From src/Physics/0x0081B690_Physics_MeshShapePrototype_MeshShapePrototype.cpp
// FUNCTION: 0x0081B690
Physics::MeshShapePrototype::~MeshShapePrototype()
{
    ::operator delete((void *)vertices);
    void *q = (void *)triangleIndices;
    ::operator delete(q);
    if (cookedMesh)
    {
        void **vt = *(void ***)cookedMesh;
        ((void(__thiscall *)(void *, int))vt[0])(cookedMesh, 1);
    }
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

// From
// src/Physics/0x0081BDE0_Physics_MeshShapePrototype_scalardeletingdestructor.cpp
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
