#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct State { char pad0[0x2c]; unsigned char flags; char pad2d[3]; int unk30[3]; int unk3c; };
struct Obj;
void __fastcall FUN_009471D0(State*);
void __fastcall FUN_009DBC30(State*);
struct ScaleformObject {
 int unk0; char pad4[0x10]; int unk14, unk18; char pad1c[0xc]; int unk28, unk2c, unk30; char pad34; char unk35;
 void FUN_0094C2E0();
 void FUN_00946330(int*, int*);
 void FUN_00946840(int, int, int);
};
struct Obj { char pad0[0x10]; State* state; ScaleformObject object; char pad4c[0x40]; bool unk8c; bool FUN_009DBC80(bool); };
// Clears the active object state and updates its flag.
// FUNCTION: 0x009DBC80
bool Obj::FUN_009DBC80(bool value) {
 if (object.unk28) {
 ScaleformObject* p = &object;
 if (p->unk0) p->FUN_0094C2E0();
 if (unk8c) FUN_009DBC30(state);
 State* st = state;
 if (p->unk28) p->FUN_00946330(st->unk30, &st->unk3c);
 FUN_009471D0(state);
 state->flags &= 0xef;
 p->unk2c = 0;
 p->unk30 = 0;
 p->unk28 = 0;
 p->unk35 = 0;
 _ReadWriteBarrier();
 p->FUN_00946840(p->unk14, p->unk18, 0);
 unk8c = value;
 return true;
 }
 return false;
}





