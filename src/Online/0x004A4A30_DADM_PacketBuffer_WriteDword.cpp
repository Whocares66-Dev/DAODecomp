// Candidate for 0x004A4A30 DADM::PacketBuffer::WriteDword. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace DADM {
class PacketBuffer {
public:
    int unk0;
    unsigned int* cursor;   // +4
    int unk8;
    int consumed;           // +0xc
    void WriteDword(unsigned int value);
};
}

// FUNCTION: 0x004A4A30
namespace DADM {
void PacketBuffer::WriteDword(unsigned int value) {
    *cursor = value;
    cursor += 1;
    consumed += 4;
}
}
