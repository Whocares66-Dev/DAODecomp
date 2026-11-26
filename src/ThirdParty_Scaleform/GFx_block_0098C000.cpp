#include "gfx/GMemory.h"
#include <string.h>

struct Obj;
struct Ops {
    void (__fastcall *first)(Obj*);
    void (__fastcall *second)(Obj*, int);
};
struct Obj {
    int unk0, unk4;
    Ops* ops;
    char pad[0x0c];
    Obj* ptr18;
    char pad2[0x0e];
    unsigned short flags;
    __forceinline bool Has() const { unsigned short w = flags; return ((w >> 9) & 1) != 0; }
};
struct Holder {
    char pad[0x24];
    Obj* cur;
    void FUN_0098BFC0(Obj*);
    void Set(Obj* p);
};

struct Ptr {
    Obj* p;
    Ptr(Obj* o) : p(o) {}
    Obj*& ref() { p = 0; return p; }
    ~Ptr() { if (p) p->ops->second(p, 0); }
};

// Sets the held format, releasing the previous one.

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

struct FUN_0098C2F0_this {
    int* data;
    unsigned size;
    void FUN_0098C1B0(unsigned);
    void FUN_0098C2F0(unsigned index, int* value);
};

// From src/ThirdParty_Scaleform/0x0098C0E0_FUN_0098C0E0.cpp
// FUNCTION: 0x0098C0E0
void Holder::Set(Obj* p)
{
    Obj* v = *(p->Has() ? &p->ptr18 : &Ptr(p).ref());
    if (v) {
        FUN_0098BFC0(p);
        return;
    }
    p->ops->first(p);
    if (cur)
        cur->ops->second(cur, 0);
    cur = p;
}

// From src/ThirdParty_Scaleform/0x0098C1B0_FUN_0098C1B0.cpp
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

// From src/ThirdParty_Scaleform/0x0098C2F0_FUN_0098C2F0.cpp
// FUNCTION: 0x0098C2F0
void FUN_0098C2F0_this::FUN_0098C2F0(unsigned index, int* value) {
    FUN_0098C1B0(size + 1);
    if (index < size - 1) {
        int* src = data + index;
        memmove(src + 1, src, (size - index) * 4 - 4);
    }
    int* dst = data + index;
    if (dst != 0) {
        *dst = *value;
        *value = 0;
    }
}
