struct FixedPool {
    void* unk0;
    void FUN_00421070(char* base, unsigned size, unsigned stride, unsigned align, int unused);
};
// Builds a free list in an aligned buffer.
// FUNCTION: 0x00421070
void FixedPool::FUN_00421070(char* base, unsigned size, unsigned stride, unsigned align, int unused) {
    if (align < 1) align = 1;
    if (stride < 4) stride = (align + 3) & ~(align - 1);
    char* p = (char*)(((unsigned)base + align - 1) & ~(align - 1));
    unk0 = p;
    char* end = base + (size / stride - 1) * stride;
    while (p < end) {
        *(char**)p = p + stride;
        p += stride;
    }
    *(char**)p = 0;
}
