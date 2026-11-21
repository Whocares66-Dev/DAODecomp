class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

struct Node;
struct NodeOps {
    void (__fastcall *addRef)(Node*);
    void (__fastcall *release)(Node*, int);
};
struct Node {
    int unk0, unk4;
    NodeOps* ops;
};
struct Smart {
    Node* node;
    __forceinline Smart() : node(0) {}
    __forceinline ~Smart() { if (node) node->ops->release(node, 0); }
};
struct Entry {
    int unk0, unk4;
    Smart object;
    __forceinline Entry() : unk0(0), unk4(0), object() {}
    __forceinline ~Entry() {}
};

template<class T> struct GArrayDataBase {
    T* data;
    unsigned size;
    unsigned packedCapacity;

    void FUN_00985F50(unsigned requested);
    void FUN_00986B80(unsigned count);

    __forceinline void ReserveZero(unsigned requested) {
        unsigned mode = packedCapacity >> 30;
        if (mode) {
            if ((unsigned char)(mode >> 1) & 1) {
                if (requested < (packedCapacity & 0x3fffffff)) return;
            }
            if (mode & 1) return;
        }
        static_cast<volatile unsigned&>(packedCapacity) = packedCapacity & 0xc0000000;
        T* ptr = static_cast<T* volatile&>(data);
        if (ptr) GMemory::Free(ptr);
        data = 0;
    }
};

#include <new>
// Resizes the array, releasing removed references and default-constructing new entries.
// FUNCTION: 0x00986B80
template<class T> void GArrayDataBase<T>::FUN_00986B80(unsigned count) {
    unsigned oldSize = size;
    size = count;
    for (unsigned i = count; i < oldSize; ++i) {
        data[i].~T();
    }

    unsigned packed = packedCapacity;
    unsigned capacity = packed & 0x3fffffff;
    if (!count) {
        ReserveZero(count);
    } else if (size > capacity || size <= (capacity >> 1)) {
        FUN_00985F50((size >> 2) + size);
    }

    for (unsigned i = oldSize; i < count; ++i) {
        new (data + i) T;
    }
}
template void GArrayDataBase<Entry>::FUN_00986B80(unsigned);
