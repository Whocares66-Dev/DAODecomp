#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <../../../Tools/NxuStream2/NXU_Streaming.h>

// Both NXU write-buffer vftables use this implementation in slot 8.
// FUNCTION: 0x008D86C0
NxStream &NXU::MemoryWriteBuffer::storeWord(NxU16 value)
{
    storeBuffer(&value, sizeof(value));
    return *this;
}
