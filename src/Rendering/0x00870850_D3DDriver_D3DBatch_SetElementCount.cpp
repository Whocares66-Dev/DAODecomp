// Candidate for 0x00870850 D3DDriver::D3DBatch::SetElementCount.

class D3DDriver {
public:
    static unsigned GetPrimitiveCount(unsigned count, unsigned primitiveType);

    class D3DBatch {
    public:
        char pad0[0x64];
        unsigned primitiveCount;   // +0x64
        unsigned primitiveType;    // +0x68

        void SetElementCount(unsigned count);
    };
};

// FUNCTION: 0x00870850
void D3DDriver::D3DBatch::SetElementCount(unsigned count)
{
    primitiveCount = D3DDriver::GetPrimitiveCount(count, primitiveType);
}
