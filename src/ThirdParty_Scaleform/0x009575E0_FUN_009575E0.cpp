typedef unsigned int size_t;
__forceinline void* operator new(size_t, void* p) throw() { return p; }
class GFxStream {
public:
 char pad0[0x15]; unsigned char bit; char pad16[0x12]; int pos, size, offset; unsigned char* buffer;
 bool FUN_00915AF0(); int FUN_00915AD0(); bool FUN_00915C40(int); void FUN_00915D20();
 void FUN_009162E0(float*); void FUN_009163C0(float*); void FUN_009164B0(float*); void FUN_009167F0(float*); void FUN_00916840(float*); char* FUN_009169A0();
 __forceinline unsigned char byte() { bit=0; if(size-pos<1) FUN_00915D20(); return buffer[pos++]; }
 __forceinline unsigned short word() { bit=0; if(size-pos<2) FUN_00915C40(2); int index=pos; unsigned short v=(buffer[index+1]<<8)|buffer[index]; pos=index+2; return v; }
 __forceinline unsigned dword() { bit=0; if(size-pos<4) FUN_00915C40(4); int index=pos; unsigned value=(((buffer[index+3]<<8)|buffer[index+2])<<8)|buffer[index+1]; value=(value<<8)|buffer[index]; pos=index+4; return value; }
};
void FUN_00910540(GFxStream*,const char*,...);
void* FUN_00416D80(unsigned);
namespace GMemory { void* __stdcall Alloc(unsigned); }
class GFxTextFilter { public: int unk0,unk4; struct RefOps { void* unk0; void (__fastcall* release)(GFxTextFilter*,int); } *unk8; int unkC; unsigned char a,b,c,d,e,f,g,h; unsigned short i,j,k,l; unsigned m; GFxTextFilter(); void FUN_0092A5D0(); };
class GFxSwfEvent { public: int a,b; short c; char d,e,f,g; int h; GFxSwfEvent():a(0),b(0),c(0),d(0),e(-1),f(0),g(0),h(0) {} void Read(GFxStream*,unsigned); };
template<class T> class GArrayDataBase { public: T* data; unsigned size; void Resize(unsigned); __forceinline void PushBack(T value) { unsigned n=size+1; Resize(n); data[n-1]=value; } };
struct FilterData { unsigned char type,a,b,c; unsigned short x,y; unsigned z; };
unsigned FUN_009D6AF0(GFxStream*,FilterData*);
class ScaleformObject { public:
 int unk0,unk4; char* unk8; float unkC[8],unk2C[6]; int unk44; float unk48; unsigned unk4C,unk50; unsigned short unk54; char unk56,unk57; GFxTextFilter* unk58; int unk5C; GArrayDataBase<GFxSwfEvent*> unk60;
 void FUN_009575E0(GFxStream*,int,unsigned);
};
// Reads a placement tag and its optional transform, filters, and event actions.
// FUNCTION: 0x009575E0
void ScaleformObject::FUN_009575E0(GFxStream* s,int tag,unsigned version) {
 unk4=tag; bool verbose=s->FUN_00915AF0();
 if(unk4==4) {
  unk50=(unsigned short)s->word(); unk4C=(unsigned short)s->word(); s->FUN_009162E0(unk2C);
  if(verbose) { FUN_00910540(s,"  CharId = %d\n  depth = %d\n  mat = \n",(unsigned short)unk50,unk4C); s->FUN_00916840(unk2C); }
  int end=s->offset-s->size+s->pos;
  if(end<s->FUN_00915AD0()) { s->FUN_009163C0(unkC); if(verbose) { FUN_00910540(s,"  cxform:\n"); s->FUN_009167F0(unkC); } }
 } else if(unk4==0x1a || unk4==0x46) {
  unsigned char flags, move, mat, cx, ratio, name, clip, hasChar;
  flags=s->byte(); unsigned char more=0; hasChar=(flags>>1)&1; move=flags&1;
  if(unk4==0x46) more=s->byte();
  unk4C=s->word(); if(hasChar) unk50=s->word();
  mat=flags&4;
  if(mat) { unk56=1; s->FUN_009162E0(unk2C); }
  cx=flags&8;
  if(cx) { unk57=1; s->FUN_009164B0(unkC); }
  ratio=flags&16;
  if(ratio) unk48=(float)(s->word()/65535.0);
  name=flags&32;
  if(name) unk8=s->FUN_009169A0();
  clip=flags&64;
  if(clip) unk54=s->word();
  if(verbose) {
   FUN_00910540(s,"  depth = %d\n",unk4C);
   if(flags&2) FUN_00910540(s,"  char id = %d\n",(unsigned short)unk50);
   if(mat) { FUN_00910540(s,"  mat:\n"); s->FUN_00916840(unk2C); }
   if(cx) { FUN_00910540(s,"  cxform:\n"); s->FUN_009167F0(unkC); }
   if(ratio) FUN_00910540(s,"  ratio: %f\n",unk48);
   if(name) FUN_00910540(s,"  name = %s\n",unk8?unk8:"<null>");
   if(clip) FUN_00910540(s,"  ClipDepth = %d\n",unk54);
  }
  if(more&1) { struct { FilterData f0,f1,f2,f3; } filters; unsigned n=FUN_009D6AF0(s,&filters.f0); if(n) {
   if(!unk58) { void* p=FUN_00416D80(0x24); GFxTextFilter* replacement=p?new(p) GFxTextFilter:0; if(unk58) unk58->unk8->release(unk58,0); unk58=replacement; }
   for(unsigned i=0;i<n;i++) { FilterData& f=(&filters.f0)[i]; if((f.type&15)==1) { unk58->a=f.a; unk58->b=f.b; unk58->c=f.c; } else if((f.type&15)==0 || (f.type&15)==2) { unk58->d=f.type&0xf0; unk58->e=f.a; unk58->f=f.b; unk58->g=f.c; unk58->h=(unsigned char)(f.z>>24); unk58->i=f.x; unk58->j=f.y; unk58->k=0; unk58->l=0; unk58->m=f.z; unk58->FUN_0092A5D0(); } }
  } }
  if(more&2) { unsigned char blend=s->byte(); if(verbose) FUN_00910540(s,"  blend mode = %d\n",blend); if(blend<1 || blend>14) blend=1; unk44=blend; }
  if(more&4) s->byte();
  if(flags&128) { s->word(); bool wide=version>=6 || unk4==0x46; unsigned all=wide?s->dword():s->word(); if(verbose) FUN_00910540(s,"  actions: flags = 0x%X\n",all);
   for(;;) { s->bit=0; unsigned f=wide?s->dword():s->word(); if(!f) break; void* memory=GMemory::Alloc(0x14); GFxSwfEvent* e=memory?new(memory) GFxSwfEvent:0; e->Read(s,f); unk60.PushBack(e); }
  }
  if(hasChar && move) { unk5C=2; if(verbose) { FUN_00910540(s,"    * (replace)\n"); return; } }
  else if(move) { unk5C=1; if(verbose) { FUN_00910540(s,"    * (move)\n"); return; } }
  else if(hasChar) unk5C=0;
 }
}
