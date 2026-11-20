struct Inner { void FUN_00982A50(void* p); };
struct Thing {
    int* ref;
    Inner inner;
    int unk8[3];
    int unk14;
    unsigned char unk18;
    Thing* FUN_0094D3A0(int* p, void* value, unsigned char flag);
};
// FUNCTION: 0x0094D3A0
Thing* Thing::FUN_0094D3A0(int* p, void* value, unsigned char flag) {
    int* q = (int*)*p;
    ref = q;
    ++q[3];
    inner.FUN_00982A50(value);
    unk14 = 0;
    unk18 = flag;
    return this;
}
