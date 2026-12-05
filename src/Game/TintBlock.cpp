#include "TintBlock.h"
#include "CAppearance.h"
#include "Math/Float4.h"
#include "Graphics/IRenderableNode.h"
#include "CCCreature.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObject.h"
#include "ECBase/ECDynArray.h"

template <> inline ECBase::ECDynArray<Math::VectorUA4f>::~ECDynArray()
{
}

// FUNCTION: 0x0069F6A0
TintBlock &TintBlock::operator=(const TintBlock &source)
{
    TintBlock *s = const_cast<TintBlock *>(&source);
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
    return *this;
}
