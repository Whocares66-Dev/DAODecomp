// Candidate for 0x0055A370 GraphicsStructures::ObjectNodeMesh::GetMeshChunkFlag_0x1D0.

namespace GraphicsStructures {
class MeshChunkData {
public:
    int pad0[0x1d0 / 4];
    unsigned char flag1D0;  // +0x1D0
};

class ObjectNodeMesh {
public:
    int pad0[0x14c / 4];
    MeshChunkData* chunk14C;  // +0x14C
    int pad1[(0x174 - 0x150) / 4];
    ObjectNodeMesh* node174;  // +0x174 (chunk owner)
    unsigned char GetMeshChunkFlag_0x1D0();
};
}

// FUNCTION: 0x0055A370
unsigned char GraphicsStructures::ObjectNodeMesh::GetMeshChunkFlag_0x1D0()
{
    GraphicsStructures::MeshChunkData* p = node174->chunk14C;
    if (p == 0)
        return 0;
    return p->flag1D0;
}
