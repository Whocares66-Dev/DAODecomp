// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxObject.h"
#include "gfx/GFxText.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxNumber.h"

// FUNCTION: 0x009223E0
GFxTextHighlightInfo GASTextFieldProto::ParseStyle(const GASFnCall& fn, UInt paramIndex, const GFxTextHighlightInfo& initialHInfo)
{
    GFxTextHighlightInfo hinfo = initialHInfo;
    if (fn.NArgs >= 1)
    {
        GPtr<GASObject> pobj = fn.Arg(paramIndex).ToObject(fn.Env);
        if (pobj)
        {
            GASValue val;
            if (pobj->GetMember(fn.Env, fn.Env->CreateConstString("textColor"), &val))
            {
                if (val.ToString(fn.Env) == "none")
                    hinfo.ClearTextColor();
                else
                {
                    GASNumber c = val.ToNumber(fn.Env);
                    if (!GASNumberUtil::IsNaN(c))
                        hinfo.SetTextColor(GColor((UInt32)c | 0xFF000000));
                }
            }
            if (pobj->GetMember(fn.Env, fn.Env->CreateConstString("backgroundColor"), &val))
            {
                if (val.ToString(fn.Env) == "none")
                    hinfo.ClearBackgroundColor();
                else
                {
                    GASNumber c = val.ToNumber(fn.Env);
                    if (!GASNumberUtil::IsNaN(c))
                        hinfo.SetBackgroundColor(GColor((UInt32)c | 0xFF000000));
                }
            }
            if (pobj->GetMember(fn.Env, fn.Env->CreateConstString("underlineColor"), &val))
            {
                if (val.ToString(fn.Env) == "none")
                    hinfo.ClearUnderlineColor();
                else
                {
                    GASNumber c = val.ToNumber(fn.Env);
                    if (!GASNumberUtil::IsNaN(c))
                        hinfo.SetUnderlineColor(GColor((UInt32)c | 0xFF000000));
                }
            }
            if (pobj->GetMember(fn.Env, fn.Env->CreateConstString("underlineStyle"), &val))
            {
                GASString str = val.ToString(fn.Env);
                if (str == "dotted")
                    hinfo.SetDottedUnderline();
                else if (str == "single")
                    hinfo.SetSingleUnderline();
                else if (str == "thick")
                    hinfo.SetThickUnderline();
                else if (str == "ditheredSingle")
                    hinfo.SetDitheredSingleUnderline();
                else if (str == "ditheredThick")
                    hinfo.SetDitheredThickUnderline();
                else
                    hinfo.ClearUnderlineStyle();
            }
        }
    }
    return hinfo;
}
