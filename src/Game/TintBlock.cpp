#include "TintBlock.h"
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include <string>
#include "ECBase/ECString.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "Math/Float4.h"

template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);

template<> std::basic_string<wchar_t>::~basic_string();


// From src/Game/0x0069EC70_TintBlock_TintBlock_constTintBlock.cpp
// FUNCTION: 0x0069EC70
TintBlock::TintBlock(const TintBlock& src) : name(src.name)
{
    ((Math::VectorUA4f*)colourStorage)[0].Math::VectorUA4f::VectorUA4f(((const Math::VectorUA4f*)src.colourStorage)[0]);
    ((Math::VectorUA4f*)colourStorage)[1].Math::VectorUA4f::VectorUA4f(((const Math::VectorUA4f*)src.colourStorage)[1]);
    ((Math::VectorUA4f*)colourStorage)[2].Math::VectorUA4f::VectorUA4f(((const Math::VectorUA4f*)src.colourStorage)[2]);
    ((Math::VectorUA4f*)colourStorage)[3].Math::VectorUA4f::VectorUA4f(((const Math::VectorUA4f*)src.colourStorage)[3]);
    ((Math::VectorUA4f*)colourStorage)[4].Math::VectorUA4f::VectorUA4f(((const Math::VectorUA4f*)src.colourStorage)[4]);
    ((Math::VectorUA4f*)colourStorage)[5].Math::VectorUA4f::VectorUA4f(((const Math::VectorUA4f*)src.colourStorage)[5]);
    ((Math::VectorUA4f*)colourStorage)[6].Math::VectorUA4f::VectorUA4f(((const Math::VectorUA4f*)src.colourStorage)[6]);
    ((Math::VectorUA4f*)colourStorage)[7].Math::VectorUA4f::VectorUA4f(((const Math::VectorUA4f*)src.colourStorage)[7]);
    ((Math::VectorUA4f*)colourStorage)[8].Math::VectorUA4f::VectorUA4f(((const Math::VectorUA4f*)src.colourStorage)[8]);
    ((Math::VectorUA4f*)colourStorage)[9].Math::VectorUA4f::VectorUA4f(((const Math::VectorUA4f*)src.colourStorage)[9]);
}

// From src/Game/0x0069F6A0_TintBlock_operator.cpp
// FUNCTION: 0x0069F6A0
void* TintBlock::operator=(const void* source)
{
    TintBlock* s = (TintBlock*)source;
    this->name = s->name;
    Colour(0).Math::VectorUA4f::VectorUA4f(s->Colour(0));
    Colour(1).Math::VectorUA4f::VectorUA4f(s->Colour(1));
    Colour(2).Math::VectorUA4f::VectorUA4f(s->Colour(2));
    Colour(3).Math::VectorUA4f::VectorUA4f(s->Colour(3));
    Colour(4).Math::VectorUA4f::VectorUA4f(s->Colour(4));
    Colour(5).Math::VectorUA4f::VectorUA4f(s->Colour(5));
    Colour(6).Math::VectorUA4f::VectorUA4f(s->Colour(6));
    Colour(7).Math::VectorUA4f::VectorUA4f(s->Colour(7));
    Colour(8).Math::VectorUA4f::VectorUA4f(s->Colour(8));
    Colour(9).Math::VectorUA4f::VectorUA4f(s->Colour(9));
    return this;
}

// From src/Game/0x00748280_TintBlock_TintBlock.cpp
// FUNCTION: 0x00748280
TintBlock::TintBlock() {
 Colour(0).Math::VectorUA4f::VectorUA4f(Colour(1).Math::VectorUA4f::VectorUA4f(Math::Float4::Zero()));
 Colour(2).Math::VectorUA4f::VectorUA4f(Colour(5).Math::VectorUA4f::VectorUA4f(Colour(4).Math::VectorUA4f::VectorUA4f(Colour(3).Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(1.f,1.f,1.f,1.f)))));
 Colour(6).Math::VectorUA4f::VectorUA4f(Colour(9).Math::VectorUA4f::VectorUA4f(Colour(8).Math::VectorUA4f::VectorUA4f(Colour(7).Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(1.f,1.f,1.f,1.f)))));
}
