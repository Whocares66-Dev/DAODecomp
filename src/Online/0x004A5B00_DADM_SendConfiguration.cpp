#include "DADM/PacketBuffer.h"  // verified class header (tools/adopt.py)
// stand-in body of WriteByte (0x004A4A50), defined earlier so the callee-clobber tracking matches
__declspec(noinline) void DADM::PacketBuffer::WriteByte(unsigned char value)
{
    *cursor = value;
    cursor += 1;
    consumed += 1;
}

// FUNCTION: 0x004A5B00
bool DADM::SendConfiguration(const ECBase::PoolString& idString)
{
    PacketBuffer* a = new PacketBuffer();
    unsigned int len = idString.size() * 2 + 5;
    a->Allocate(len);
    a->WriteByte(0x0c);
    a->WriteWString(idString);
    PacketBuffer* b = new PacketBuffer();
    b->Allocate(len + 4);
    b->WriteDword(a->unk8);
    b->WriteBytes((void*)a->unk0, a->unk8);
    unsigned int n = b->unk8;
    void* data = (void*)b->unk0;
    return SendToControlSocket(data, n);
}
