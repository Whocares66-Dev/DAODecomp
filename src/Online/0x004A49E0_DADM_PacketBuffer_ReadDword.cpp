// Candidate for 0x004A49E0 DADM::PacketBuffer::ReadDword. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace DADM {
class PacketBuffer {
public:
    int unk0;               // +0
    unsigned int* cursor;   // +4
    int unk8;               // +8
    int consumed;           // +0xc
    unsigned int ReadDword();
};
}

// FUNCTION: 0x004A49E0
namespace DADM {
unsigned int PacketBuffer::ReadDword() {
    unsigned int v = *cursor;
    consumed += 4;
    cursor += 1;
    return v;
}
}
