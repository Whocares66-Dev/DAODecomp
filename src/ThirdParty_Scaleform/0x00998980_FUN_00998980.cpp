// Clears bits 5 and 6 of a 16-bit flags word at +0x64, after two calls on the object at +0x10.

// Stand-in for the object at +0x10 (its class is not known yet).
struct Unk10
{
    void FUN_00994250(int arg);
    void FUN_00994200(int arg);
};

struct Owner
{
    char pad0[0x10];
    Unk10* unk10;
    char pad14[0x48];
    int unk5C;
    int unk60;
    unsigned short unk64;
};

// FUNCTION: 0x00998980
void __fastcall FUN_00998980(Owner* self)
{
    self->unk10->FUN_00994250(self->unk60);
    self->unk10->FUN_00994200(self->unk5C);
    self->unk64 &= 0xff9f;
}
