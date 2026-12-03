// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacter.h"
#include "gfx/GFxSprite.h"

static __forceinline GFxSprite *GetHitAreaHolder(GFxSprite *sprite)
{
    return reinterpret_cast<GFxSprite *const *>(sprite)[0x1C0 / sizeof(GFxSprite *)];
}

// Forwards the stored value pair to its enclosing sprite when the embedded
// object resolves.
// From src/ThirdParty_Scaleform/0x0097B5A0_FUN_0097B5A0.cpp
// FUNCTION: 0x0097B5A0
void GFxASCharacter::RemoveDisplayObject()
{
    if (pParent)
    {
        GFxSprite *target = pParent->ToSprite();
        if (target)
            target->RemoveDisplayObject(GetDepth(), GetId());
    }
}

// Transforms a point and searches the character's parent chain.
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
