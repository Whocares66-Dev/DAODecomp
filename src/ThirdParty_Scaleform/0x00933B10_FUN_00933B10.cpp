#include <string.h>

class GMemory {
public:
    static void* __stdcall Alloc(unsigned size);
    static void* __stdcall Realloc(void* ptr, unsigned size);
    static void __stdcall Free(void* ptr);
};

struct ArrayData {
    void* data;
    unsigned unk4;
    unsigned unk8;
};

// Resizes an eight-byte element buffer subject to its capacity flags.
// FUNCTION: 0x00933B10
void __fastcall FUN_00933B10(ArrayData* self, void*, volatile unsigned requested) {
    const unsigned packed = self->unk8;
    unsigned count = requested;
    unsigned flags = packed >> 30;
    if (flags) {
        if ((unsigned char)(flags >> 1) & 1) {
            if (count < (packed & 0x3fffffff)) return;
        }
        if ((flags & 1) && !count) return;
    }
    self->unk8 = (packed & 0xc0000000) | count;
    if (!count) {
        if (self->data) GMemory::Free(self->data);
        self->data = 0;
    } else if (self->data) {
        self->data = GMemory::Realloc(self->data, count * 8);
    } else {
        unsigned size = count * 8;
        self->data = GMemory::Alloc(size);
        memset(self->data, 0, size);
    }
}

