__forceinline bool Flag(long f, unsigned b) { union { long value; unsigned bits; } u; u.value=f; return ((u.bits >> b) & 1) != 0; }
class GMemory { public: static void __stdcall Free(void*); };
struct Entry { virtual void Release(int); };
struct Array { Entry** data; unsigned size; unsigned capacity; };
struct FUN_0091E970_context {
    char pad[0x2ec];
    Array a, b, c;
    void FUN_0091E970();
};
// Releases entries and clears three arrays.
// FUNCTION: 0x0091E970
void FUN_0091E970_context::FUN_0091E970() {
    unsigned i;
    for (i=0; i<b.size; ++i) b.data[i]->Release(0);
    for (i=0; i<a.size; ++i) a.data[i]->Release(0);
    for (i=0; i<c.size; ++i) c.data[i]->Release(0);
    b.size=0;
    if (!(b.capacity >> 30) || ((!Flag(b.capacity >> 30, 1) || (b.capacity & 0x3fffffff) <= 0u) && !((b.capacity >> 30) & 1))) {
        b.capacity &= 0xc0000000;
        if (b.data) GMemory::Free(b.data);
        b.data=0;
    }
    a.size=0;
    if (!(a.capacity >> 30) || ((!Flag(a.capacity >> 30, 1) || (a.capacity & 0x3fffffff) <= 0u) && !((a.capacity >> 30) & 1))) {
        a.capacity &= 0xc0000000;
        if (a.data) GMemory::Free(a.data);
        a.data=0;
    }
    c.size=0;
    if (!(c.capacity >> 30) || ((!Flag(c.capacity >> 30, 1) || (c.capacity & 0x3fffffff) <= 0u) && !((c.capacity >> 30) & 1))) {
        c.capacity &= 0xc0000000;
        if (c.data) GMemory::Free(c.data);
        c.data=0;
    }
}

