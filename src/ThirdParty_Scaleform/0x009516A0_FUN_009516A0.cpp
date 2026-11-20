#include <intrin.h>
struct Vec { float x, y; };
struct Input { int unk0; float unk4, unk8; unsigned short unkC; unsigned char unkE; signed char unkF; };
struct Context {
 char pad0[0x18]; unsigned unk18, unk1C; float unk20, unk24; int unk28; unsigned char unk2C;
 void FUN_009516A0(Input* p);
};
// Updates flags and coordinates from the supplied record.
// FUNCTION: 0x009516A0
void Context::FUN_009516A0(Input* p) {
 unk2C |= 0x10;
 unsigned old = unk18;
 unsigned char flags = *(volatile unsigned char*)&unk2C;
 unk1C = old;
 unsigned short mask = p->unkC;
 if (mask) {
  if (!(p->unkF & 0x40) && (p->unkF & 0x80) != 0 && ( _ReadWriteBarrier(), p->unkC))
   unk18 = old & ~unsigned(mask);
  else unk18 = old | mask;
 }
 if ((int)p->unk4 == (int)unk20 && (int)p->unk8 == (int)unk24) flags &= ~8;
 else flags |= 8;
 unk2C = flags;
 volatile Vec v; v.x = p->unk4; v.y = p->unk8;
 unk20 = v.x; unk24 = v.y;
}




