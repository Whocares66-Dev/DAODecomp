#pragma once

#include <stddef.h>
#include <string.h>

namespace Physics
{
// CopyNamedDesc (0x008378A0) converts this engine record to SDK NxMeshData.
struct MeshFootprint
{
    void *verticesPosBegin;
    void *verticesNormalBegin;
    unsigned int verticesPosByteStride;
    unsigned int verticesNormalByteStride;
    unsigned int maxVertices;
    unsigned int *numVerticesPtr;
    unsigned int *indicesBegin;
    unsigned int indicesByteStride;
    unsigned int maxIndices;
    unsigned int *numIndicesPtr;
    unsigned int *parentIndicesBegin;
    unsigned int parentIndicesByteStride;
    unsigned int maxParentIndices;
    unsigned int *numParentIndicesPtr;
    unsigned int flags;
    const char *name;

    MeshFootprint()
    {
        memset(this, 0, sizeof(*this));
    }
};
} // namespace Physics
