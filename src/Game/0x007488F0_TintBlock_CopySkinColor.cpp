#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)

namespace Math {

}

#include "TintBlock.h"

// FUNCTION: 0x007488F0
void __stdcall TintBlock_CopySkinColor(void* dst, void* src)
{
    TintBlock* d = (TintBlock*)dst;
    TintBlock* s = (TintBlock*)src;
    d->colourStorage[3] = s->colourStorage[3];
    d->colourStorage[7] = s->colourStorage[7];
    d->Colour(2).Math::VectorUA4f::VectorUA4f(s->Colour(2));
    d->Colour(6).Math::VectorUA4f::VectorUA4f(s->Colour(6));
}
