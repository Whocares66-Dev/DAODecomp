// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <new>
#include "GFxImageResource.h"  // verified class header (tools/adopt.py)
#include "GFxResourceLib.h"
#include "GFxGradientData.h"
struct Desc { int a,b,c; GImageInfoBase* image; int e,f,g,h,i; char j; };
struct Factory { virtual void unused(); virtual GImageInfoBase* Create(Desc*); };

// Creates or looks up a gradient image resource.
// FUNCTION: 0x009D0190
GFxResource* __fastcall FUN_009D0190(GFxGradientData* self, void*, GFxResourceWeakLib* lib, int value, Factory* factory,
                                     int p4, int p5, char p6) {
 GFxResourceKey key = self->CreateGradientKey();
 GFxResource* result = 0;
 GFxResourceLib::BindHandle handle;
 if (lib->BindResourceKey(&handle, key) == GFxResourceLib::RS_NeedsResolve) {
  GImageInfoBase* gradient = self->CreateGradientImage(value);
  if (gradient) {
   Desc desc;
   desc.a=1; desc.image=gradient; desc.c=0; desc.b=2; desc.e=0; desc.f=p4; desc.g=p5; desc.h=0; desc.i=0; desc.j=p6;
   GImageInfoBase* image=0;
   if (factory) image=factory->Create(&desc);
   result = new GFxImageResource(image, key, GFxResource::Use_Gradient);
   if (result) handle.ResolveResource(result);
   if (image) image->Release();
  }
  if (!result) handle.CancelResolve("Failed to create gradient");
  if (gradient) gradient->Release();
 } else result = handle.WaitForResolve();
 return result;
}
