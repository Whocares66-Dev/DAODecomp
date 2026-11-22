#include "GFxTextDocView.h"  // verified class header (tools/adopt.py)
struct ScaleformUnknown { int FUN_009884B0(); };
// Methods recovered in other translation units but absent from the shared header.
struct DocViewMethods : GFxTextDocView {
 void FUN_009915A0(int);
 void FUN_00994170(unsigned, unsigned);
};
struct Entry { int unk0; unsigned short unk4; };
struct ScaleformObject {
 char pad0[0x10]; GFxTextDocView* unk10; char pad14[12]; unsigned unk20; char pad24[0x18]; volatile unsigned short unk3C; char pad3e[10]; volatile float unk48; char pad4c[0x18]; unsigned short unk64;
 void FUN_00998740(bool,bool);
 Entry* FUN_00999430(unsigned,unsigned*);
 void FUN_009995F0(unsigned,int,int);
 void FUN_00999880(unsigned,bool);
};
// Updates the position and synchronizes the selection.
// FUNCTION: 0x00999880
void ScaleformObject::FUN_00999880(unsigned pos, bool select) {
 unsigned value = pos;
 if (value != -1) {
  unsigned max = ((ScaleformUnknown*)unk10->p10.p)->FUN_009884B0();
  if (value > max) value = max;
  FUN_00998740(true,false);
  if (unk10->p20) {
   Entry* e = FUN_00999430(value,&pos);
   if (e && (e->unk4 & 0xf000) != 0x1000 && pos != value) {
    if (value >= unk20) value = pos + (e->unk4 >> 12);
    else value = pos;
   }
  }
 }
 unk20 = value;
 --unk3C;
 unk48 = -1.0f;
 if (unk20 != -1) {
  FUN_009995F0(unk20,1, ((unsigned char*)&unk64)[1] & ~0xfe);
  static_cast<DocViewMethods*>(unk10)->FUN_009915A0(unk20);
 }
 unsigned short flags = unk64;
 unsigned char f1 = flags >> 1;
 unsigned char f6 = flags >> 6;
 unsigned char f5 = flags >> 5;
 if (f1 & 1) {
  if (select) {
  if (!(f6 & 1) && !(f5 & 1)) {
   if (((unsigned*)unk10->pad24)[0] != unk20 || ((unsigned*)unk10->pad24)[1] != unk20) static_cast<DocViewMethods*>(unk10)->FUN_00994170(unk20,unk20);
  } else if (((unsigned*)unk10->pad24)[1] != unk20) static_cast<DocViewMethods*>(unk10)->FUN_00994170(((unsigned*)unk10->pad24)[0],unk20);
  } else static_cast<DocViewMethods*>(unk10)->FUN_00994170(unk20,unk20);
 }
}





