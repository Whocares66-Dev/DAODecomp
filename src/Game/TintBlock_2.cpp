#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include "TintBlock.h"

namespace Math {

}

// From src/Game/0x007481A0_TintBlock_CopyColors.cpp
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

// From src/Game/0x007488F0_TintBlock_CopySkinColor.cpp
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

// From src/Game/0x00748930_TintBlock_CopyOtherColors.cpp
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
