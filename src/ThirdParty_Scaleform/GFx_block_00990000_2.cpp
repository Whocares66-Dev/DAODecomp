#include "gfx/Text/GFxTextDocView.h"
#include "gfx/GFxFontManager.h"

struct GFxParagraphFormatterFontView
{
    GFxTextDocView *pDocView;
    char pad04[0xc0];
    const GFxTextFormat *pCurrentFormat;
    char padC8[4];
    GFxFontHandle *pCurrentFont;
};

struct GFxTextDocViewScrollAccessor : public GFxTextDocView
{
    UInt GetTextWidthField() const
    {
        return TextWidth;
    }
};

// From src/ThirdParty_Scaleform/0x00991330_FUN_00991330.cpp
// FUNCTION: 0x00991330
float __fastcall FUN_00991330(GFxParagraphFormatterFontView *p)
{
    Float result = p->pCurrentFormat->GetFontSize();
    if (p->pCurrentFont->FontScaleFactor != 1.0f)
        result *= p->pCurrentFont->FontScaleFactor;
    if (p->pDocView->HasFontScaleFactor())
        result *= p->pDocView->GetFontScaleFactor();
    return result;
}

// From src/ThirdParty_Scaleform/0x009917C0_FUN_009917C0.cpp
// FUNCTION: 0x009917C0
unsigned __fastcall FUN_009917C0(GFxTextDocView *self)
{
    if (self->IsWordWrap())
        return 0;
    int adjustment;
    if (!self->IsReadOnly())
        adjustment = PixelsToTwips(60);
    else
        adjustment = 0;
    float zero = 0.0f;
    UInt tw = static_cast<GFxTextDocViewScrollAccessor *>(self)->GetTextWidthField();
    float base = tw > 0 ? (float)tw : zero;
    float delta = self->GetTextRect().Right - self->GetTextRect().Left;
    float value = base - delta + adjustment;
    float result = value < zero ? zero : value;
    value = result;
    return (unsigned)value;
}
