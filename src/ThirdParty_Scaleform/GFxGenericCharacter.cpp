// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacter.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxCharacterDef.h"

// The bounds slots are emitted with the vftable the constructor stores.
// FUNCTION: 0x00943B20 GFxGenericCharacter::GetBounds
// FUNCTION: 0x00943B50 GFxGenericCharacter::GetRectBounds

static __forceinline GFxSprite *GetHitAreaHolder(GFxSprite *sprite)
{
    return reinterpret_cast<GFxSprite *const *>(sprite)[0x1C0 / sizeof(GFxSprite *)];
}

// FUNCTION: 0x0097B680
bool GFxGenericCharacter::PointTestLocal(const GPointF &point, UInt8 hitTestMask) const
{
    return pDef->DefPointTestLocal(point, (hitTestMask & 1) != 0, this);
}

// FUNCTION: 0x0097BE70
GFxGenericCharacter::GFxGenericCharacter(GFxCharacterDef *pdef, GFxASCharacter *pparent, GFxResourceId id)
    : GFxCharacter(pparent, id)
{
    pDef = pdef;
}

// FUNCTION: 0x0097BEB0
void GFxGenericCharacter::Display(GFxDisplayContext &context)
{
    pDef->Display(context, this);
}

// Forwards the stored value pair to its enclosing sprite when the embedded
// object resolves.
// From src/ThirdParty_Scaleform/0x0097B5A0_FUN_0097B5A0.cpp

// From src/ThirdParty_Scaleform/0x0097BEE0_FUN_0097BEE0.cpp
// FUNCTION: 0x0097BEE0
GFxASCharacter *GFxGenericCharacter::GetTopMostMouseEntity(const GPointF &pt, bool testAll,
                                                           const GFxASCharacter *ignoreMC)
{
    if (!GetVisible())
        return 0;
    Matrix m = GetMatrix();
    GPointF p;
    m.TransformByInverse(&p, pt);
    if ((GetClipDepth() == 0) && pDef->DefPointTestLocal(p, true, this))
    {
        GFxASCharacter *cur = GetParent();
        while (cur)
        {
            if (static_cast<GASObjectInterface *>(cur)->GetObjectType() != GASObjectInterface::Object_Sprite)
                return 0;
            GFxSprite *sprite = static_cast<GFxSprite *>(cur);
            if ((testAll || sprite->ActsAsButton() ||
                 (GetHitAreaHolder(sprite) && GetHitAreaHolder(sprite)->ActsAsButton())) &&
                (!ignoreMC || ignoreMC != cur))
                return cur;
            cur = cur->GetParent();
        }
    }
    return 0;
}
