#include "GFxStream.h"  // verified class header (tools/adopt.py)
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct Stream : GFxStream { bool FUN_00915C40(int); void FUN_00915E10(int); };
struct Image { char pad0[8]; void** unk8; char padC[8]; int unk14, unk18; char pad1C[4]; unsigned char* unk20; };
struct Jpeg { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual Image* f5(void*); };
struct Zlib { virtual void f0(); virtual void f1(); virtual void f2(GFxStream*,void*,int); };
struct Context { char pad0[0x2c]; Jpeg* unk2C; Zlib* unk30; };
struct ResourceId { unsigned value; ResourceId(unsigned v):value(v) {} ResourceId(const ResourceId& x):value(x.value) {} };
struct Reader { char pad0[0x18]; Context* unk18; char unk1C[0x14]; GFxStream unk30; char pad70[0x310-0x70]; GFxStream* unk310; __forceinline GFxStream* GetStream() { return !unk310 ? &unk30 : unk310; } unsigned FUN_009101C0(); void FUN_0091ED20(ResourceId,Image*); };
void FUN_00910580(char*, const char*, ...); void FUN_009105E0(char*, const char*, ...); void __fastcall FUN_00915D30(GFxStream*); void FUN_00911C10(Image*);
// Reads a JPEG image and its compressed alpha channel.
// FUNCTION: 0x00911F80
void __stdcall FUN_00911F80(Reader* r, int unused) {
 GFxStream* s = r->GetStream();
 ((unsigned char*)&s->unk14)[1]=0; if (s->unk2C-s->unk28<2) ((Stream*)s)->FUN_00915C40(2);
 int pos=s->unk28; unsigned short id=(((unsigned char*)s->unk34)[pos+1]<<8)|((unsigned char*)s->unk34)[pos]; s->unk28=pos+2;
 s=r->GetStream();
 FUN_009105E0(r->unk1C,"  GFx_DefineBitsJpeg3Loader: charid = %d pos = 0x%x\n",id,s->unk30-s->unk2C+s->unk28);
 int len=r->FUN_009101C0(); s=r->GetStream(); int end=s->unk30-s->unk2C+s->unk28+len;
 Image* image=0; Zlib* z=r->unk18->unk30;
 if (!z) FUN_00910580(r->unk1C,"Error: GFxZlibState is not set - can't load zipped image data\n");
 else { Jpeg* j=r->unk18->unk2C; if(!j) FUN_00910580(r->unk1C,"Error: Jpeg System is not installed - can't load jpeg image data\n");
 else { s=r->GetStream(); FUN_00915D30(s); void* file=s->unk10; image=j->f5(file); s=r->GetStream(); ((Stream*)s)->FUN_00915E10(end); int size=image->unk18*image->unk14; unsigned char* data=(unsigned char*)GMemory::Alloc(size); s=r->GetStream(); z->f2(s,data,size); for(int i=0;i<size;i++) image->unk20[i*4+3]=data[i]; FUN_00911C10(image); GMemory::Free(data); }}
 r->FUN_0091ED20(id,image); if(image) ((void (__fastcall *)(Image*,int))image->unk8[1])(image,0);
}
