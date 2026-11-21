class GMemory { public: static void __stdcall Free(void*); };
struct ArrayData;

struct Element { unsigned unk0; void* unk4; };
struct ArrayData {
    Element* data;
    unsigned count;
    unsigned capacity;
    void FUN_00933B10(volatile unsigned);
    void FUN_0096A4B0(unsigned n);
};
__forceinline void Release(void*& p) { if (p) (*(void (__fastcall **)(void*, unsigned))(*(char**)((char*)p + 8) + 4))(p, 0); }
__forceinline void ClearCapacity(ArrayData* self, unsigned packed) {
    unsigned mode = packed >> 30;
    if (mode) {
        if ((unsigned char)(mode >> 1) & 1) {
            if (0 < (packed & 0x3fffffff)) return;
        }
        if (mode & 1) return;
    }
    self->capacity = packed & 0xc0000000;
    if (self->data) GMemory::Free(self->data);
    self->data = 0;
}
// Resizes the array and releases removed entries.
// FUNCTION: 0x0096A4B0
void ArrayData::FUN_0096A4B0(unsigned n) {
    unsigned old = count; unsigned saved = old;
    count = n;
    for (unsigned i = n; i < old; ++i) {
        Release(data[i].unk4);
    }
    unsigned flags = capacity;
    unsigned cap = flags & 0x3fffffff;
    if (!n) {
        ClearCapacity(this, flags);
    } else if (count > cap || count <= (cap >> 1)) {
        FUN_00933B10((count >> 2) + count);
    }
    for (unsigned j = saved; j < n; ++j) {
        Element* p = data + j;
        if (p) { p->unk4 = 0; p->unk0 = 1; }
    }
}







