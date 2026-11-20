struct Obj {
    int unk00;
    int unk04;
    int unk08[2];
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    unsigned short unk24;
    void FUN_00986B80(int);
    void FUN_00989F00();
};

// Forwards a reset to the embedded object and increments a 16-bit counter.
// FUNCTION: 0x00989F00
void Obj::FUN_00989F00() {
    unk04 = 0;
    ((Obj*)((char*)this + 0x10))->FUN_00986B80(0);
    ++unk24;
}
