// Candidate for 0x0057E3E0 GraphicsStructures::MeshChunk::GetVertexDataSize. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class MeshChunk {
public:
    int pad0[0x24 / 4];
    unsigned int vertexSize;   // +0x24
    int pad1[(0x4C - 0x28) / 4];
    unsigned int vertexCount;  // +0x4C
    unsigned int GetVertexDataSize();
};
}

// FUNCTION: 0x0057E3E0
unsigned int GraphicsStructures::MeshChunk::GetVertexDataSize()
{
    return vertexCount * vertexSize;
}
