// The original translation unit of the object 0x004EDD70..0x004EDDE0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Angle.h"
#include "AngleFunctions.h"

// FUNCTION: 0x004EDD70
float Angle::Wrap(float angle, float lo, float hi)
{
    float a = angle;
    while (a < lo)
    {
        a = (float)(a + 360.0);
    }
    while (hi < a)
    {
        a = (float)(a - 360.0);
    }
    return a;
}
