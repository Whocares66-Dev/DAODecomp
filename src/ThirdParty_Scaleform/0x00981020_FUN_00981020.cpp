#include <intrin.h>
struct Ref;
struct RefOps { void (__fastcall *add)(Ref*); void (__fastcall *release)(Ref*, int); };
struct Ref { int unk0, unk4; RefOps* unk8; };
struct State { char pad0[0x14]; Ref* unk14; char pad18[0x18]; Ref* unk30; Ref* unk34; };
// Promotes the pending reference and updates the current reference.
// FUNCTION: 0x00981020
void __fastcall FUN_00981020(State* p) {
 if (p->unk34) { _ReadWriteBarrier();
  if (p->unk34) p->unk34->unk8->add(p->unk34);
  if (p->unk30) p->unk30->unk8->release(p->unk30, 0);
  p->unk30 = p->unk34; _ReadWriteBarrier();
  if (p->unk34) p->unk34->unk8->release(p->unk34, 0);
  p->unk34 = 0; _ReadWriteBarrier();
  if (p->unk30) p->unk30->unk8->add(p->unk30);
  if (p->unk14) p->unk14->unk8->release(p->unk14, 0);
  p->unk14 = p->unk30;
 }
}

