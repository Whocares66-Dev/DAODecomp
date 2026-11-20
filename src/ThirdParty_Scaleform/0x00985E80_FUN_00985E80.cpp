#include <string.h>
namespace GMemory {
void* __stdcall Alloc(unsigned int);
void* __stdcall Realloc(void*, unsigned int);
void __stdcall Free(void*);
}
struct Data { void* ptr; unsigned int unk4; unsigned int unk8; };
// Resizes the buffer subject to its stored flags.
// FUNCTION: 0x00985E80
void __fastcall FUN_00985E80(Data* self, void*, unsigned int n) {
    unsigned int value = self->unk8;
    unsigned int flags = value >> 30;
    if (flags) {
        if ((unsigned char)(flags >> 1) & 1) {
            if (n < (value & 0x3fffffff)) return;
        }
        if ((flags & 1) && !n) return;
    }
    self->unk8 = (value & 0xc0000000) | n;
    void* p = self->ptr;
    if (!n) {
        if (p) GMemory::Free(p);
        self->ptr = 0;
    } else if (p) {
        self->ptr = GMemory::Realloc(p, n * 4);
    } else {
        unsigned int size = n * 4;
        self->ptr = GMemory::Alloc(size);
        memset(self->ptr, 0, size);
    }
}

