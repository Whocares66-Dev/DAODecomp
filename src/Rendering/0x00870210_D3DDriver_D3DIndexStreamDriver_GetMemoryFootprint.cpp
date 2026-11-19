// Candidate for 0x00870210 D3DDriver::D3DIndexStreamDriver::GetMemoryFootprint.

namespace D3DDriver {
class D3DIndexStreamDriver {
public:
    void GetMemoryFootprint(unsigned int* size, unsigned int* extra);

    int pad0[6];                        // 0x00..0x17
    unsigned int bufferLength;          // 0x18
};
}

// FUNCTION: 0x00870210
void D3DDriver::D3DIndexStreamDriver::GetMemoryFootprint(unsigned int* size, unsigned int* extra)
{
    *size = 0;
    *extra = 0;
    *size += 0x4c;
    *size = *size + bufferLength;
    *extra += bufferLength;
}
