#include <new>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
namespace GMemory { void* __stdcall Alloc(unsigned); }

struct Ops { void* unk0; void (__fastcall *release)(void*, int); };
struct GImageInfoBase { int unk0, unk4; Ops* ops; };
struct GFxResourceKey { struct Interface { virtual void a(); virtual void b(); virtual void Release(void*); } *iface; void* handle; };
typedef GFxResourceKey GFxResourceData;
struct GFxResource { int unk0, unk4; Ops* ops; void Release(); };
struct Pair { int state; GFxResource* slot; };
class GFxResourceLib { public: int FUN_0090BE50(Pair*, GFxResourceKey*); };
class GFxImageResource : public GRefCountBaseImpl { public: GFxImageResource(GImageInfoBase*, const GFxResourceKey&, unsigned) throw(); };
class FUN_0090BC40_Class { public: void FUN_0090BC40(GRefCountBaseImpl*); };
class Owner { public: void FUN_0090BCE0(char*); };
void __fastcall FUN_009CE2C0(void*, void*, GFxResourceData*);
GRefCountBaseImpl* __fastcall FUN_0090B860(int*);
GImageInfoBase* __fastcall FUN_009CFC60(void*, void*, int);
struct Desc { int a,b,c; GImageInfoBase* image; int e,f,g,h,i; char j; };
struct Factory { virtual void unused(); virtual GImageInfoBase* Create(Desc*); };
// Creates or looks up a gradient image resource.
// FUNCTION: 0x009D0190
GRefCountBaseImpl* __fastcall FUN_009D0190(void* self, void*, GFxResourceLib* lib, int value, Factory* factory, int p4, int p5, char p6) {
 GFxResourceData key;
 ((void (__thiscall *)(void*, GFxResourceData*))FUN_009CE2C0)(self, &key);
 GRefCountBaseImpl* result = 0;
 Pair pair = {0,0};
 if (lib->FUN_0090BE50(&pair, &key) == 3) {
  GImageInfoBase* gradient = ((GImageInfoBase* (__thiscall *)(void*, int))FUN_009CFC60)(self, value);
  if (gradient) {
   Desc desc;
   desc.a=1; desc.image=gradient; desc.c=0; desc.b=2; desc.e=0; desc.f=p4; desc.g=p5; desc.h=0; desc.i=0; desc.j=p6;
   GImageInfoBase* image=0;
   if (factory) image=factory->Create(&desc);
   void* mem=GMemory::Alloc(0x1c);
   result = mem ? new(mem) GFxImageResource(image,key,2) : 0;
   if(result) ((FUN_0090BC40_Class*)pair.slot)->FUN_0090BC40(result);
   if(image) image->ops->release(image,0);
  }
  if (!result) ((Owner*)pair.slot)->FUN_0090BCE0("Failed to create gradient");
  if (gradient) gradient->ops->release(gradient,0);
 } else result=FUN_0090B860(&pair.state);
 if(pair.state==1) pair.slot->Release();
 else if(pair.state>=2) pair.slot->ops->release(pair.slot,0);
 if(key.iface) key.iface->Release(key.handle);
 return result;
}




