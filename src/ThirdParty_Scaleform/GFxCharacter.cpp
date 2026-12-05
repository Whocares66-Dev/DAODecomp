// The original translation unit of the object 0x00000000..0xFFFFFFFF (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxSprite.h"

// FUNCTION: 0x0091FBA0 GFxCharacter::GetMovieRoot

// FUNCTION: 0x0091FBC0 GFxCharacter::GetResourceMovieDef

// FUNCTION: 0x0091FBD0 GFxCharacter::GetFontManager

// FUNCTION: 0x0091FBE0 GFxCharacter::GetLevelMovie

// FUNCTION: 0x0091FBF0 GFxCharacter::GetASRootMovie

// FUNCTION: 0x0091FC00 GFxCharacter::OnEventLoad

// FUNCTION: 0x0091FC40 GFxCharacter::OnKeyEvent

// FUNCTION: 0x00922F80 GFxCharacter::GetRectBounds

// FUNCTION: 0x0092AB10 GFxCharacter::GetWorldMatrix
GFxCharacter::Matrix (GFxCharacter::*EmitCharacterWorldMatrix())() const
{
    return &GFxCharacter::GetWorldMatrix;
}

// Marks the owning movie root dirty.
// FUNCTION: 0x0097B020
void GFxCharacter::SetDirtyFlag()
{
    GetMovieRoot()->SetDirtyFlag();
}

// FUNCTION: 0x0097B030
const GASString &GFxCharacter::GetName() const
{
    return GetASEnvironment()->GetBuiltin(GASBuiltin_empty_);
}

// FUNCTION: 0x0097B040
void GFxCharacter::GetWorldMatrix(Matrix *matrix) const
{
    if (pParent)
    {
        pParent->GetWorldMatrix(matrix);
        matrix->Prepend(GetMatrix());
    }
    else
    {
        *matrix = GetMatrix();
    }
}

// From src/ThirdParty_Scaleform/0x0097B090_FUN_0097B090.cpp
// FUNCTION: 0x0097B090
void GFxCharacter::GetLevelMatrix(Matrix *pm) const
{
    GASSERT(pm);
    if (pParent)
    {
        pParent->GetLevelMatrix(pm);
        pm->Prepend(GetMatrix());
    }
    else
    {
        *pm = Matrix();
    }
}

// Empty in the exe: folded with the other two-argument no-op virtuals at
// 0x00738C90.
void GFxCharacterDef::Display(GFxDisplayContext &, GFxCharacter *)
{
}

// FUNCTION: 0x0097B100
void GFxCharacter::GetWorldCxform(Cxform *pcxform) const
{
    if (pParent)
    {
        pParent->GetWorldCxform(pcxform);
        pcxform->Concatenate(ColorTransform);
    }
    else
    {
        *pcxform = ColorTransform;
    }
}

// From src/ThirdParty_Scaleform/0x0097B140_FUN_0097B140.cpp
// FUNCTION: 0x0097B140
GRenderer::BlendType GFxCharacter::GetActiveBlendMode() const
{
    GRenderer::BlendType blend = GRenderer::Blend_None;
    const GFxCharacter *pchar = this;
    while (pchar)
    {
        blend = pchar->GetBlendMode();
        if (blend > GRenderer::Blend_Layer)
            return blend;
        pchar = pchar->GetParent();
    }
    return blend;
}

// FUNCTION: 0x0097B170
UInt GFxCharacter::GetVersion() const
{
    return GetResourceMovieDef()->GetVersion();
}

// FUNCTION: 0x0097B180
GASEnvironment *GFxCharacter::GetASEnvironment()
{
    GFxASCharacter *parent = GetParent();
    while (parent && !parent->GASObjectInterface::IsSprite())
        parent = parent->GetParent();
    if (!parent)
        return 0;
    return parent->GASObjectInterface::ToSprite()->GetASEnvironment();
}

// FUNCTION: 0x0097B1D0
const GASEnvironment *GFxCharacter::GetASEnvironment() const
{
    return const_cast<GFxCharacter *>(this)->GetASEnvironment();
}

// FUNCTION: 0x0097B1E0
bool GFxCharacter::IsVerboseAction() const
{
    return GetMovieRoot()->VerboseAction;
}

// FUNCTION: 0x0097B1F0
bool GFxCharacter::IsVerboseActionErrors() const
{
    return !GetMovieRoot()->SuppressActionErrors;
}

// FUNCTION: 0x0097B210
GFxASCharacter *GFxCharacter::ToASCharacter()
{
    return IsASCharacter() ? static_cast<GFxASCharacter *>(this) : NULL;
}

// FUNCTION: 0x0097B240
void GFxCharacter::OnEventUnload()
{
    if (IsTopmostLevelFlagSet())
        GetMovieRoot()->RemoveTopmostLevelCharacter(this);
    OnEvent(GFxEventId::Event_Unload);
}

// From src/ThirdParty_Scaleform/0x0097B2A0_FUN_0097B2A0.cpp
// FUNCTION: 0x0097B2A0
int GFxCharacter::CheckPointTestCache(Float x, Float y) const
{
    if ((Flags & 0x0c) != 0 && x == PointTestX && y == PointTestY)
        return 1;
    return 0;
}

// Remembers the last point hit-tested and its result.
// FUNCTION: 0x0097B2E0
void GFxCharacter::SetPointTestCache(Float x, Float y, bool hit)
{
    PointTestX = x;
    Flags = UInt8((Flags & ~0x0C) | (hit ? 0x08 : 0x04));
    PointTestY = y;
}

// FUNCTION: 0x0097B310
void GFxCharacter::InvalidatePointTestCache()
{
    Flags &= ~0x0C;
}

// FUNCTION: 0x0097B700
GFxCharacter::GFxCharacter(GFxASCharacter *parent, GFxResourceId id)
    : Id(id), Depth(-1), Ratio(0.0f), pParent(parent), ClipDepth(0), Flags(0)
{
}

// FUNCTION: 0x0097B780
GFxCharacter::~GFxCharacter() throw()
{
}

// FUNCTION: 0x0097B7A0
GFxScale9GridInfo *GFxCharacter::GetScale9GridInfo(Float pixelScale) const
{
    Matrix matrix(Matrix_1);
    GFxCharacter *parent = pParentChar;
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

// FUNCTION: 0x0097C1B0
GFxLog *GFxCharacter::GetLog() const
{
    return GetMovieRoot()->GetCachedLog();
}
