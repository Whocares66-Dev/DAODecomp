// Candidate for 0x008680E0 D3DDriver::GetPrimitiveCount.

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

// FUNCTION: 0x008680E0
unsigned D3DDriver::GetPrimitiveCount(unsigned count, unsigned primitiveType)
{
    switch (primitiveType) {
    case 4:
        return count / 3;
    case 5:
    case 6:
        return count - 2;
    case 2:
        return count >> 1;
    case 3:
        return count - 1;
    case 1:
        return count;
    default:
        return 0;
    }
}
