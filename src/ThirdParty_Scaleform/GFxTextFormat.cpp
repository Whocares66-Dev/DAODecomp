// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextCore.h"
#include <new>

#pragma inline_depth(0)
void ConstructGFxTextFormat(void* storage)
{
    ::new (storage) GFxTextFormat;
}

GFxTextFormat& AssignGFxTextFormat(GFxTextFormat& format, const GFxTextFormat& other)
{
    return format.operator=(other);
}
#pragma inline_depth()

// FUNCTION: 0x009255F0 GFxTextFormat::GFxTextFormat
// FUNCTION: 0x00925640 GFxTextFormat::~GFxTextFormat

// FUNCTION: 0x00925AC0 GFxTextFormat::operator=
