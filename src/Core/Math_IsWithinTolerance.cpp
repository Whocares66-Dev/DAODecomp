// The original translation unit of the object 0x004EDDE0..0x004EDE20 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include <math.h>
#include <ostream>
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include <dao_x87.h>
#include <xmmintrin.h>
#include "Angle.h"
#include "Quaternion.h"
#include "Math/SineFade.h"
#include "Math/Math.h"
#include "Math_IsWithinTolerance.h"

inline void Multiply(float &out, const float &a, float b)
{
    out = a * b;
}

inline void *operator new(unsigned int, Math::Vector4f *storage)
{
    return storage;
}

// FUNCTION: 0x004EDDE0
int __cdecl Math::IsWithinTolerance(float a, float b, float tol)
{
    if (!(tol + a < b) && a - tol <= b)
    {
        return 1;
    }
    return 0;
}
