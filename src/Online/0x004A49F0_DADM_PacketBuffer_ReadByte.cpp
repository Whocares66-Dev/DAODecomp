// Candidate for 0x004A49F0 DADM::PacketBuffer::ReadByte. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace DADM {
class PacketBuffer {
public:
    int unk0;
    unsigned char* cursor;   // +0x04
    int unk8;
    int count;               // +0x0C
    unsigned char ReadByte();
};
}

// FUNCTION: 0x004A49F0
unsigned char DADM::PacketBuffer::ReadByte()
{
    unsigned char b = *this->cursor;
    this->count = this->count + 1;
    this->cursor = this->cursor + 1;
    return b;
}
