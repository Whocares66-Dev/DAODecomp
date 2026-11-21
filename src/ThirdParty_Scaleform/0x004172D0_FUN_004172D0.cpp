#include <new>

class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

struct Handler {
    void (__cdecl *function)(void*);
    void* context;

    Handler() : function(0), context(0) {}
};

struct ArrayData {
    Handler* data;
    unsigned size;
    unsigned capacity;

    void FUN_004172D0(unsigned newSize);
    void FUN_00933B10(unsigned requestedCapacity);

    __forceinline void ClearCapacity() {
        unsigned flags = capacity >> 30;
        if (flags) {
            bool fixedCapacity = ((capacity >> 31) & 1) != 0;
            if (fixedCapacity && (capacity & 0x3fffffff) > 0) return;
            if (flags & 1) return;
        }

        static_cast<volatile unsigned&>(capacity) = capacity & 0xc0000000;
        Handler* buffer = static_cast<Handler* volatile&>(data);
        if (buffer) GMemory::Free(buffer);
        data = 0;
    }
};

// Resizes the array and clears the callback and context of each newly added handler.
// FUNCTION: 0x004172D0
void ArrayData::FUN_004172D0(unsigned newSize) {
    unsigned oldSize = size;
    unsigned oldCapacity = capacity & 0x3fffffff;
    size = newSize;

    if (!newSize) {
        ClearCapacity();
    } else if (newSize > oldCapacity || newSize <= (oldCapacity >> 1)) {
        FUN_00933B10(newSize + (newSize >> 2));
    }

    for (unsigned i = oldSize; i < newSize; ++i) {
        new (data + i) Handler;
    }
}
