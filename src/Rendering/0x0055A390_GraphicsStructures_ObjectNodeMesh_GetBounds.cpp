// Candidate for 0x0055A390 GraphicsStructures::ObjectNodeMesh::GetBounds. Check: python tools/daocheck.py <this file>

#include "GraphicsStructures/MeshChunk.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {


class ObjectNodeMeshData {
public:
    int pad0[0x14c / 4];
    MeshChunk* chunk14c;  // +0x14c
};

class ObjectNodeMesh {
public:
    int pad0[0x174 / 4];
    ObjectNodeMeshData* data174;  // +0x174
    void GetBounds(void* sphere, void* aabb);
};
}

// FUNCTION: 0x0055A390
void GraphicsStructures::ObjectNodeMesh::GetBounds(void* sphere, void* aabb)
{
    MeshChunk* c = data174->chunk14c;
    if (c != 0) {
        c->GetBounds(sphere, aabb);
        return;
    }
}
