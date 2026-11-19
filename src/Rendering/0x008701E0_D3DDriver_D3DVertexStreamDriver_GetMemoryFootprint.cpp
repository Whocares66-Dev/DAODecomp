namespace D3DDriver {
class D3DVertexStreamDriver {
public:
    int pad0[6];                 // 0x00..0x17
    unsigned int size;           // 0x18

    void GetMemoryFootprint(unsigned int* objectBytes, unsigned int* bufferBytes);
};
}

// FUNCTION: 0x008701E0
void D3DDriver::D3DVertexStreamDriver::GetMemoryFootprint(unsigned int* objectBytes, unsigned int* bufferBytes)
{
    *objectBytes = 0;
    *bufferBytes = 0;
    *objectBytes += 0x50;
    *objectBytes = size + *objectBytes;
    *bufferBytes += size;
}
