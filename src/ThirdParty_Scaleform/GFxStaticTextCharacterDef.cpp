// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxText.h"
#include "gfx/GFxStaticTextCharacter.h"

// FUNCTION: 0x00943280
bool GFxStaticTextCharacterDef::DefPointTestLocal(const GPointF &point, bool, const GFxCharacter *) const
{
    return point.x <= TextRect.Right && point.x >= TextRect.Left && point.y <= TextRect.Bottom &&
           point.y >= TextRect.Top;
}

// FUNCTION: 0x00943CF0
GFxCharacter *GFxStaticTextCharacterDef::CreateCharacterInstance(GFxASCharacter *parent, GFxResourceId id,
                                                                 GFxMovieDefImpl *binding)
{
    return new GFxStaticTextCharacter(this, binding, parent, id);
}

// Deletes every record, then empties the array.
// FUNCTION: 0x00944220
void GFxStaticTextRecordList::Clear()
{
    UInt countVar = (UInt)Records.size();
    for (UInt iVar = 0; iVar < countVar; ++iVar)
    {
        if (Records[iVar])
            delete Records[iVar];
    }
    Records.clear();
}

// Constructs an empty static text definition with an identity matrix.
// FUNCTION: 0x009442C0
GFxStaticTextCharacterDef::GFxStaticTextCharacterDef() : Flags(0)
{
}

// Returns MakeTypeCode(RT_TextDef) (0x8200) for GFxStaticTextCharacterDef.
// FUNCTION: 0x00944300 GFxStaticTextCharacterDef::GetResourceTypeCode
#pragma inline_depth(0)
UInt EmitGFxStaticTextCharacterDef_GetResourceTypeCode(const GFxStaticTextCharacterDef *p)
{
    return p->GFxStaticTextCharacterDef::GetResourceTypeCode();
}
#pragma inline_depth()

// The bounds slot is emitted with the vftable stored by the constructor above.
// FUNCTION: 0x00944310 GFxStaticTextCharacterDef::GetBoundsLocal
