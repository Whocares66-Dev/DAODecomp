// Candidate for 0x004D45E0 Endian::SwapVector3. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Endian {
public:
    static void SwapUInt32Array(void* p, int count);
    void SwapVector3();
};

// FUNCTION: 0x004D45E0
void Endian::SwapVector3()
{
    SwapUInt32Array(this, 3);
}
