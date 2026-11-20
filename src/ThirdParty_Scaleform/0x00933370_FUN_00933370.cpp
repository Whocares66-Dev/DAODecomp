struct FUN_00933370_Argument;
struct FUN_00933370_Callbacks {
    void (__fastcall *unk0)(FUN_00933370_Argument*);
    void (__fastcall *unk4)(FUN_00933370_Argument*, int);
};
struct FUN_00933370_Argument { int unk0, unk4; FUN_00933370_Callbacks* unk8; };
struct FUN_00933370_State {
    FUN_00933370_Argument* unk0;
    bool unk4;
    int unk8;
};
// Initializes the state and retains the supplied pointer.
// FUNCTION: 0x00933370
FUN_00933370_State* __fastcall FUN_00933370(FUN_00933370_State* self, int, FUN_00933370_Argument* p, int value) {
    self->unk0 = 0;
    if (p) {
        p->unk8->unk0(p);
        if (self->unk0) self->unk0->unk8->unk4(self->unk0, 0);
    }
    self->unk0 = p;
    self->unk4 = false;
    self->unk8 = value;
    return self;
}
