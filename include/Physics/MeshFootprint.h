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
    void *indicesBegin;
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

typedef char MeshFootprint_size[sizeof(MeshFootprint) == 0x40 ? 1 : -1];
typedef char MeshFootprint_flags_offset[offsetof(MeshFootprint, flags) == 0x38 ? 1 : -1];
typedef char MeshFootprint_name_offset[offsetof(MeshFootprint, name) == 0x3C ? 1 : -1];
} // namespace Physics
