// The original translation unit of the object 0x004EDDE0..0x004EDE20 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Math/Math.h"

// FUNCTION: 0x004EDDE0
int __cdecl Math::IsWithinTolerance(float a, float b, float tol)
{
    if (!(tol + a < b) && a - tol <= b)
    {
        return 1;
    }
    return 0;
}
