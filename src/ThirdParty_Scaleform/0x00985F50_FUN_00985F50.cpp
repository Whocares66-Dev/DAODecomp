#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void* __stdcall Realloc(void*, unsigned); void __stdcall Free(void*); }
// Resizes the allocation according to the flags in its capacity field.
// FUNCTION: 0x00985F50
void __fastcall FUN_00985F50(unsigned* self, void*, unsigned count) {
    unsigned value = self[2];
    unsigned flags = value >> 30;
    if (flags) {
        if (((unsigned char)(flags >> 1)) & 1) {
            if (count < (value & 0x3fffffff)) return;
        }
        if ((flags & 1) && !count) return;
    }
    self[2] = (value & 0xc0000000) | count;
    if (!count) {
        if (*(void**)self) GMemory::Free(*(void**)self);
        *(void**)self = 0;
    } else if (*(void**)self) {
        *(void**)self = GMemory::Realloc(*(void**)self, count * 12);
    } else {
        unsigned size = count * 12;
        *(void**)self = GMemory::Alloc(size);
        memset(*(void**)self, 0, size);
    }
}
