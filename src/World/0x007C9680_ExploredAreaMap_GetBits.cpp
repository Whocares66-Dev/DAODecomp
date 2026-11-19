// Candidate for 0x007C9680 ExploredAreaMap::GetBits. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ExploredAreaMap {
public:
    int pad0[4];
    unsigned char* bits;
    int bitsSize;
    void* GetBits(unsigned int* outSize);
};

// FUNCTION: 0x007C9680
void* ExploredAreaMap::GetBits(unsigned int* outSize)
{
    *outSize = bitsSize;
    return bits;
}
