#pragma once
// SubActions: a free function (no this, no vftable, no RTTI; cdecl); signature
// from the matched definition (src/*/0x007A3090): two 16-byte positions and two
// floats.
#include "Math/Vector4f.h"

namespace SubActions {
bool WithinBand(const Math::Vector4f *a, const Math::Vector4f *b, float p3,
                float p4); // 0x007A3090
}
