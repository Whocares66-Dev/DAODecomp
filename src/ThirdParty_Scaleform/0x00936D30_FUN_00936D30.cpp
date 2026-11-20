#include <intrin.h>
#include <string.h>
struct GMemory { static void __stdcall Free(void*); };
struct GRefSlotArray {
    char* slots;
    int count;
    void FUN_00924580(int);
    void FUN_00936D30(int index);
};
// Removes a refcounted entry and shifts the later 8-byte slots down.
// FUNCTION: 0x00936D30
void GRefSlotArray::FUN_00936D30(int index) {
    if (count == 1) { FUN_00924580(0); return; }
    int off = index * 8;
    int** slot = (int**)(slots + off);
    _ReadWriteBarrier();
    int* ptr = *slot;
    if (ptr && --*ptr == 0) GMemory::Free(ptr);
    void* dst = slots + off;
    memmove(dst, (char*)dst + 8, (count - index) * 8 - 8);
    --count;
}

