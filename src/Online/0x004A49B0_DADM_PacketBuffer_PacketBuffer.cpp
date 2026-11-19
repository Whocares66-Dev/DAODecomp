// Candidate for 0x004A49B0 DADM::PacketBuffer::PacketBuffer. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace DADM {
class PacketBuffer {
public:
    PacketBuffer();
    int unk0;
    int unk4;
    int unk8;
    int unkC;
};
}

// FUNCTION: 0x004A49B0
DADM::PacketBuffer::PacketBuffer()
{
    unk0 = 0;
    unk8 = 0;
    unkC = 0;
    unk4 = 0;
}
