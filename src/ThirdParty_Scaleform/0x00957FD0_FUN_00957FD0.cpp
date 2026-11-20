struct Obj {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    Obj(int value);
    int FUN_00956830();
};

struct GFxUnkOwner {
    char pad0[4];
    void* unk4;
    void* unk8;
    void FUN_00956810();
};

// Repeatedly processes the temporary Obj, then releases its owner state.
// FUNCTION: 0x00957FD0
void __fastcall FUN_00957FD0(void* value)
{
    Obj obj((int)value);
    while (obj.FUN_00956830() != 0) {
    }
    ((GFxUnkOwner*)&obj)->FUN_00956810();
}
