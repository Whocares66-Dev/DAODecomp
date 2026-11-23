#include "DADM/PacketBuffer.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x004A8360
bool DADM::RequestFullStatus()
{
    ClearMessageEntries();
    PacketBuffer* first;
    void* p = operator_new(0x10);
    if (p != 0) {
        first = new (p) PacketBuffer();
    } else {
        first = 0;
    }
    first->Allocate(5);
    first->WriteByte(9);
    PacketBuffer* second;
    void* q = operator_new(0x10);
    if (q != 0) {
        second = new (q) PacketBuffer();
    } else {
        second = 0;
    }
    unsigned int local = (unsigned int)second;
    second->Allocate(9);
    second->WriteDword(first->size);
    second->WriteBytes(first->data, first->size);
    queue.push_back(&local);
    return true;
}
