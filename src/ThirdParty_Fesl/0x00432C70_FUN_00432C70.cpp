void FUN_00431FD0();

struct FeslCallTarget {
    void FUN_00437E20(void (*cb)(), int a, int b);
};

struct FeslHolder7C {
    int unk0;
    int unk4;
};

struct FeslMid {
    char pad0[0x30];
    char sub30[0x40];
    FeslCallTarget* unk70;
    char pad74[0x8];
    FeslHolder7C* unk7c;
};

struct FeslUnknown_00432C70 {
    int pad0;
    FeslMid* mid;
    int pad8;
    int padC;
    int unk10;

    void FUN_00432C70();
};

// Forwards FUN_00431FD0, mid->unk7c->unk4, and unk10 to the handler at mid->unk70 (or mid->sub30).
// FUNCTION: 0x00432C70
void FeslUnknown_00432C70::FUN_00432C70()
{
    FeslMid* m = mid;
    int a = m->unk7c->unk4;
    (m->unk70 ? m->unk70 : (FeslCallTarget*)m->sub30)->FUN_00437E20(FUN_00431FD0, a, unk10);
}
