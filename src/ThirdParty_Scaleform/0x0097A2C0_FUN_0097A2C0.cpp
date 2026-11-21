#include <math.h>
struct Entry { int unk0, unk4, unk8, unkC; float x, y, right, bottom, dx, dy; };
struct Input { Entry* entries; };
struct Item { unsigned x,y,index; };
struct Row { unsigned first,count; };
struct S {
 char pad0[0x14]; unsigned unk14; char pad18[0x10]; unsigned unk28; char pad2c[8]; Item** unk34; unsigned unk38; unsigned unk3c; char pad40[8]; Row** unk48; char pad4c[4]; unsigned unk50; char pad54[0x10]; unsigned unk64;
 void FUN_0097A0B0(unsigned,unsigned,unsigned);
 void FUN_009E30C0();
};
struct FUN_0097A2C0_Class { char pad0[0x24]; S data; int FUN_0097A2C0(Input*, unsigned, unsigned, int); };
// Packs rectangles and updates their positions.
// FUNCTION: 0x0097A2C0
int FUN_0097A2C0_Class::FUN_0097A2C0(Input* input, unsigned start, unsigned end, int base) {
 S* p = &data; p->unk14=0; p->unk28=0; p->unk3c=0; p->unk50=0; p->unk64=0;
 for(unsigned i=start;i<end;++i) {
  Entry& e=input->entries[i];
  if(e.unk8 == -1) {
   float r=(float)ceil(e.right); float x=e.x; float b=(float)ceil(e.bottom);
   p->FUN_0097A0B0((unsigned)(r-(float)floor(x)),(unsigned)(b-(float)floor(e.y)),i);
  }
 }
 data.FUN_009E30C0();
 for(unsigned i=0;i<data.unk3c;++i) {
  Row& row=data.unk48[i>>4][i&15];
  for(unsigned j=0;j<row.count;++j) {
   unsigned n=row.first+j; Item& item=data.unk34[n>>8][n&255]; Entry& e=input->entries[item.index];
   float r=(float)ceil(e.right), x=e.x, b=(float)ceil(e.bottom), y=e.y;
   e.dx=(float)item.x-e.x; e.dy=(float)item.y-e.y; e.x=(float)item.x; e.y=(float)item.y;
   e.right=(float)(item.x+(unsigned)(r-(float)floor(x)));
   e.bottom=(float)(item.y+(unsigned)(b-(float)floor(y)));
   e.unkC=i+base;
  }
 }
 return data.unk3c+base;
}


