// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "../../include/GFxTextHTMLImageTagDesc.h"

// The exe has the inline constructor out of line; emitted here as a COMDAT from the header's definition.
#pragma inline_depth(0)
GFxTextHTMLImageTagDesc* NewTagDesc() { return new GFxTextHTMLImageTagDesc; }
#pragma inline_depth()

// FUNCTION: 0x00985990 GFxTextHTMLImageTagDesc::GFxTextHTMLImageTagDesc
