// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacter.h"

// FUNCTION: 0x0097B1D0
const GASEnvironment* GFxCharacter::GetASEnvironment() const
{
    return const_cast<GFxCharacter*>(this)->GetASEnvironment();
}

// FUNCTION: 0x0097B780
GFxCharacter::~GFxCharacter() throw()
{
}

// FUNCTION: 0x0097B7A0
GFxScale9GridInfo* GFxCharacter::GetScale9GridInfo(Float pixelScale) const
{
    Matrix matrix(Matrix_1);
    GFxCharacter* parent = pParentChar;
    while (parent)
    {
        if (parent->GetScale9Grid())
            break;
        matrix.Append(parent->GetMatrix());
        parent = parent->pParentChar;
    }
    if (!parent)
        return 0;

    Matrix identity;
    const GRectF bounds = parent->GetRectBounds(identity);
    return new GFxScale9GridInfo(parent->GetScale9Grid(), parent->GetMatrix(), matrix, pixelScale, bounds);
}
