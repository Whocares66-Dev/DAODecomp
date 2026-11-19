// Candidate for 0x008652B0 D3DDriver::GetFormatDepthBits.

class D3DDriver {
public:
    static unsigned GetPrimitiveCount(unsigned count, unsigned primitiveType);
    static int GetFormatDepthBits(int format);

    class D3DBatch {
    public:
        char pad0[0x64];
        unsigned primitiveCount;   // +0x64
        unsigned primitiveType;    // +0x68

        void SetElementCount(unsigned count);
    };
};

// FUNCTION: 0x008652B0
int D3DDriver::GetFormatDepthBits(int format)
{
    switch (format) {
    case 0x47:
    case 0x52:
        return 0x20;
    case 0x4b:
    case 0x4d:
    case 0x4f:
    case 0x53:
        return 0x18;
    case 0x46:
    case 0x50:
        return 0x10;
    case 0x49:
        return 0xf;
    default:
        return 0;
    }
}
