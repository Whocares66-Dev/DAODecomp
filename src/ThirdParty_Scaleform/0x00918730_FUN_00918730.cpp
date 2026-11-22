#include <new>

class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

#include "GFxResource.h"

struct Data {
    struct Element {
        GFxResource* ptr;

        Element() : ptr(0) {}
        ~Element() {
            if (ptr) ptr->Release();
        }
    };

    Element* entries;
    unsigned size;
    unsigned packedCapacity;

    __forceinline void ReserveZero(unsigned requested) {
        unsigned flags = packedCapacity >> 30;
        if (flags) {
            if ((unsigned char)(flags >> 1) & 1) {
                if (requested < (packedCapacity & 0x3fffffff)) return;
            }
            if (flags & 1) return;
        }

        static_cast<volatile unsigned&>(packedCapacity) = packedCapacity & 0xc0000000;
        Element* data = static_cast<Element* volatile&>(entries);
        if (data) GMemory::Free(data);
        entries = 0;
    }

    void FUN_00985E80(unsigned requested);
    void FUN_00918730(unsigned count);
};

// Resizes the pointer array, releasing removed references and clearing new entries.
// FUNCTION: 0x00918730
void Data::FUN_00918730(unsigned count) {
    unsigned old = size;
    size = count;
    for (unsigned i = count; i < old; ++i) {
        entries[i].~Element();
    }

    unsigned packed = packedCapacity;
    unsigned capacity = packed & 0x3fffffff;
    if (!count) {
        ReserveZero(count);
    } else if (size > capacity || size <= (capacity >> 1)) {
        FUN_00985E80((size >> 2) + size);
    }

    for (unsigned i = old; i < count; ++i) {
        new (entries + i) Element;
    }
}

