// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxTextHTMLImageTagDesc.h"

// The exe has the inline constructor out of line; emitted here as a COMDAT from
// the header's definition.
#pragma inline_depth(0)
GFxTextHTMLImageTagDesc *NewTagDesc() { return new GFxTextHTMLImageTagDesc; }
#pragma inline_depth()

// FUNCTION: 0x00984DB0 GFxTextHTMLImageTagDesc::operator==
#pragma inline_depth(0)
bool EqualImageTagDescs(const GFxTextHTMLImageTagDesc &first,
                        const GFxTextHTMLImageTagDesc &second) {
  return first == second;
}
#pragma inline_depth()

// FUNCTION: 0x00985990 GFxTextHTMLImageTagDesc::GFxTextHTMLImageTagDesc

// FUNCTION: 0x009859F0 GFxTextHTMLImageTagDesc::~GFxTextHTMLImageTagDesc
#pragma inline_depth(0)
void DestroyImageTagDesc(GFxTextHTMLImageTagDesc *tag) {
  tag->~GFxTextHTMLImageTagDesc();
}
#pragma inline_depth()
