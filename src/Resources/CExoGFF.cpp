// The original translation unit of the object 0x00A38860..0x00A38A40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#include "ResRef.h"
#include "CExoGFF.h"
#include "ECFileAccess/Aliases.h"
#include "Math/Vector4f.h"
#include <xmmintrin.h>

// From src/Resources/0x00A38860_CExoGFF_CExoGFF.cpp
// FUNCTION: 0x00A38860
CExoGFF::~CExoGFF()
{
}

// FUNCTION: 0x00A388D0 CExoGFF::`scalar deleting destructor'

// From src/Resources/0x00A388F0_CExoGFF_CExoGFF.cpp
// FUNCTION: 0x00A388F0
CExoGFF::CExoGFF(const ResRef *filename, unsigned short type)
    : CResGFF(type,
              ECFileAccess::Aliases::Get()->GetExtensionForType(type).ToUpperAscii().c_str(),
              filename)
{
    ref68.CopyLowered(*filename);
    unkD0 = 0;
}

// From src/Core/0x00A38A20_Math_Vector4f_Add.cpp
// FUNCTION: 0x00A38A20
Math::Vector4f *Math::Vector4f::Add(Vector4f *result, const Vector4f *other) const
{
    result->v = _mm_add_ps(other->v, v);
    return result;
}
