#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)

namespace Math {

}

#include "TintBlock.h"

// FUNCTION: 0x00748930
void __stdcall TintBlock_CopyOtherColors(void* dst, void* src)
{
    TintBlock* d = (TintBlock*)dst;
    TintBlock* s = (TintBlock*)src;
    d->colourStorage[0] = s->colourStorage[0];
    d->colourStorage[1] = s->colourStorage[1];
    d->colourStorage[2] = s->colourStorage[2];
    d->colourStorage[4] = s->colourStorage[4];
    d->colourStorage[5] = s->colourStorage[5];
    d->colourStorage[6] = s->colourStorage[6];
    d->Colour(3).Math::VectorUA4f::VectorUA4f(s->Colour(3));
    d->Colour(7).Math::VectorUA4f::VectorUA4f(s->Colour(7));
    d->Colour(4).Math::VectorUA4f::VectorUA4f(s->Colour(4));
    d->Colour(8).Math::VectorUA4f::VectorUA4f(s->Colour(8));
    d->Colour(5).Math::VectorUA4f::VectorUA4f(s->Colour(5));
    d->Colour(9).Math::VectorUA4f::VectorUA4f(s->Colour(9));
}
