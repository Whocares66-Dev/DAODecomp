struct Obj {
    int pad0[5];
    int unk14;
    int unk18;
    int unk1C;
    unsigned char unk20;
    void FUN_0095D190(float, float, int, int, int);
};

// Clears fields and initializes the object with zero arguments.
// FUNCTION: 0x0095D1F0
Obj* __fastcall FUN_0095D1F0(Obj* self) {
    int* p = &self->unk14;
    for (int i=0; i<3; ++i) p[i]=0;
    self->unk20=0;
    self->FUN_0095D190(0.0f, 0.0f, 0, 0, 0);
    return self;
}


