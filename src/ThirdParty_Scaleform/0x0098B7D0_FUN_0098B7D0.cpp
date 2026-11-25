// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextCore.h"
// Returns the stored text format equal to the argument (referenced), or stores and returns a copy.
// FUNCTION: 0x0098B7D0 GFxTextAllocator::AllocateTextFormat
GFxTextFormat* (GFxTextAllocator::*GFxTextAllocator_AllocateTextFormat)(const GFxTextFormat&) =
    &GFxTextAllocator::AllocateTextFormat;
