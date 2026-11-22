namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct Point { float x,y; };
struct Entry { char pad[4]; float y; char pad8[0x24]; unsigned flags; };
struct List { unsigned count, capacity; Entry** data; };
struct FUN_009DD370_Object { unsigned count, capacity; int* data; void Resize(unsigned, int); };
class ScaleformObject {
public:
 char pad0[4]; char unk4; char pad5[3]; char unk8; char pad9[0x33]; Point** points; char pad40[0x2c]; unsigned n6c; char pad70[0x10]; unsigned n80, unk84; Entry** sorted; unsigned n8c; char pad90[8]; unsigned** indices; char pad9c[4];
 List a,b,c; FUN_009DD370_Object d; unsigned unkd0; char padd4[0x10]; FUN_009DD370_Object e; unsigned unkf0, unkf4; char padf8[0x24]; unsigned n11c; char pad120[8]; Point** out; char pad12c[4]; float y130,y134; List f,g; unsigned unk150; char pad154[0x10]; unsigned unk164;
 void FUN_009E59A0(unsigned, char); void FUN_009E5AB0(); void FUN_009E8050(); int FUN_009E64E0(float,float,unsigned,unsigned); void FUN_009E3DF0(List*); void FUN_009EA0E0(List*,float); void FUN_009EA910(float,float,int); void FUN_009EAC40();
};
// Processes sorted coordinate intervals and their active edges.
// FUNCTION: 0x009EAC40
void ScaleformObject::FUN_009EAC40() {

 unsigned start=0;
 if (n8c) {
  e.Resize(unkf4+1,32); FUN_009E59A0(unkf4+1,1);
  y134=y130=-1.0000000150474662e+30f;
  if (unk4) FUN_009E5AB0();
  FUN_009E8050();
  unsigned i=0;
  unsigned n=n6c; a.count=0; if(n>a.capacity) { if(a.data) GMemory::Free(a.data); a.capacity=n+32; a.data=a.capacity?(Entry**)GMemory::Alloc(a.capacity*4):0; }
  n=n6c; b.count=0; if(n>b.capacity) { if(b.data) GMemory::Free(b.data); b.capacity=n+32; b.data=b.capacity?(Entry**)GMemory::Alloc(b.capacity*4):0; }
  n=n6c; c.count=0; if(n>c.capacity) { if(c.data) GMemory::Free(c.data); c.capacity=n+32; c.data=c.capacity?(Entry**)GMemory::Alloc(c.capacity*4):0; }
  d.Resize(n6c,32);
  n=n6c; f.count=0; if(n>f.capacity) { if(f.data) GMemory::Free(f.data); f.capacity=n+32; f.data=f.capacity?(Entry**)GMemory::Alloc(f.capacity*12):0; }
  n=n6c; g.count=0; if(n>g.capacity) { if(g.data) GMemory::Free(g.data); g.capacity=n+32; g.data=g.capacity?(Entry**)GMemory::Alloc(g.capacity*12):0; }
  unk164=unk150=0;
  unsigned idx=indices[0][0]; float next=points[idx>>10][idx&1023].y; float y=next;
  for(;i<n8c;) {
   ++i;
   if(i<n8c) { idx=indices[i>>10][i&1023]; next=points[idx>>10][idx&1023].y; }
   unsigned old=start;
   while(start<n80 && sorted[start]->y <= y) ++start;
   int flags=FUN_009E64E0(y,next,old,start-old);
   if(unkd0) FUN_009EA910(y,next,flags); else { if(flags) FUN_009E3DF0(&a); FUN_009EA0E0(&a,y); }
   if(flags&2) { unsigned k=0; for(unsigned j=0;j<a.count;++j) { Entry* p=a.data[j]; if(!(p->flags&2)) a.data[k++]=p; } if(k<a.count) a.count=k; }
   y=next;
  }
  if(unk8) for(unsigned j=0;j<n11c;++j) { Point* p=&out[j>>10][j&1023]; float t=p->y; p->y=-p->x; p->x=t; }
 }
}


