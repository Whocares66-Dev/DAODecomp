#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct Data { int a,b,c; char d; void FUN_009DC060(const Data*); };
struct Entry { int pad[3]; unsigned start, length; int pad2; Data data; };
struct Array { Entry* entries; unsigned count; };
struct State { int a,b,c,d,e,f,g,h,i; char j;
 __forceinline State& operator=(const State& s) { a=s.a; b=s.b; c=s.c; d=s.d; e=s.e; f=s.f; g=s.g; h=s.h; i=s.i; j=s.j; return *this; }
};
struct Stub9DBE60 {
 Array* unk0; unsigned unk4, unk8; State unkC;
 bool Check() const;
 void FUN_009DC2F0();
};
// Updates the current state from entries covering the current position.
// FUNCTION: 0x009DC2F0
void Stub9DBE60::FUN_009DC2F0() {
 if (!Check()) {
  State s;
  s.a=-1; s.c=-1;
  unsigned n=unk0->count;
  s.b=0; s.d=0; s.e=0; s.f=0; s.j=false;
  unsigned i=0;
  for (;i<n;++i) {
   Entry* p=&unk0->entries[i];
   unsigned length=p->length;
   unsigned position=unk4;
   if (length > 0 && position >= p->start && position < p->start+length)
    ((Data*)&s.g)->FUN_009DC060(&p->data);
  }
  unkC=s;
  unkC.e=1;
 } else {
  unkC.j=0; unkC.e=0;
 }
 unkC.d=unk4; unkC.f=0;
}
