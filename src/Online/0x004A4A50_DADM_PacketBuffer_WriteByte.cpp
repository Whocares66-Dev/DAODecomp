// Candidate for 0x004A4A50 DADM::PacketBuffer::WriteByte. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace DADM {
class PacketBuffer {
public:
    void WriteByte(unsigned char value);
    int unk0;                // +0
    unsigned char* cursor;   // +4
    int unk8;                // +8
    int consumed;            // +0xc
};
}

// FUNCTION: 0x004A4A50
void DADM::PacketBuffer::WriteByte(unsigned char value)
{
    *cursor = value;
    cursor += 1;
    consumed += 1;
}
