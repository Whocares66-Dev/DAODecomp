#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

struct Entry {
    int unk0, unk4, unk8, unkC, unk10, unk14;
    char pad18[12];
    char unk24;
};

class GFxArrayData {
public:
    Entry* data;
    unsigned size;
    unsigned capacity;

    void FUN_00979560(unsigned n);
    void FUN_00991A30(unsigned n);

    __forceinline void ReserveZero(unsigned cap) {
        unsigned count = cap & 0x3fffffff;
        if (!(cap >> 30) ||
            ((!((unsigned char)(cap >> 31) & 1) || count <= 0) &&
             !((unsigned char)(cap >> 30) & 1))) {
            capacity = cap & 0xc0000000;
            if (data)
                GMemory::Free(data);
            data = 0;
        }
    }
};

// Resizes the array and initializes the entries added at its end.
// FUNCTION: 0x00991A30
void GFxArrayData::FUN_00991A30(unsigned n) {
    unsigned cap = capacity;
    unsigned old = size;
    unsigned count = cap & 0x3fffffff;
    size = n;

    if (n == 0) {
        ReserveZero(cap);
    } else if (n > count || n <= (count >> 1)) {
        FUN_00979560(n + (n >> 2));
    }

    _ReadWriteBarrier();
    if (old < n) {
        unsigned offset = old * sizeof(Entry);
        unsigned remaining = n - old;
        do {
            Entry* p = (Entry*)((char*)data + offset);
            if (p) {
                p->unk0 = -1;
                p->unk4 = 0;
                p->unk8 = -1;
                p->unkC = 0;
                p->unk10 = 0;
                p->unk14 = 0;
                p->unk24 = 0;
            }
            offset += sizeof(Entry);
        } while (--remaining);
    }
}
