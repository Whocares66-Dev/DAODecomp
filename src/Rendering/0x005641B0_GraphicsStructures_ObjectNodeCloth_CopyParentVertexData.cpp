#include "GraphicsStructures/ObjectNodeCloth.h"
#include "Physics/PhysicsCloth.h"
#include <string.h>

static __forceinline bool HasParentData(const Physics::PhysicsCloth* cloth)
{
    NxMeshData* m = static_cast<NxMeshData*>(cloth->meshData);
    return m->parentIndicesBegin != 0 || m->numParentIndicesPtr != 0;
}

// FUNCTION: 0x005641B0
bool GraphicsStructures::ObjectNodeCloth::CopyParentVertexData()
{
    if (HasParentData(physicsCloth)) {
        NxMeshData* mesh = static_cast<NxMeshData*>(physicsCloth->meshData);
        unsigned int numVertices = *mesh->numVerticesPtr;
        char* dst = static_cast<char*>(workingVertices);
        const unsigned int* parentPtr = static_cast<const unsigned int*>(mesh->parentIndicesBegin) + restVertexCount;
        for (unsigned int v = 0; v < numVertices; ++v) {
            char* src = static_cast<char*>(workingVertices) + (*parentPtr) * vertexStride;
            unsigned int rangeCount = uvRanges.size();
            for (unsigned int i = 0; i < rangeCount; ++i) {
                memcpy(dst + uvRanges[i].first, src + uvRanges[i].first, uvRanges[i].second);
            }
        }
        restVertexCount = numVertices;
    }
    return true;
}
