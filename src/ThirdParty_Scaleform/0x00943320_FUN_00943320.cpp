#include <new>

class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

struct Item {
    int id;
    float value;

    Item() : id(-1), value(0.0f) {}
};

struct ArrayData {
    Item* data;
    unsigned size;
    unsigned capacity;

    void __fastcall FUN_00943320(void* unused, unsigned n);
};

void __fastcall FUN_00933B10(ArrayData*, void*, volatile unsigned);

// Resizes an array and constructs each newly added element in place.
// FUNCTION: 0x00943320
void __fastcall ArrayData::FUN_00943320(void* unused, unsigned n) {
    unsigned packed = capacity;
    unsigned old = size;
    unsigned count = packed & 0x3fffffff;
    size = n;
    if (n == 0) {
        unsigned flags = packed >> 30;
        if (!flags || ((!((unsigned char)(packed >> 31) & 1) || count <= n) && !(flags & 1))) {
            capacity &= 0xc0000000;
            if (data) GMemory::Free(data);
            data = 0;
        }
    } else if (size > (packed & 0x3fffffff) || size <= (count >>= 1)) {
        FUN_00933B10(this, unused, (size >> 2) + size);
    }
    for (unsigned i = old; i < n; ++i) {
        new (data + i) Item;
    }
}
