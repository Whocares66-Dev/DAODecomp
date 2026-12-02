#include "Physics/MeshShapePrototype.h"
#include "Physics/MemoryStream.h"

namespace ECMemory
{
}

void *__cdecl memcpy(void *dst, const void *src, unsigned int count);

void __cdecl operator delete(void *) throw();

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
