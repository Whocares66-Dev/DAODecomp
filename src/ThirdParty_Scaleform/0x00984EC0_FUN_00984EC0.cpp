typedef struct {
    char pad0[0x10];
    void* unk10;
    short unk14, unk16, unk18, unk1A, unk1C;
    char pad1E[2];
    int unk20, unk24;
    char unk28, pad29;
    short unk2A;
    char FUN_009A0340(void*);
    int FUN_00984EC0(void*);
} Fields;
// Compares the fields and associated value of two objects.
// FUNCTION: 0x00984EC0
int Fields::FUN_00984EC0(void* other) {
    Fields* b = (Fields*)other;
    if (unk2A == b->unk2A && unk14 == b->unk14 &&
        unk16 == b->unk16 && unk18 == b->unk18 &&
        unk1A == b->unk1A && unk1C == b->unk1C &&
        FUN_009A0340(b->unk10) && unk20 == b->unk20 &&
        unk28 == b->unk28 && unk24 == b->unk24)
        return 1;
    return 0;
}


