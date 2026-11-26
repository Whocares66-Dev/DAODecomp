// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxStyleSheet.h"

struct GFxCSSValue {
    int Type;
    const char* pText;
    UPInt Length;
};

int FUN_00985740(const char*, const char*, size_t);

// Applies CSS text-align property ("left", "center", "right", "justify") to each GFxTextStyle.
// FUNCTION: 0x009AA0B0
void __stdcall FUN_009AA0B0(GTL::garray<GFxTextStyle*>* styles, GTL::garray<GFxCSSValue>* values)
{
    UPInt idx = 0;
    if ((*values)[0].Type == 2)
    {
        idx = 1;
        if (values->size() < 2)
            return;
    }
    GFxCSSValue& val = (*values)[idx];
    if (val.Type != 0 && (val.Type != 1 || val.Length <= 2))
        return;
    UPInt len = val.Length;
    const char* text = val.pText;
    if (val.Type == 1)
    {
        ++text;
        len -= 2;
    }
    if (FUN_00985740(text, "left", len < 4 ? len : 4) == 0)
    {
        for (UPInt i = 0; i < styles->size(); ++i)
            (*styles)[i]->ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Left);
    }
    else if (FUN_00985740(text, "center", len < 6 ? len : 6) == 0)
    {
        for (UPInt i = 0; i < styles->size(); ++i)
            (*styles)[i]->ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Center);
    }
    else if (FUN_00985740(text, "right", len < 5 ? len : 5) == 0)
    {
        for (UPInt i = 0; i < styles->size(); ++i)
            (*styles)[i]->ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Right);
    }
    else if (FUN_00985740(text, "justify", len < 7 ? len : 7) == 0)
    {
        for (UPInt i = 0; i < styles->size(); ++i)
            (*styles)[i]->ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Justify);
    }
}
