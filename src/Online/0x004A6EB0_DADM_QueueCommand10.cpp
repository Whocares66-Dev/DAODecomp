#include "DADM/PacketBuffer.h"

// The exe keeps ecx across these calls: their bodies (0x004A4A50, 0x004A4A30) are visible here, not inlined.
__declspec(noinline) void DADM::PacketBuffer::WriteByte(unsigned char value)
{
    *cursor = value;
    cursor += 1;
    consumed += 1;
}

__declspec(noinline) void DADM::PacketBuffer::WriteDword(unsigned int value)
{
    *dwordCursor = value;
    dwordCursor += 1;
    consumed += 4;
}

// FUNCTION: 0x004A6EB0
bool DADM::QueueCommand10(int value, int unused)
{
    PacketBuffer* a = new PacketBuffer();
    a->Allocate(5);
    a->WriteByte(0x0a);
    a->WriteDword(value);
    PacketBuffer* b = new PacketBuffer();
    value = (int)b;
    b->Allocate(9);
    b->WriteDword(a->size);
    b->WriteBytes(a->data, a->size);
    queue.push_back(*(unsigned int*)&value);
    return true;
}
