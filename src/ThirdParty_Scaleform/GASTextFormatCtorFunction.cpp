// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxTextFormat.h"

// new TextFormat(font, size, color, bold, italic, underline, url, target, align,
// leftMargin, rightMargin, indent, leading): each given argument sets its member.
// FUNCTION: 0x009A3150
void GASTextFormatCtorFunction::GlobalCtor(const GASFnCall &fn)
{
    GPtr<GASTextFormatObject> format;
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextFormat &&
        !fn.ThisPtr->IsBuiltinPrototype())
        format = static_cast<GASTextFormatObject *>(fn.ThisPtr);
    else
        format = *new GASTextFormatObject(fn.Env);

    if (fn.NArgs >= 1)
    {
        GASStringContext *psc = fn.Env->GetSC();
        format->SetMember(fn.Env, psc->CreateConstString("font"), GASValue(fn.Arg(0).ToString(fn.Env)));
        if (fn.NArgs >= 2)
        {
            format->SetMember(fn.Env, psc->CreateConstString("size"), GASValue(fn.Arg(1).ToNumber(fn.Env)));
            if (fn.NArgs >= 3)
            {
                format->SetMember(fn.Env, psc->CreateConstString("color"), GASValue(fn.Arg(2).ToNumber(fn.Env)));
                if (fn.NArgs >= 4)
                {
                    format->SetMember(fn.Env, psc->CreateConstString("bold"), GASValue(fn.Arg(3).ToBool(fn.Env)));
                    if (fn.NArgs >= 5)
                    {
                        format->SetMember(fn.Env, psc->CreateConstString("italic"), GASValue(fn.Arg(4).ToBool(fn.Env)));
                        if (fn.NArgs >= 6)
                        {
                            format->SetMember(fn.Env, psc->CreateConstString("underline"),
                                              GASValue(fn.Arg(5).ToBool(fn.Env)));
                            if (fn.NArgs >= 7)
                            {
                                format->SetMember(fn.Env, psc->CreateConstString("url"),
                                                  GASValue(fn.Arg(6).ToString(fn.Env)));
                                if (fn.NArgs >= 8)
                                {
                                    format->SetMember(fn.Env, psc->CreateConstString("target"),
                                                      GASValue(fn.Arg(7).ToString(fn.Env)));
                                    if (fn.NArgs >= 9)
                                    {
                                        format->SetMember(fn.Env, psc->CreateConstString("align"),
                                                          GASValue(fn.Arg(8).ToString(fn.Env)));
                                        if (fn.NArgs >= 10)
                                        {
                                            format->SetMember(fn.Env, psc->CreateConstString("leftMargin"),
                                                              GASValue(fn.Arg(9).ToNumber(fn.Env)));
                                            if (fn.NArgs >= 11)
                                            {
                                                format->SetMember(fn.Env, psc->CreateConstString("rightMargin"),
                                                                  GASValue(fn.Arg(10).ToNumber(fn.Env)));
                                                if (fn.NArgs >= 12)
                                                {
                                                    format->SetMember(fn.Env, psc->CreateConstString("indent"),
                                                                      GASValue(fn.Arg(11).ToNumber(fn.Env)));
                                                    if (fn.NArgs >= 13)
                                                        format->SetMember(fn.Env, psc->CreateConstString("leading"),
                                                                          GASValue(fn.Arg(12).ToNumber(fn.Env)));
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    fn.Result->SetAsObject(format);
}

// FUNCTION: 0x009A3F50
GASTextFormatCtorFunction::GASTextFormatCtorFunction(GASStringContext *) : GASCFunctionObject(GlobalCtor)
{
}

// FUNCTION: 0x009A3F70
GASObject *GASTextFormatCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASTextFormatObject(penv);
}
