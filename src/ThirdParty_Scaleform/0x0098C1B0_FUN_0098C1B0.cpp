class GMemory { public: static void __stdcall Free(void*); };
struct Node;
struct NodeOps { void (__fastcall *addRef)(Node*); void (__fastcall *release)(Node*, int); };
struct Node { int unk0, unk4; NodeOps* ops; };
template<class T> struct GArrayDataBase { T* data; unsigned size, packedCapacity; void FUN_00986B80(unsigned); };
struct Entry { int unk0, unk4, unk8; Node* node; GArrayDataBase<int> array; };
struct Data { Entry** ptr; unsigned size, packedCapacity; void FUN_0098C1B0(unsigned); void FUN_00985E80(unsigned);
    __forceinline void ReserveZero(unsigned requested) {
        unsigned mode = packedCapacity >> 30;
        if (mode) {
            if ((unsigned char)(mode >> 1) & 1) {
                if (requested < (packedCapacity & 0x3fffffff)) return;
            }
            if (mode & 1) return;
        }
        static_cast<volatile unsigned&>(packedCapacity) = packedCapacity & 0xc0000000;
        Entry** p = static_cast<Entry** volatile&>(ptr);
        if (p) GMemory::Free(p);
        ptr = 0;
    }
 };
void __fastcall FUN_00985E80(Data*, void*, unsigned);
// Resizes an array of owned entries, destroying removed entries.
// FUNCTION: 0x0098C1B0
void Data::FUN_0098C1B0(unsigned count) {
    unsigned oldSize = size;
    size = count;
    for (unsigned i = count; i < oldSize; ++i) {
        Entry* p = ptr[i];
        if (p) {
            p->array.FUN_00986B80(0);
            if (p->array.data) GMemory::Free(p->array.data);
            Node* node = p->node;
            if (node) node->ops->release(node, 0);
            GMemory::Free(p);
        }
    }
    unsigned packed = packedCapacity;
    unsigned capacity = packed & 0x3fffffff;
    if (!count) {
        ReserveZero(count);
    } else if (size > capacity || size <= (capacity >> 1)) {
        FUN_00985E80((size >> 2) + size);
    }
    for (unsigned i = oldSize; i < count; ++i) {
        Entry** p = ptr + i;
        if (p) *p = 0;
    }
}

