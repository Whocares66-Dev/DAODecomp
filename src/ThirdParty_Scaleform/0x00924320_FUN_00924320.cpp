#include <new>

class GMemory {
public:
    static void __stdcall Free(void*);
};

struct Value {
    unsigned char type;
    char pad[15];
    void FUN_00983360();
    __forceinline Value() : type(0) {}
    __forceinline ~Value() {
        if (type >= 5) FUN_00983360();
    }
};

struct GFxArrayData {
    Value* data;
    unsigned size;
    unsigned capacity;
    void FUN_009229C0(unsigned);
    void FUN_00924320(unsigned);
    __forceinline void ReserveZero(unsigned requested) {
        unsigned flags = capacity >> 30;
        if (flags) {
            if ((unsigned char)(flags >> 1) & 1) {
                if (requested < (capacity & 0x3fffffff)) return;
            }
            if (flags & 1) return;
        }
        (volatile unsigned&)capacity = capacity & 0xc0000000;
        Value* ptr = (Value* volatile&)data;
        if (ptr) GMemory::Free(ptr);
        data = 0;
    }
};

// Resizes the array, releasing discarded values and default-constructing new ones.
// FUNCTION: 0x00924320
void GFxArrayData::FUN_00924320(unsigned n) {
    unsigned old = size;
    size = n;
    for (unsigned i = n; i < old; ++i) {
        data[i].~Value();
    }
    unsigned cap = capacity & 0x3fffffff;
    if (!n) {
        ReserveZero(n);
    } else if (size > cap || size <= (cap >> 1)) {
        FUN_009229C0(size + (size >> 2));
    }
    for (unsigned i = old; i < n; ++i) {
        new (data + i) Value;
    }
}
