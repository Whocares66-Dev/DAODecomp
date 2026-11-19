namespace GraphicsStructures {
unsigned int __cdecl CountVertexElements(void* elements);

class MeshChunk {
public:
    int pad0[6];
    unsigned int unk18;   // +0x18
    unsigned int unk1C;   // +0x1C
    void* vertexElements; // +0x20
    void GetMemoryFootprint(unsigned int* a, unsigned int* b);
};
}

// FUNCTION: 0x0057E600
void GraphicsStructures::MeshChunk::GetMemoryFootprint(unsigned int* size, unsigned int* extra)
{
    *size = 0;
    *extra = 0;
    *size += 0x1e0;
    *size += unk18 * 2;
    *size += CountVertexElements(vertexElements) * 0x18;
}
