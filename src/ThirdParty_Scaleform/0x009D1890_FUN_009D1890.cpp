namespace GMemory { void __stdcall Free(void*); }
void __fastcall FUN_00922A50(unsigned*, void*, unsigned);
#include <intrin.h>
__forceinline void ReserveZero(unsigned* self) {
    unsigned flags = self[2] >> 30;
    if (flags) {
        if ((unsigned char)(self[2] >> 31) & 1) { if (0 < (self[2] & 0x3fffffff)) return; }
        if (flags & 1) return;
    }
    self[2] &= 0xc0000000;
    _ReadWriteBarrier();
    if (self[0]) GMemory::Free((void*)self[0]);
    self[0] = 0;
}
// Resizes the array and zero-initializes newly added elements.
// FUNCTION: 0x009D1890
void __fastcall FUN_009D1890(unsigned* self, void*, unsigned count)
{
    unsigned flags = self[2];
    unsigned old = self[1];
    unsigned capacity = flags & 0x3fffffff;
    self[1] = count;
    if (!count) {
        ReserveZero(self);
    } else if (count > capacity || count <= capacity / 2) {
        ((void (__thiscall*)(unsigned*, unsigned))FUN_00922A50)(self, count + (count >> 2));
    }
    for (unsigned i = old; i < count; ++i) {
        unsigned* p = (unsigned*)(self[0] + i * 20);
        if (p) { p[3] = 0; p[2] = 0; p[1] = 0; p[0] = 0; }
    }
}
