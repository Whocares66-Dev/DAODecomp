struct GFxSprite {
    int pad0[0x8c / 4];
    unsigned short unk8C;
    unsigned short pad8E;
    int pad90[3];
    void* unk9C;
    void FUN_00965590(bool value);
};
void __fastcall FUN_00964E90(GFxSprite* self);

// Updates sprite flags and marks the associated object dirty.
// FUNCTION: 0x00965590
void GFxSprite::FUN_00965590(bool value) {
    if (value) {
        unk8C |= 1;
    } else {
        void* p = unk9C;
        unk8C &= ~1;
        if ((*(bool (__thiscall ***)(void*))p)[0x94 / 4](p)) {
            unk8C |= 8;
            FUN_00964E90(this);
            return;
        }
    }
    unk8C &= ~8;
    FUN_00964E90(this);
}


