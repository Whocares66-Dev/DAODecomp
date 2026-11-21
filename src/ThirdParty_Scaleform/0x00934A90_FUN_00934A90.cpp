#include <new>

class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

struct RefObj {
    char pad0[12];
    int refs;
    void FUN_009802B0();
};

struct Element {
    RefObj* ptr;

    __forceinline Element(const Element& other) : ptr(other.ptr) {
        ++ptr->refs;
    }

    __forceinline ~Element() {
        RefObj* object = ptr;
        if (--object->refs == 0)
            object->FUN_009802B0();
    }
};

struct Data {
    Element* data;
    unsigned size;
    unsigned packedCapacity;
    Element defaultValue;

    __forceinline void ReserveZero(unsigned requested) {
        unsigned mode = packedCapacity >> 30;
        if (mode) {
            if ((unsigned char)(mode >> 1) & 1) {
                if (requested < (packedCapacity & 0x3fffffff))
                    return;
            }
            if (mode & 1)
                return;
        }
        static_cast<volatile unsigned&>(packedCapacity) = packedCapacity & 0xc0000000;
        Element* ptr = static_cast<Element* volatile&>(data);
        if (ptr)
            GMemory::Free(ptr);
        data = 0;
    }

    void FUN_00985E80(unsigned requested);
    void FUN_00934A90(unsigned count);
};

// Resizes the array, releasing removed references and copying the default reference into new entries.
// FUNCTION: 0x00934A90
void Data::FUN_00934A90(unsigned count) {
    unsigned oldSize = size;
    size = count;
    for (unsigned i = count; i < oldSize; ++i)
        data[i].~Element();

    unsigned capacity = packedCapacity & 0x3fffffff;
    if (!count) {
        ReserveZero(count);
    } else if (size > capacity || size <= (capacity >> 1)) {
        FUN_00985E80((size >> 2) + size);
    }
    for (unsigned i = oldSize; i < count; ++i)
        new (data + i) Element(defaultValue);
}
