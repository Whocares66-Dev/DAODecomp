// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GASStyleSheetProto.h"

extern const char DAT_00B50920[];

// NONMATCHING: 190 bytes differ; style-name release tail-merged across both paths, visitor setup order
// FUNCTION: 0x009AD560
void GASStyleSheetProto::setStyle(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, StyleSheet, DAT_00B50920);
    GASStyleSheetObject *pthis = static_cast<GASStyleSheetObject *>(fn.ThisPtr);
    if (!pthis || fn.NArgs < 1)
        return;
    if (fn.NArgs >= 2 && !fn.Arg(1).IsNull())
    {
        GASString styleName = fn.Arg(0).ToString(fn.Env);
        GASObject *pobj = fn.Arg(1).ToObject(fn.Env);
        if (pobj)
        {
            GFxString css;
            css.AppendString(styleName.ToCStr());
            css.AppendChar('{');
            CSSStringBuilder visitor(fn.Env, &css);
            pobj->VisitMembers(fn.Env->GetSC(), &visitor, 0);
            css.AppendChar('}');
            pthis->GetTextStyleManager()->ParseCSS(css.ToCStr(), css.GetSize());
        }
        return;
    }
    {
        GASString styleName = fn.Arg(0).ToString(fn.Env);
        if (styleName.GetSize() > 0)
        {
            if (styleName.ToCStr()[0] == '.')
                pthis->GetTextStyleManager()->ClearStyle(GFxTextStyleKey::CSS_Class, styleName.ToCStr());
            else
                pthis->GetTextStyleManager()->ClearStyle(GFxTextStyleKey::CSS_Tag, styleName.ToCStr());
        }
    }
}
