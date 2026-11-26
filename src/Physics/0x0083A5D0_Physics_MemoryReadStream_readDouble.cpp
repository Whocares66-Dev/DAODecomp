// Candidate for 0x0083A5D0 Physics::MemoryReadStream::readDouble.

namespace Physics {

struct Raw8 {
    unsigned int lo;
    unsigned int hi;
};

class MemoryReadStream {
public:
    int pad0[2];
    Raw8* cursor;   // +0x8
    double readDouble();
};

}

// FUNCTION: 0x0083A5D0
double Physics::MemoryReadStream::readDouble()
{
    Raw8* p = this->cursor;
    union {
        double d;
        Raw8 r;
    } v;
    v.r = *p;
    this->cursor = p + 1;
    return v.d;
}
