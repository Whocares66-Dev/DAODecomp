#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
class GMemory {
public:
    static void __stdcall Free(void*);
};

struct Entry {
    const unsigned char* name;
    unsigned start;
    unsigned unk8;
};

template<class T> struct GArrayDataBase {
    T* data;
    unsigned size;
    unsigned packedCapacity;
    __forceinline void ReserveZero(unsigned requested) {
        unsigned mode = packedCapacity >> 30;
        if (mode) {
            if ((unsigned char)(mode >> 1) & 1)
                if (requested < (packedCapacity & 0x3fffffff)) return;
            if (mode & 1) return;
        }
        (volatile unsigned&)packedCapacity = packedCapacity & 0xc0000000;
        T* ptr = (T* volatile&)data;
        if (ptr) GMemory::Free(ptr);
        data = 0;
    }
    void FUN_00985F50(unsigned);
    void FUN_00934B50(unsigned);
};
// Resizes a 12-byte element array and initializes new elements.
// FUNCTION: 0x00934B50
template<class T> void GArrayDataBase<T>::FUN_00934B50(unsigned count) {
    unsigned flags = packedCapacity;
    unsigned old = size;
    unsigned capacity = flags & 0x3fffffff;
    size = count;
    if (count == 0) {
        ReserveZero(count);
    } else if (count > capacity || count <= (capacity >>= 1)) {
        FUN_00985F50( count + (count >> 2));
    }
    _ReadWriteBarrier();
    for (unsigned i = old; i < count; ++i) {
        T* element = data + i;
        if (element) element->unk8 = 0;
    }
}
template void GArrayDataBase<Entry>::FUN_00934B50(unsigned);
