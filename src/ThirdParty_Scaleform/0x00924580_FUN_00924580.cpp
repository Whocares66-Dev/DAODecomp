class GMemory { public: static void __stdcall Free(void*); };
struct Entry { int* ptr; int unk4; };
struct ArrayData { Entry* data; unsigned unk4, unk8; void FUN_00924580(unsigned); void FUN_00933B10(unsigned);
    __forceinline void ReserveZero(unsigned requested) {
        unsigned flags = unk8 >> 30;
        if (flags) {
            if ((unsigned char)(flags >> 1) & 1) {
                if (requested < (unk8 & 0x3fffffff)) return;
            }
            if (flags & 1) return;
        }
        (volatile unsigned&)unk8 = unk8 & 0xc0000000;
        Entry* ptr = (Entry* volatile&)data;
        if (ptr) GMemory::Free(ptr);
        data = 0;
    } };
// Resizes an array and releases removed reference-counted entries.
// FUNCTION: 0x00924580
void ArrayData::FUN_00924580(unsigned count) {
    const unsigned old = unk4;
    unk4 = count;
    for (unsigned i = count; i < old; ++i) {
        Entry* __restrict e = &data[i]; int* p = e->ptr;
        if (p && --*p == 0) GMemory::Free(p);
    }
    unsigned packed = unk8;
    unsigned capacity = packed & 0x3fffffff;
    if (!count) {
        ReserveZero(count);
    } else if (unk4 > capacity || unk4 <= (capacity >> 1)) {
        FUN_00933B10((unk4 >> 2) + unk4);
    }
    for (unsigned i = old; i < count; ++i) {
        Entry* p = &data[i];
        if (p) { p->ptr = 0; p->unk4 = 0; }
    }
}

