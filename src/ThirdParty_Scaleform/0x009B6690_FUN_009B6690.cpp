#include <new>

class GMemory {
public:
    static void __stdcall Free(void*);
};

struct GASValue {
    int unk0, unk4;
    unsigned char unk8;

    void FUN_00980BA0(void*, unsigned char);
    void FUN_00980BF0();

    __forceinline GASValue() throw() { FUN_00980BA0(0, 0); }
    __forceinline ~GASValue() throw() { FUN_00980BF0(); }
};

struct Entry {
    int unk0, unk4;
    GASValue value;
    int unk14, unk18;
};

struct Data {
    Entry* entries;
    unsigned size;
    unsigned packedCapacity;

    __forceinline void ReserveZero(unsigned requested) {
        unsigned mode = packedCapacity >> 30;
        if (mode) {
            if ((unsigned char)(mode >> 1) & 1) {
                if (requested < (packedCapacity & 0x3fffffff)) return;
            }
            if (mode & 1) return;
        }
        static_cast<volatile unsigned&>(packedCapacity) = packedCapacity & 0xc0000000;
        Entry* ptr = static_cast<Entry* volatile&>(entries);
        if (ptr) GMemory::Free(ptr);
        entries = 0;
    }

    void FUN_00972A10(unsigned);
    void FUN_009B6690(unsigned);
};

// Resizes the entry array, destroying removed values and constructing new ones.
// FUNCTION: 0x009B6690
void Data::FUN_009B6690(unsigned requested)
{
    const unsigned newSize = requested;
    const unsigned oldSize = size;
    size = newSize;

    for (unsigned i = newSize; i < oldSize; ++i)
        entries[i].~Entry();

    const unsigned capacity = packedCapacity & 0x3fffffff;
    if (!requested) {
        ReserveZero(requested);
    } else if (size > capacity || size <= (capacity >> 1)) {
        FUN_00972A10((size >> 2) + size);
    }

    for (unsigned i = oldSize; i < newSize; ++i)
        new (entries + i) Entry;
}
