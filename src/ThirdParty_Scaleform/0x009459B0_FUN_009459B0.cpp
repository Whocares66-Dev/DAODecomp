typedef struct {
    char pad0[0x20];
    unsigned char unk20;
    char pad21[0xb];
    int unk2C, unk30;
    char pad34[0x20];
    int unk54, unk58, unk5C, unk60, unk64, unk68;
    void FUN_00944C90();
} Data;
typedef struct {
    Data* unk0;
    int unk4;
    void FUN_009459B0(int* out);
} Context;
// Reads coordinate values and advances the underlying stream.
// FUNCTION: 0x009459B0
void Context::FUN_009459B0(int* out) {
    int* p = out;
    switch (unk0->unk20) {
    case 0x84:
        *p++ = unk0->unk64;
        *p++ = unk0->unk68;
        unk0->unk2C += unk0->unk64;
        unk0->unk30 += unk0->unk68;
        break;
    case 0x85:
        *p++ = unk0->unk5C;
        *p++ = unk0->unk60;
        *p++ = unk0->unk54;
        *p++ = unk0->unk58;
        unk0->unk2C += unk0->unk5C + unk0->unk54;
        unk0->unk30 += unk0->unk60 + unk0->unk58;
        break;
    }
    out[4] = p - out;
    ++unk4;
    unk0->FUN_00944C90();
}
