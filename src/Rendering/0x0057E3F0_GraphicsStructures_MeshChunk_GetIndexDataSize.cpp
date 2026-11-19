namespace GraphicsStructures {
class MeshChunk {
public:
    int pad0[0x2C / 4];
    unsigned int indexCount;   // +0x2C
    int pad1[(0x34 - 0x30) / 4];
    unsigned int indexFormat;  // +0x34
    unsigned int GetIndexDataSize();
};
}

// FUNCTION: 0x0057E3F0
unsigned int GraphicsStructures::MeshChunk::GetIndexDataSize()
{
    unsigned int count = indexCount;
    unsigned int format = indexFormat;
    if (format != 0) {
        if (format == 1)
            count = count * 2;
        else
            return 0;
    }
    return count * 2;
}
