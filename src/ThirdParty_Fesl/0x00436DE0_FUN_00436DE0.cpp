#include <stddef.h>
class FeslBuffer { public: int unk0; unsigned char* data; int pad8[256]; unsigned int limit; int unk40c; unsigned int offset; int error; void Write(void* src, size_t count); };
class FeslBufferOwner { public: int unk0; FeslBuffer* unk4; void FUN_00436C50(unsigned int& count); __forceinline unsigned int FetchLength() { unsigned int n=0; FUN_00436C50(n); return n; } void FUN_00436DE0(char* destination, int maximum); };
// Reads a length, checks the buffer limit, copies data and terminates the destination.
// FUNCTION: 0x00436DE0
void FeslBufferOwner::FUN_00436DE0(char* destination, int maximum)
{
    unsigned int local_4 = FetchLength();
    FeslBuffer* buffer = unk4;
    if (buffer->offset + local_4 > buffer->limit) {
        buffer->error = -1004;
        return;
    }
    unsigned int sVar1 = local_4;
    if (local_4 > 0) {
        buffer->Write(destination, local_4);
    }
    if ((int)sVar1 >= maximum) {
        sVar1 = maximum;
    }
    destination[sVar1] = 0;
}

