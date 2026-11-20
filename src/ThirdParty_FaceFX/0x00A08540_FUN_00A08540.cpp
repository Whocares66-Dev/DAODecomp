__forceinline void Initialize(unsigned char* p, int stride, unsigned char count) {
    unsigned char i = 0;
    if (count) do {
        ++i;
        *p = i;
        p += stride;
    } while (i != count);
}
extern void* (__cdecl *DAT_00C3FC58)(unsigned);
struct FxStorage {
    unsigned char* data;
    unsigned size;
    unsigned char unk8, unk9;
    void FUN_00A08540(int stride, unsigned char count);
};
// Allocates a buffer and initializes the first byte of each element.
// FUNCTION: 0x00A08540
void FxStorage::FUN_00A08540(int stride, unsigned char count) {
    size = count * stride;
    data = (unsigned char*)DAT_00C3FC58(size);
    unk8 = 0;
    unk9 = count;
    Initialize(data, stride, count);
}
