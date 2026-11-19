void* __cdecl operator_new(unsigned int size);
void* __cdecl memcpy(void* dst, const void* src, unsigned int count);

namespace DADM {
class PacketBuffer {
public:
    PacketBuffer() throw();
    bool Allocate(unsigned int size);
    PacketBuffer* Append(void* data, unsigned int length);
    int unk0;
    int unk4;
    int unk8;
    int unkC;
};
}

// FUNCTION: 0x004A55F0
DADM::PacketBuffer* DADM::PacketBuffer::Append(void* data, unsigned int length)
{
    PacketBuffer* r = new PacketBuffer();
    if (unk0 != 0) {
        r->Allocate(unk8 + length);
        memcpy((void*)r->unk0, (void*)unk0, unk8);
        memcpy((void*)(r->unk0 + unk8), data, length);
    }
    return r;
}
