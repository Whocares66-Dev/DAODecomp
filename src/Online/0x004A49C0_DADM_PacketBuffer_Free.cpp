// Candidate for 0x004A49C0 DADM::PacketBuffer::Free.

namespace ECMemory {
void __cdecl operator_delete(void *p);
}

namespace DADM {
class PacketBuffer {
public:
    void *data;   // +0
    int unk4;
    int unk8;
    int unkC;
    void Free();
};
}

// FUNCTION: 0x004A49C0
void DADM::PacketBuffer::Free()
{
    if (data != 0) {
        ECMemory::operator_delete(data);
    }
    data = 0;
}
