// Candidate for 0x0083A5B0 Physics::MemoryReadStream::readFloat. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {

class MemoryReadStream {
public:
    int pad0[2];
    unsigned int* cursor;   // +0x8
    __forceinline unsigned int readU32() {
        unsigned int v = *cursor;
        cursor = cursor + 1;
        return v;
    }
    float readFloat();
};

}

// FUNCTION: 0x0083A5B0
float Physics::MemoryReadStream::readFloat()
{
    unsigned int b = readU32();
    return *(float*)&b;
}
