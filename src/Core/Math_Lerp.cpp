// The original translation unit of the object 0x0063BF60..0x0063BFA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Math/Math.h"

// FUNCTION: 0x0063BF60
float __stdcall Math::Lerp(float fraction, float from, float to)
{
    return from + fraction * (to - from);
}

// FUNCTION: 0x0063BF80
float __stdcall Math::InverseLerp(float value, float from, float to)
{
    return (value - from) / (to - from);
}
