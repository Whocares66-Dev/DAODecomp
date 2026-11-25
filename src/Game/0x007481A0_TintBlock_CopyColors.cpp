#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)

namespace Math {

}

#include "TintBlock.h"

// FUNCTION: 0x007481A0
void __stdcall TintBlock_CopyColors(void* dst, void* src)
{
    TintBlock* d = (TintBlock*)dst;
    TintBlock* s = (TintBlock*)src;
    d->Colour(0).Math::VectorUA4f::VectorUA4f(s->Colour(0));
    d->Colour(1).Math::VectorUA4f::VectorUA4f(s->Colour(1));
    d->Colour(3).Math::VectorUA4f::VectorUA4f(s->Colour(3));
    d->Colour(4).Math::VectorUA4f::VectorUA4f(s->Colour(4));
    d->Colour(5).Math::VectorUA4f::VectorUA4f(s->Colour(5));
    d->Colour(2).Math::VectorUA4f::VectorUA4f(s->Colour(2));
    d->Colour(7).Math::VectorUA4f::VectorUA4f(s->Colour(7));
    d->Colour(8).Math::VectorUA4f::VectorUA4f(s->Colour(8));
    d->Colour(9).Math::VectorUA4f::VectorUA4f(s->Colour(9));
    d->Colour(6).Math::VectorUA4f::VectorUA4f(s->Colour(6));
}
