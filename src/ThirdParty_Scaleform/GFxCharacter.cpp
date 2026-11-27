// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacter.h"

// FUNCTION: 0x0091FBA0 GFxCharacter::GetMovieRoot

// FUNCTION: 0x0091FBC0 GFxCharacter::GetResourceMovieDef

// FUNCTION: 0x0091FBD0 GFxCharacter::GetFontManager

// FUNCTION: 0x0091FBE0 GFxCharacter::GetLevelMovie

// FUNCTION: 0x0091FBF0 GFxCharacter::GetASRootMovie

// FUNCTION: 0x00922F80 GFxCharacter::GetRectBounds

// FUNCTION: 0x0097B1D0
const GASEnvironment* GFxCharacter::GetASEnvironment() const
{
    return const_cast<GFxCharacter*>(this)->GetASEnvironment();
}

// Clears dirty/cached-bounds flags (bits 2 and 3) on GFxCharacter::Flags (+0x6A).
// FUNCTION: 0x0097B310
void GFxCharacter::SetDirtyFlag()
{
    Flags &= ~0x0C;
}

// FUNCTION: 0x0097B700
GFxCharacter::GFxCharacter(GFxASCharacter* parent, GFxResourceId id)
    : Id(id), Depth(-1), Ratio(0.0f), pParent(parent), ClipDepth(0), Flags(0)
{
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
