// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacter.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxPlayerImpl.h"

struct GFxASCharacterComdatAccessor : public GFxASCharacter
{
    bool CallIsUsedAsMask() const
    {
        return GFxASCharacter::IsUsedAsMask();
    }

    static GeomDataType MakeGeomData()
    {
        return GeomDataType();
    }
};

#pragma inline_depth(0)
bool EmitGFxASCharacter_IsUsedAsMask(const GFxASCharacterComdatAccessor *character)
{
    return character->CallIsUsedAsMask();
}

void EmitGFxASCharacter_SetBlendMode(GFxASCharacter *character, GRenderer::BlendType blend)
{
    character->GFxASCharacter::SetBlendMode(blend);
}

void EmitGFxASCharacter_SetVisible(GFxASCharacter *character, bool visible)
{
    character->GFxASCharacter::SetVisible(visible);
}

bool EmitGFxASCharacter_GetVisible(const GFxASCharacter *character)
{
    return character->GFxASCharacter::GetVisible();
}

bool EmitGFxASCharacter_GetAcceptAnimMoves(const GFxASCharacter *character)
{
    return character->GFxASCharacter::GetAcceptAnimMoves();
}

GRectF EmitGFxASCharacter_GetFocusRect(const GFxASCharacter *character)
{
    return character->GFxASCharacter::GetFocusRect();
}

void EmitGFxASCharacter_SetDisplayCallback(GFxASCharacter *character, void (*callback)(void *), void *data)
{
    character->GFxASCharacter::SetDisplayCallback(callback, data);
}

bool EmitSetScriptMemberRaw(GFxASCharacter &character, GASStringContext *context, const GASString &name,
                            const GASValue &value, const GASPropFlags &flags)
{
    return character.GFxASCharacter::SetMemberRaw(context, name, value, flags);
}

bool EmitGetScriptMemberRaw(GFxASCharacter &character, GASStringContext *context, const GASString &name,
                            GASValue *value)
{
    return character.GFxASCharacter::GetMemberRaw(context, name, value);
}

void EmitGFxASCharacter_GeomDataCtor(GFxASCharacterComdatAccessor *a)
{
    (void)a;
    GFxASCharacterComdatAccessor::MakeGeomData();
}
#pragma inline_depth()

// FUNCTION: 0x0091FC80 GFxASCharacter::IsUsedAsMask

// FUNCTION: 0x0091FC90 GFxASCharacter::SetBlendMode

// FUNCTION: 0x0091FCA0 GFxASCharacter::SetVisible

// FUNCTION: 0x0091FCD0 GFxASCharacter::GetVisible

// FUNCTION: 0x0091FCE0 GFxASCharacter::GetAcceptAnimMoves

// FUNCTION: 0x0091FCF0 GFxASCharacter::GetFocusRect

// FUNCTION: 0x0091FD20 GFxASCharacter::SetDisplayCallback

// FUNCTION: 0x0091FD40
void GFxASCharacter::DoDisplayCallback()
{
    if (pDisplayCallback)
        pDisplayCallback(DisplayCallbackUserPtr);
}

// FUNCTION: 0x0091FD60 GFxASCharacter::SetMemberRaw

// FUNCTION: 0x0091FD90 GFxASCharacter::GetMemberRaw

// FUNCTION: 0x0091FDC0
void GFxASCharacter::SetStateChangeFlags(UInt8 flags)
{
    StateChangeFlags = flags;
}

// FUNCTION: 0x0091FDD0
UInt8 GFxASCharacter::GetStateChangeFlags()
{
    return StateChangeFlags;
}

// FUNCTION: 0x0092A650 GFxASCharacter::GeomDataType::GeomDataType
