#include <windows.h>
struct Ref { int unk0; int unk4; LONG unk8; };
struct Source { Ref* unk0; Ref* unk4; float unk8; int unkC; };
struct Dest { int unk0; Ref* unk4; Ref* unk8; float unkC; int unk10; };
// Copies two reference-counted pointers and associated values.
// FUNCTION: 0x0090DB70
Dest* __fastcall FUN_0090DB70(Dest* self, void*, Source* source, int value) {
    self->unk0 = value;
    self->unk4 = source->unk0;
    InterlockedExchangeAdd(&self->unk4->unk8, 1);
    self->unk8 = source->unk4;
    InterlockedExchangeAdd(&self->unk8->unk8, 1);
    self->unkC = source->unk8;
    self->unk10 = source->unkC;
    return self;
}
