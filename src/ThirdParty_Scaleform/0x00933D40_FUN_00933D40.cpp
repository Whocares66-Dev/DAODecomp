struct RefCounted { int pad0; int unk4; int unk8; int refs; };
struct FUN_00980E00_T { void FUN_00980E00(const void* src, int zero); };
struct FUN_00933D40_T {
    int unk0;
    RefCounted* unk4;
    int unk8;
    FUN_00933D40_T* FUN_00933D40(const int* src);
};
// Forwards a referenced payload into the embedded object at +8.
// FUNCTION: 0x00933D40
FUN_00933D40_T* FUN_00933D40_T::FUN_00933D40(const int* src) {
    unk0 = src[0];
    unk4 = (RefCounted*)src[1];
    ++unk4->refs;
    ((FUN_00980E00_T*)&unk8)->FUN_00980E00(src + 2, 0);
    return this;
}
