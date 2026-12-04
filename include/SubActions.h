#pragma once
// SubActions: a free function (no this, no vftable, no RTTI; cdecl); signature
// from the matched definition (src/Game/FreeFunctions.cpp): two 16-byte
// positions and two floats; returns a byte (eax = the two tests and-ed, no
// normalisation; callers test al).
#include "Math/Vector4f.h"

namespace SubActions
{
unsigned char WithinBand(const Math::Vector4f *a, const Math::Vector4f *b, float p3,
                         float p4); // 0x007A3090
}
