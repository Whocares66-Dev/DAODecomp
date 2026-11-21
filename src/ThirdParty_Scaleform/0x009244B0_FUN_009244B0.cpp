#include <new>

class GMemory {
public:
    static void __stdcall Free(void*);
};

struct RefObject;
struct RefVTable {
    void* unk0;
    void (__fastcall *release)(RefObject*, int);
};
struct RefObject {
    char pad0[8];
    RefVTable* unk8;
};
struct Reference {
    RefObject* p;
    __forceinline Reference() : p(0) {}
    __forceinline ~Reference() {
        if (p) p->unk8->release(p, 0);
    }
};
struct Element {
    int pad0[10];
    Reference unk28;
    int unk2C;
};
struct ArrayData {
    Element* data;
    unsigned size;
    unsigned capacity;

    void FUN_00922B30(unsigned);
    void FUN_009244B0(unsigned);

    __forceinline void ReserveZero(unsigned requested) {
        unsigned flags = capacity >> 30;
        if (flags) {
            if ((unsigned char)(flags >> 1) & 1) {
                if (requested < (capacity & 0x3fffffff)) return;
            }
            if (flags & 1) return;
        }
        static_cast<volatile unsigned&>(capacity) = capacity & 0xc0000000;
        Element* ptr = static_cast<Element* volatile&>(data);
        if (ptr) GMemory::Free(ptr);
        data = 0;
    }
};

// Resizes the array, releasing discarded references and clearing references in new entries.
// FUNCTION: 0x009244B0
void ArrayData::FUN_009244B0(unsigned count) {
    unsigned old = size;
    size = count;
    for (unsigned i = count; i < old; ++i) {
        data[i].~Element();
    }

    unsigned packed = capacity;
    unsigned cap = packed & 0x3fffffff;
    if (!count) {
        ReserveZero(count);
    } else if (size > cap || size <= (cap >> 1)) {
        FUN_00922B30((size >> 2) + size);
    }

    for (unsigned i = old; i < count; ++i) {
        new (data + i) Element;
    }
}
