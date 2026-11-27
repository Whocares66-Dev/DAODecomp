// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <new>
#include "GFxImageResource.h"

// The members below are GFxImageResource's inline members (the class header);
// the game has these out-of-line copies of them. The helper calls them with
// inlining off, so this file emits them for the check.
// FUNCTION: 0x00518760 GFxImageResource::GetWidth
// FUNCTION: 0x00518780 GFxImageResource::GetHeight
// FUNCTION: 0x00913D70 GFxImageResource::GFxImageResource
// FUNCTION: 0x00913E00 GFxImageResource::GetResourceTypeCode
// FUNCTION: 0x00913DD0 GFxImageResource::GetKey
// FUNCTION: 0x0091DE90 GFxImageResource::GFxImageResource
#pragma inline_depth(0)
UInt EmitGFxImageResource(void *p, void *q, GImageInfoBase *image,
                          const GFxResourceKey &key) {
  GFxImageResource *a =
      ::new (p) GFxImageResource(image, GFxResource::Use_Bitmap);
  GFxImageResource *b =
      ::new (q) GFxImageResource(image, key, GFxResource::Use_Bitmap);
  return a->GetWidth() + b->GetHeight();
}
#pragma inline_depth()
