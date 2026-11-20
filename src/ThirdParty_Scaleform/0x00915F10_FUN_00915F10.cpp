struct StreamData18 { int pad0[6]; int unk18; int unk1C; int unk20; int unk24; int unk28; int unk2C; int unk30; int unk34; int unk38; };
struct GFxStream {
    virtual void vf0();
    int pad4[3];
    volatile int unk10;
    int pad14;
    int unk18; int unk1C; int unk20; int unk24; int unk28; int unk2C; int unk30; int unk34; int unk38;
    GFxStream(int a, int b, int c, int d);
    void FUN_00915BA0(int a, int b, int c);
};
struct DataCtor { int pad0[6]; int FUN_0090F280(); };
// FUNCTION: 0x00915F10
GFxStream::GFxStream(int a, int b, int c, int d) {
    unk10 = 0;
    ((DataCtor*)((char*)this + 0x18))->FUN_0090F280();
    unk34 = a;
    if (a != 0) unk38 = b; else unk38 = 0;
    FUN_00915BA0(0, c, d);
    unk2C = unk38;
    unk30 = unk38;
}
