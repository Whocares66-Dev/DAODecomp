typedef void (*Callback)();
void FUN_00437b80();
void __fastcall FUN_00438090(int*, int, Callback, int);
struct FeslObject;
struct FeslVtable { void* unk0; void* unk4; int (__thiscall *unk8)(FeslObject*); };
struct FeslState { char pad0[0x130]; int unk130; };
struct FeslObject { FeslVtable* vtable; FeslState* unk4; char pad8[0x40]; int unk48; };
// Updates the stored value and registers its callback when it changes.
// FUNCTION: 0x00432400
void __fastcall FUN_00432400(FeslObject* self, int, int value)
{
    if (self->vtable->unk8(self) != 5 && self->unk4 && value != self->unk4->unk130) {
        self->unk4->unk130 = value;
        ((void (__thiscall *)(int*, Callback, int))FUN_00438090)(&self->unk48, FUN_00437b80, value);
    }
}


