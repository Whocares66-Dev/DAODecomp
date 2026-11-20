#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void* __stdcall Realloc(void*, unsigned); }
template<class T> struct GArrayDataBase { T* Data; unsigned Size; union { unsigned Capacity; struct { unsigned low:30; unsigned flags:2; }; }; void Resize(unsigned); };
__forceinline void reserve(GArrayDataBase<void*>* a) {
    unsigned cap = a->Capacity;
    unsigned flags = a->flags;
    if (flags == 0 || ((unsigned char)(flags >> 1) & 1) == 0 || (cap & 0x3fffffff) <= 15) {
        a->Capacity = (cap & 0xc000000f) | 15;
        if (a->Data) a->Data = (void**)GMemory::Realloc(a->Data, 0x3c);
        else { a->Data = (void**)GMemory::Alloc(0x3c); memset(a->Data, 0, 0x3c); flags = a->flags; }
    }
}
// Initializes a pointer array and allocates its first block.
// FUNCTION: 0x0096B4F0
unsigned* __fastcall FUN_0096B4F0(unsigned* p) {
    GArrayDataBase<void*>* a = (GArrayDataBase<void*>*)(p + 4);
    a->Data = 0; a->Size = 0; a->Capacity = 0; p[7] = 0;
    unsigned* block = (unsigned*)GMemory::Alloc(0x84);
    reserve(a);
    unsigned size = a->Size + 1;
    a->Resize(size);
    a->Data[size - 1] = block;
    p[1] = (unsigned)block; p[2] = (unsigned)(block + 32); p[0] = (unsigned)block; p[3] = (unsigned)block;
    if (block) *block = 0;
    return p;
}






