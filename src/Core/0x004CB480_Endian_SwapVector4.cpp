// Candidate for 0x004CB480 Endian::SwapVector4. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Endian {
public:
    static void SwapUInt32Array(void* p, int count);
    void SwapVector4();
};

// FUNCTION: 0x004CB480
void Endian::SwapVector4()
{
    SwapUInt32Array(this, 4);
}
