#include <new>
#include <windows.h>
// VC8 SDK and CRT disagree on these two intrinsic signatures.
#define _interlockedbittestandset crt_interlockedbittestandset
#define _interlockedbittestandreset crt_interlockedbittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
// Keep the image header's resource base distinct from the standalone resource.
#define GFxResource ImageResourceBase
#define GNewOverrideBase ImageNewOverrideBase
#include "GFxImageResource.h"  // verified class header (tools/adopt.py)
#undef GNewOverrideBase
#undef GFxResource
// The library header publishes its own reference-count declarations.
#define GRefCountBaseImpl LibraryRefCountBaseImpl
#define GRefCountBase LibraryRefCountBase
#include "GFxResourceLib.h"  // verified class header (tools/adopt.py)
#undef GRefCountBase
#undef GRefCountBaseImpl
#include "GFxResource.h"  // verified class header (tools/adopt.py)

typedef GFxResourceKey GFxResourceData;
struct Pair { int state; GFxResource* slot; };
struct ResourceLookup : GFxResourceLib { int FUN_0090BE50(Pair*, GFxResourceKey*); };
class FUN_0090BC40_Class { public: void FUN_0090BC40(ImageResourceBase*); };
class Owner { public: void FUN_0090BCE0(char*); };
void __fastcall FUN_009CE2C0(void*, void*, GFxResourceData*);
ImageResourceBase* __fastcall FUN_0090B860(int*);
GImageInfoBase* __fastcall FUN_009CFC60(void*, void*, int);
struct Desc { int a,b,c; GImageInfoBase* image; int e,f,g,h,i; char j; };
struct Factory { virtual void unused(); virtual GImageInfoBase* Create(Desc*); };
// Creates or looks up a gradient image resource.
// FUNCTION: 0x009D0190
ImageResourceBase* __fastcall FUN_009D0190(void* self, void*, GFxResourceLib* lib, int value, Factory* factory, int p4, int p5, char p6) {
 GFxResourceData key;
 ((void (__thiscall *)(void*, GFxResourceData*))FUN_009CE2C0)(self, &key);
 ImageResourceBase* result = 0;
 Pair pair = {0,0};
 if (((ResourceLookup*)lib)->FUN_0090BE50(&pair, &key) == 3) {
  GImageInfoBase* gradient = ((GImageInfoBase* (__thiscall *)(void*, int))FUN_009CFC60)(self, value);
  if (gradient) {
   Desc desc;
   desc.a=1; desc.image=gradient; desc.c=0; desc.b=2; desc.e=0; desc.f=p4; desc.g=p5; desc.h=0; desc.i=0; desc.j=p6;
   GImageInfoBase* image=0;
   if (factory) image=factory->Create(&desc);
   void* mem=GMemory::Alloc(0x1c);
   result = mem ? new(mem) GFxImageResource(image,key,2) : 0;
   if(result) ((FUN_0090BC40_Class*)pair.slot)->FUN_0090BC40(result);
   if(image) image->refOps->release(image,0);
  }
  if (!result) ((Owner*)pair.slot)->FUN_0090BCE0("Failed to create gradient");
  if (gradient) gradient->refOps->release(gradient,0);
 } else result=FUN_0090B860(&pair.state);
 if(pair.state==1) pair.slot->Release();
 else if(pair.state>=2) ((GRefCountBaseImpl*)pair.slot)->refOps->release((GRefCountBaseImpl*)pair.slot,0);
 if(key.iface) key.iface->Release(key.handle);
 return result;
}




