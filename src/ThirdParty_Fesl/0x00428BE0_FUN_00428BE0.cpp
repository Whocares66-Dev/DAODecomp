struct Obj {
    void Init();
    int pad0[6];
    int tag;
    int pad1[1];
    int unk20;
    int pad2[1];
    int unk28;
};

// FUNCTION: 0x00428BE0
void __stdcall FUN_00428BE0(Obj* p, int a, int c) {
    p->Init();
    p->tag = 0x47444154;
    p->unk28 = 3;
    p->unk20 = -0x70;
}
