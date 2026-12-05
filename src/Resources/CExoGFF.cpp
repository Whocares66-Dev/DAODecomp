// The original translation unit of the object 0x00A38860..0x00A38A40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#include "CExoGFF.h"
#include "ECFileAccess/Aliases.h"
#include "Math/Vector4f.h"
#include "Math/Float4.h"
#include <xmmintrin.h>
#include <math.h>

// From src/Resources/0x00A38860_CExoGFF_CExoGFF.cpp
// FUNCTION: 0x00A38860
CExoGFF::~CExoGFF()
{
}

// From src/Resources/0x00A388F0_CExoGFF_CExoGFF.cpp
// FUNCTION: 0x00A388F0
CExoGFF::CExoGFF(void *filename, unsigned short type)
    : CResGFF(type,
              ECFileAccess::Aliases::Get()->GetExtensionForType((int *)&(const int &)(int)type).ToUpperAscii().c_str(),
              (ResRef *)filename)
{
    ((CResRef *)&ref68)->CopyLowered(*(const CResRef *)filename);
    unkD0 = 0;
}

// From src/Core/0x00A38A20_Math_Vector4f_Add.cpp
// FUNCTION: 0x00A38A20
Math::Vector4f *Math::Vector4f::Add(Vector4f *result, const Vector4f *other) const
{
    result->v = _mm_add_ps(other->v, v);
    return result;
}
