// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextCore.h"
// Returns the stored paragraph format equal to the argument (referenced), or stores and returns a copy.
// FUNCTION: 0x0098B850 GFxTextAllocator::AllocateParagraphFormat
GFxTextParagraphFormat* (GFxTextAllocator::*GFxTextAllocator_AllocateParagraphFormat)(
    const GFxTextParagraphFormat&) = &GFxTextAllocator::AllocateParagraphFormat;
