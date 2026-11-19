// Candidate for 0x0083A580 Physics::MemoryReadStream::readByte.

namespace Physics {

class MemoryReadStream {
public:
    int pad0[2];
    unsigned char* cursor;   // +0x8
    unsigned char readByte();
};

}

// FUNCTION: 0x0083A580
unsigned char Physics::MemoryReadStream::readByte()
{
    unsigned char* p = this->cursor;
    unsigned char v = *p;
    this->cursor = p + 1;
    return v;
}
