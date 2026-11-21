#include <intrin.h>

namespace GMemory { void __stdcall Free(void*); }

struct FUN_009D1C70_type {
    char pad0[0x54];
    FUN_009D1C70_type* FUN_009D1C70();
    void FUN_009D37A0();
};

struct Unnamed {
    FUN_009D1C70_type* data;
    unsigned size;
    unsigned capacity;

    void FUN_009D0D60(unsigned);
    void FUN_009D3A40(unsigned);
    __forceinline void ResizeStorage(unsigned n, unsigned old);
};

__forceinline void Unnamed::ResizeStorage(unsigned n, unsigned old)
{
    size = n;
    for (unsigned i = n; i < old; ++i)
        data[i].FUN_009D37A0();

    unsigned packed = capacity;
    unsigned cap = packed & 0x3fffffff;
    if (!n) {
        unsigned flags = packed >> 30;
        unsigned savedFlags;
        static_cast<volatile unsigned&>(savedFlags) = flags;
        if (!flags || !(((unsigned char)(flags >> 1) & 1) && 0 < cap || (savedFlags & 1))) {
            static_cast<volatile unsigned&>(capacity) = packed & 0xc0000000;
            FUN_009D1C70_type* p = static_cast<FUN_009D1C70_type* volatile&>(data);
            if (p)
                GMemory::Free(p);
            data = 0;
        }
    } else if (size > (packed & 0x3fffffff) || size <= (cap >> 1)) {
        FUN_009D0D60(size + (size >> 2));
    }
}

// Resizes the array, destroying removed elements and initializing new ones in place.
// FUNCTION: 0x009D3A40
void Unnamed::FUN_009D3A40(unsigned n)
{
    unsigned old = size;
    ResizeStorage(n, old);
    _WriteBarrier();
    for (unsigned i = old; i < n; ++i) {
        FUN_009D1C70_type* p = data + i;
        if (p)
            p->FUN_009D1C70();
    }
}
