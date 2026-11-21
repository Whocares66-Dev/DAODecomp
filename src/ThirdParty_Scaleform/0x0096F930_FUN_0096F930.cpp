#include <new>

class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

struct Entry;

struct Storage {
    Entry** data;
    unsigned size;
    unsigned capacity;
};

struct Array {
    int unk0;
    Storage storage;

    __forceinline Array() {
        storage.data = 0;
        storage.size = 0;
        storage.capacity = 0;
    }

    ~Array() throw();
};

class GFxArrayData {
public:
    Array* data;
    unsigned size;
    unsigned capacity;

    void FUN_009229C0(unsigned requestedCapacity);
    void FUN_0096F930(unsigned requestedSize);
};

// Resizes the array, destroying removed elements and constructing new elements in place.
// FUNCTION: 0x0096F930
void GFxArrayData::FUN_0096F930(unsigned requestedSize)
{
    const unsigned newSize = static_cast<volatile unsigned&>(requestedSize);
    const unsigned oldSize = size;
    size = newSize;
    for (unsigned i = newSize; i < oldSize; ++i) {
        data[i].~Array();
    }

    const unsigned packed = capacity;
    const unsigned count = packed & 0x3fffffff;
    if (requestedSize == 0) {
        const unsigned flags = packed >> 30;
        if (!flags || ((!((unsigned char)(flags >> 1) & 1) || !(count > 0)) && !(flags & 1))) {
            capacity = packed & 0xc0000000;
            if (data) {
                GMemory::Free(data);
            }
            data = 0;
        }
    } else if (size > (packed & 0x3fffffff) || size <= (count >> 1)) {
        FUN_009229C0(size + (size >> 2));
    }

    for (unsigned i = oldSize; i < newSize; ++i) {
        new (data + i) Array;
    }
}
