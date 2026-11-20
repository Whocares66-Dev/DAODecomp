#include <windows.h>
namespace GMemory { void __stdcall Free(void*); }
unsigned __stdcall FUN_0090F0D0(const unsigned char*, unsigned, unsigned);
// Initializes a result and hashes the referenced data while holding a reference.
// FUNCTION: 0x009A90C0
void* __fastcall FUN_009A90C0(void* self, void*, int value, unsigned* data) {
    ((int*)self)[0] = value;
    ((unsigned* volatile*)self)[1] = data;
    InterlockedExchangeAdd((volatile LONG*)(data + 2), 1);
    unsigned size = data[0] & 0x7fffffff;
    ((unsigned*)self)[2] = FUN_0090F0D0((unsigned char*)(data + 3), size, 0x1505) + ((int*)self)[0];
    if (InterlockedExchangeAdd((volatile LONG*)(data + 2), -1) - 1 == 0) GMemory::Free(data);
    return self;
}
