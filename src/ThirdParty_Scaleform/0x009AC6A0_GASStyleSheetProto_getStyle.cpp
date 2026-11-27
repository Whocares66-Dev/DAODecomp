// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GASStyleSheetProto.h"

// FUNCTION: 0x009AC6A0
void GASStyleSheetProto::getStyle(const GASFnCall& fn)
{
    CHECK_THIS_PTR(fn, StyleSheet, "StyleSheet");
    GASStyleSheetObject* pthis = (GASStyleSheetObject*)fn.ThisPtr;
    if (!pthis)
        return;

    if (fn.NArgs < 1)
    {
        fn.Result->SetNull();
        return;
    }

    GASString styleName = fn.Arg(0).ToString(fn.Env);
    const GFxTextStyle* pstyle = NULL;
    if (styleName.GetSize() > 0 && styleName.ToCStr()[0] == '.')
        pstyle = pthis->GetTextStyleManager()->GetStyle(GFxTextStyleKey::CSS_Class, styleName.ToCStr() + 1, styleName.GetSize() - 1);
    else
        pstyle = pthis->GetTextStyleManager()->GetStyle(GFxTextStyleKey::CSS_Tag, styleName.ToCStr(), styleName.GetSize());

    if (!pstyle)
    {
        fn.Result->SetNull();
        return;
    }

    GPtr<GASObject> pobj = *new GASObject(fn.Env);
    GASStringContext* psc = fn.Env->GetSC();
    const GFxTextFormat& tf = pstyle->TextFormat;
    const GFxTextParagraphFormat& pf = pstyle->ParagraphFormat;

    if (tf.IsColorSet())
    {
        GFxString colorStr;
        colorStr.AppendChar('#');
        GColor c = tf.GetColor();
        const char* hex = "0123456789ABCDEF";
        UInt8 r = c.GetRed();
        colorStr.AppendChar(hex[r >> 4]);
        colorStr.AppendChar(hex[r & 0xF]);
        UInt8 g = c.GetGreen();
        colorStr.AppendChar(hex[g >> 4]);
        colorStr.AppendChar(hex[g & 0xF]);
        UInt8 b = c.GetBlue();
        colorStr.AppendChar(hex[b >> 4]);
        colorStr.AppendChar(hex[b & 0xF]);
        pobj->SetMember(fn.Env, psc->CreateConstString("color"), psc->CreateString(colorStr));
    }
    if (tf.IsFontListSet())
    {
        pobj->SetMember(fn.Env, psc->CreateConstString("fontFamily"), psc->CreateString(tf.GetFontList()));
    }
    if (tf.IsFontSizeSet())
    {
        pobj->SetMember(fn.Env, psc->CreateConstString("fontSize"), tf.GetFontSize());
    }
    if (tf.IsItalicSet())
    {
        pobj->SetMember(fn.Env, psc->CreateConstString("fontStyle"),
            tf.IsItalic() ? psc->CreateConstString("italic") : psc->CreateConstString("normal"));
    }
    if (tf.IsBoldSet())
    {
        pobj->SetMember(fn.Env, psc->CreateConstString("fontWeight"),
            tf.IsBold() ? psc->CreateConstString("bold") : psc->CreateConstString("normal"));
    }
    if (tf.IsKerningSet())
    {
        pobj->SetMember(fn.Env, psc->CreateConstString("kerning"),
            tf.IsKerning() ? psc->CreateConstString("true") : psc->CreateConstString("false"));
    }
    if (tf.IsLetterSpacingSet())
    {
        pobj->SetMember(fn.Env, psc->CreateConstString("letterSpacing"), tf.GetLetterSpacing());
    }
    if (pf.IsLeftMarginSet())
    {
        pobj->SetMember(fn.Env, psc->CreateConstString("marginLeft"), (GASNumber)(SInt)pf.GetLeftMargin());
    }
    if (pf.IsRightMarginSet())
    {
        pobj->SetMember(fn.Env, psc->CreateConstString("marginRight"), (GASNumber)(SInt)pf.GetRightMargin());
    }
    if (pf.IsAlignmentSet())
    {
        pobj->SetMember(fn.Env, psc->CreateConstString("textAlign"),
            pf.IsLeftAlignment() ? psc->CreateConstString("left") :
            pf.IsCenterAlignment() ? psc->CreateConstString("center") :
            pf.IsRightAlignment() ? psc->CreateConstString("right") :
            psc->CreateConstString("justify"));
    }
    if (tf.IsUnderlineSet())
    {
        pobj->SetMember(fn.Env, psc->CreateConstString("textDecoration"),
            tf.IsUnderline() ? psc->CreateConstString("underline") : psc->CreateConstString("none"));
    }
    if (pf.IsIndentSet())
    {
        pobj->SetMember(fn.Env, psc->CreateConstString("textIndent"), (GASNumber)pf.GetIndent());
    }

    fn.Result->SetAsObject(pobj);
}
