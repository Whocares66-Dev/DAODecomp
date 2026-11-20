#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct Ref;
struct RefVtable {
    void (__thiscall *addRef)(Ref*);
    void (__fastcall *release)(Ref*, int);
};
struct Ref { int unk0, unk4; RefVtable* unk8; };
struct State { int pad0[6]; Ref* unk18; int pad1C[3]; unsigned short unk28, unk2A; };
// Assigns a reference and marks the state dirty.
// FUNCTION: 0x00985B10
void __fastcall FUN_00985B10(State* self, void*, Ref* value) {
    if (value) value->unk8->addRef(value);
    if (self->unk18) self->unk18->unk8->release(self->unk18, 0);
    self->unk18 = value; _ReadWriteBarrier();
    self->unk2A |= 0x200;
}

