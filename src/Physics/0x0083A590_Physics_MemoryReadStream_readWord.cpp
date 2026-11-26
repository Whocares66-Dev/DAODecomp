// Candidate for 0x0083A590 Physics::MemoryReadStream::readWord. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {

class MemoryReadStream {
public:
    int pad0[2];
    unsigned short* cursor;   // +0x8
    unsigned short readWord();
};

}

// FUNCTION: 0x0083A590
unsigned short Physics::MemoryReadStream::readWord()
{
    unsigned short* p = this->cursor;
    unsigned short v = *p;
    this->cursor = p + 1;
    return v;
}
