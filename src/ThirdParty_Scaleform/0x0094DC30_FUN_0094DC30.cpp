struct ScaleformObject {
    char pad0[0x7f8];
    unsigned flags;
    void* FUN_0094DB90();
    void FUN_0094DC30(unsigned index, float* values, unsigned short type, unsigned char extra);
};
struct ResultRecord { int unk0; float x, y; unsigned short type; unsigned char unkE; unsigned char extra; unsigned char unk10; };

// FUNCTION: 0x0094DC30
void ScaleformObject::FUN_0094DC30(unsigned index, float* values, unsigned short type, unsigned char extra) {
    if (*values != 1.1754943508222875e-38f)
        flags &= ~(1u << index);
    ResultRecord* out = (ResultRecord*)FUN_0094DB90();

    volatile int* first = (volatile int*)out; *first = 0; ((volatile unsigned char*)out)[0x10] = (unsigned char)index;
    out->x = values[0];
    out->y = values[1];
    out->type = type;
    out->extra = extra;
}
