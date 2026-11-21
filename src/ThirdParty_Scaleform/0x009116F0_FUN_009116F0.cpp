#include <windows.h>
extern "C" void _WriteBarrier(void);
#pragma intrinsic(_WriteBarrier)
class GMemory {
public:
    static void __stdcall Free(void*);
};
struct RCNode {
    int unk0, unk4;
    volatile LONG refCount;
};
struct Elem {
    RCNode* name;
    int unk4, unk8;
};
int** __fastcall FUN_0090F280(int**);
struct ElemArray {
    Elem* data;
    unsigned size, packedCapacity;
    void FUN_00985F50(unsigned);
    void FUN_009116F0(unsigned);
    __forceinline void ResizeNoConstruct(unsigned, unsigned);
};

__forceinline void ElemArray::ResizeNoConstruct(unsigned n, unsigned old)
{
    size = n;
    if (n < old) {
        for (unsigned i = n; i < old; ++i) {
            RCNode* p = data[i].name;
            if (InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0)
                GMemory::Free(p);
        }
    }
    unsigned packed = packedCapacity;
    unsigned cap = packed & 0x3fffffff;
    if (!n) {
        unsigned mode = packed >> 30;
        if (!mode || !(((unsigned char)(mode >> 1) & 1) && 0 < cap || (mode & 1))) {
            (volatile unsigned&)packedCapacity = packed & 0xc0000000;
            Elem* p = (Elem* volatile&)data;
            if (p)
                GMemory::Free(p);
            data = 0;
        }
    } else if (size > (packed & 0x3fffffff) || size <= (cap >> 1)) {
        FUN_00985F50(size + (size >> 2));
    }
}

// Resizes the entry array, releasing removed names and initializing added names.
// FUNCTION: 0x009116F0
void ElemArray::FUN_009116F0(unsigned n)
{
    unsigned old = size;
    ResizeNoConstruct(n, old);
    _WriteBarrier();
    if (old < n) {
        for (unsigned i = old; i < n; ++i) {
            Elem* p = &data[i];
            if (p)
                FUN_0090F280((int**)p);
        }
    }
}
