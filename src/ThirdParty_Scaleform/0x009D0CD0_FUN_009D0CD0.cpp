#include <string.h>

class GMemory {
public:
    static void* __stdcall Alloc(unsigned size);
    static void* __stdcall Realloc(void* data, unsigned size);
    static void __stdcall Free(void* data);
};

typedef struct {
    unsigned short* data;
    unsigned unk4;
    unsigned capacityAndFlags;
    void FUN_009D0CD0(unsigned count);
} Unnamed;

__forceinline bool HasFlag(unsigned flags, unsigned bit) {
    return (static_cast<unsigned char>(flags >> bit) & 1) != 0;
}

// Reserves storage for two-byte elements, honoring the flags that prevent shrinking or freeing.
// FUNCTION: 0x009D0CD0
void Unnamed::FUN_009D0CD0(unsigned count) {
    unsigned state = capacityAndFlags;
    unsigned needed = static_cast<volatile unsigned&>(count);
    unsigned flags = state >> 30;
    if (flags) {
        if (HasFlag(flags, 1) && needed < (state & 0x3fffffff)) return;
        if (HasFlag(flags, 0) && !needed) return;
    }
    capacityAndFlags = (state & 0xc0000000) | needed;
    if (!needed) {
        if (data) GMemory::Free(data);
        data = 0;
    } else if (data) {
        data = static_cast<unsigned short*>(GMemory::Realloc(data, needed * sizeof(*data)));
    } else {
        unsigned bytes = needed * sizeof(*data);
        data = static_cast<unsigned short*>(GMemory::Alloc(bytes));
        memset(data, 0, bytes);
    }
}
