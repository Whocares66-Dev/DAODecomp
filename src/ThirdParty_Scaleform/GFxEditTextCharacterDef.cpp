// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR

#include "gfx/GFxEditTextCharacter.h"

// FUNCTION: 0x009206C0
GFxEditTextCharacterDef::~GFxEditTextCharacterDef()
{
}

// FUNCTION: 0x00923080 GFxEditTextCharacterDef::`scalar deleting destructor'

// FUNCTION: 0x009249B0
GFxEditTextCharacterDef::GFxEditTextCharacterDef()
    : FontId(0), TextHeight(1.0f), MaxLength(0), LeftMargin(0), RightMargin(0), Indent(0), Leading(0)
{
    Flags = 0;
    Alignment = ALIGN_LEFT;
    Color.SetRed(0);
    Color.SetGreen(0);
    Color.SetBlue(0);
    Color.SetAlpha(255);
    static_cast<volatile Float &>(TextRect.Left) = 0;
    static_cast<volatile Float &>(TextRect.Top) = 0;
    Float zero = 0;
    Float end = zero + zero;
    TextRect.Right = end;
    TextRect.Bottom = end;
}
