#include "GFxTextFilter.h"  // verified class header (tools/adopt.py)
#include "GFxStream.h"  // verified class header (tools/adopt.py)
typedef unsigned int size_t;
__forceinline void* operator new(size_t, void* p) throw() { return p; }
// Stream operations not yet present in the consolidated header.
void FUN_00915AF0(); void FUN_00915AD0(); void FUN_00915C40(); void FUN_00915D20();
void FUN_009162E0(); void FUN_009163C0(); void FUN_009164B0(); void FUN_009167F0(); void FUN_00916840(); void FUN_009169A0();
__forceinline unsigned char& StreamBit(GFxStream* s) { return ((unsigned char*)&s->unk14)[1]; }
__forceinline unsigned char StreamByte(GFxStream* s) { StreamBit(s)=0; if(s->unk2C-s->unk28<1) ((void (__thiscall *)(GFxStream*))FUN_00915D20)(s); return ((unsigned char*)s->unk34)[s->unk28++]; }
__forceinline unsigned short StreamWord(GFxStream* s) { StreamBit(s)=0; if(s->unk2C-s->unk28<2) ((bool (__thiscall *)(GFxStream*,int))FUN_00915C40)(s,2); int index=s->unk28; unsigned short v=(((unsigned char*)s->unk34)[index+1]<<8)|((unsigned char*)s->unk34)[index]; s->unk28=index+2; return v; }
__forceinline unsigned StreamDword(GFxStream* s) { StreamBit(s)=0; if(s->unk2C-s->unk28<4) ((bool (__thiscall *)(GFxStream*,int))FUN_00915C40)(s,4); int index=s->unk28; unsigned value=(((((unsigned char*)s->unk34)[index+3]<<8)|((unsigned char*)s->unk34)[index+2])<<8)|((unsigned char*)s->unk34)[index+1]; value=(value<<8)|((unsigned char*)s->unk34)[index]; s->unk28=index+4; return value; }
void FUN_00910540(GFxStream*,const char*,...);
void* FUN_00416D80(unsigned);
namespace GMemory { void* __stdcall Alloc(unsigned); }
void FUN_0092A5D0();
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
 unk4=tag; bool verbose=((bool (__thiscall *)(GFxStream*))FUN_00915AF0)(s);
 if(unk4==4) {
  unk50=(unsigned short)StreamWord(s); unk4C=(unsigned short)StreamWord(s); ((void (__thiscall *)(GFxStream*,float*))FUN_009162E0)(s,unk2C);
  if(verbose) { FUN_00910540(s,"  CharId = %d\n  depth = %d\n  mat = \n",(unsigned short)unk50,unk4C); ((void (__thiscall *)(GFxStream*,float*))FUN_00916840)(s,unk2C); }
  int end=s->unk30-s->unk2C+s->unk28;
  if(end<((int (__thiscall *)(GFxStream*))FUN_00915AD0)(s)) { ((void (__thiscall *)(GFxStream*,float*))FUN_009163C0)(s,unkC); if(verbose) { FUN_00910540(s,"  cxform:\n"); ((void (__thiscall *)(GFxStream*,float*))FUN_009167F0)(s,unkC); } }
 } else if(unk4==0x1a || unk4==0x46) {
  unsigned char flags, move, mat, cx, ratio, name, clip, hasChar;
  flags=StreamByte(s); unsigned char more=0; hasChar=(flags>>1)&1; move=flags&1;
  if(unk4==0x46) more=StreamByte(s);
  unk4C=StreamWord(s); if(hasChar) unk50=StreamWord(s);
  mat=flags&4;
  if(mat) { unk56=1; ((void (__thiscall *)(GFxStream*,float*))FUN_009162E0)(s,unk2C); }
  cx=flags&8;
  if(cx) { unk57=1; ((void (__thiscall *)(GFxStream*,float*))FUN_009164B0)(s,unkC); }
  ratio=flags&16;
  if(ratio) unk48=(float)(StreamWord(s)/65535.0);
  name=flags&32;
  if(name) unk8=((char* (__thiscall *)(GFxStream*))FUN_009169A0)(s);
  clip=flags&64;
  if(clip) unk54=StreamWord(s);
  if(verbose) {
   FUN_00910540(s,"  depth = %d\n",unk4C);
   if(flags&2) FUN_00910540(s,"  char id = %d\n",(unsigned short)unk50);
   if(mat) { FUN_00910540(s,"  mat:\n"); ((void (__thiscall *)(GFxStream*,float*))FUN_00916840)(s,unk2C); }
   if(cx) { FUN_00910540(s,"  cxform:\n"); ((void (__thiscall *)(GFxStream*,float*))FUN_009167F0)(s,unkC); }
   if(ratio) FUN_00910540(s,"  ratio: %f\n",unk48);
   if(name) FUN_00910540(s,"  name = %s\n",unk8?unk8:"<null>");
   if(clip) FUN_00910540(s,"  ClipDepth = %d\n",unk54);
  }
  if(more&1) { struct { FilterData f0,f1,f2,f3; } filters; unsigned n=FUN_009D6AF0(s,&filters.f0); if(n) {
   if(!unk58) { void* p=FUN_00416D80(0x24); GFxTextFilter* replacement=p?new(p) GFxTextFilter:0; if(unk58) ((void (__fastcall *)(GFxTextFilter*,int))((void**)unk58->base[1])[1])(unk58,0); unk58=replacement; }
   for(unsigned i=0;i<n;i++) { FilterData& f=(&filters.f0)[i]; if((f.type&15)==1) { unk58->unk10=f.a; unk58->unk11=f.b; unk58->unk12=f.c; } else if((f.type&15)==0 || (f.type&15)==2) { unk58->unk13=f.type&0xf0; unk58->unk14=f.a; unk58->unk15=f.b; unk58->unk16=f.c; unk58->unk17=(unsigned char)(f.z>>24); unk58->unk18=f.x; unk58->unk1A=f.y; unk58->unk1C=0; unk58->unk1E=0; unk58->unk20=f.z; ((void (__thiscall *)(GFxTextFilter*))FUN_0092A5D0)(unk58); } }
  } }
  if(more&2) { unsigned char blend=StreamByte(s); if(verbose) FUN_00910540(s,"  blend mode = %d\n",blend); if(blend<1 || blend>14) blend=1; unk44=blend; }
  if(more&4) StreamByte(s);
  if(flags&128) { StreamWord(s); bool wide=version>=6 || unk4==0x46; unsigned all=wide?StreamDword(s):StreamWord(s); if(verbose) FUN_00910540(s,"  actions: flags = 0x%X\n",all);
   for(;;) { StreamBit(s)=0; unsigned f=wide?StreamDword(s):StreamWord(s); if(!f) break; void* memory=GMemory::Alloc(0x14); GFxSwfEvent* e=memory?new(memory) GFxSwfEvent:0; e->Read(s,f); unk60.PushBack(e); }
  }
  if(hasChar && move) { unk5C=2; if(verbose) { FUN_00910540(s,"    * (replace)\n"); return; } }
  else if(move) { unk5C=1; if(verbose) { FUN_00910540(s,"    * (move)\n"); return; } }
  else if(hasChar) unk5C=0;
 }
}
