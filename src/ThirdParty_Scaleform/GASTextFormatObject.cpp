// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxTextFormat.h"
#include "gfx/GFxArray.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxFontManager.h"
#include "gfx/Text/GFxTextDocView.h"
#include "gfx/GFxPlayerImpl.h"

// FUNCTION: 0x009A1440 GASStringContext::CreateString

// FUNCTION: 0x009A1480 GASPrototype<GASTextFormatObject,GASEnvironment>::SetConstructor
template bool GASPrototype<GASTextFormatObject, GASEnvironment>::SetConstructor(GASStringContext *, const GASValue &);

// FUNCTION: 0x009A14F0
bool GASTextFormatObject::SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val,
                                    const GASPropFlags &flags)
{
    bool set = false;
    if (name == "align")
    {
        GASString str = val.ToString(penv);
        if (str == "left")
        {
            ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Left);
            set = true;
        }
        else if (str == "right")
        {
            ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Right);
            set = true;
        }
        else if (str == "center")
        {
            ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Center);
            set = true;
        }
        else if (str == "justify")
        {
            ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Justify);
            set = true;
        }
    }
    else
    {
        if (name == "blockIndent")
        {
            GASNumber num = val.ToNumber(penv);
            if (num < 0)
                num = 0;
            else if (num > 720)
                num = 720;
            ParagraphFormat.SetBlockIndent((UInt)num);
        }
        else if (name == "bold")
        {
            TextFormat.SetBold(val.ToBool(penv));
        }
        else if (name == "bullet")
        {
            ParagraphFormat.SetBullet(val.ToBool(penv));
        }
        else if (name == "color")
        {
            GASNumber num = val.ToNumber(penv);
            if (num >= 0)
                TextFormat.SetColor32((UInt32)num);
        }
        else if (name == "font")
        {
            TextFormat.SetFontList(val.ToString(penv).ToCStr());
        }
        else if (name == "indent")
        {
            GASNumber num = val.ToNumber(penv);
            if (num < -720)
                num = -720;
            else if (num > 720)
                num = 720;
            ParagraphFormat.SetIndent((SInt)num);
        }
        else if (name == "italic")
        {
            TextFormat.SetItalic(val.ToBool(penv));
        }
        else if (name == "leading")
        {
            GASNumber num = val.ToNumber(penv);
            if (num < -720)
                num = -720;
            else if (num > 720)
                num = 720;
            ParagraphFormat.SetLeading((SInt)num);
        }
        else if (name == "leftMargin")
        {
            GASNumber num = val.ToNumber(penv);
            if (num < 0)
                num = 0;
            else if (num > 720)
                num = 720;
            ParagraphFormat.SetLeftMargin((UInt)num);
        }
        else if (name == "rightMargin")
        {
            GASNumber num = val.ToNumber(penv);
            if (num < 0)
                num = 0;
            else if (num > 720)
                num = 720;
            ParagraphFormat.SetRightMargin((UInt)num);
        }
        else if (name == "size")
        {
            GASNumber num = val.ToNumber(penv);
            if (num >= 0)
            {
                if (num < 128)
                    TextFormat.SetFontSize((Float)(UInt)num);
                else
                    TextFormat.SetFontSize(127.0f);
            }
        }
        else if (name == "tabStops")
        {
            if (val.IsObject() && val.ToObject(penv)->GetObjectType() == Object_Array)
            {
                GASArrayObject *parr = static_cast<GASArrayObject *>(val.ToObject(penv));
                ParagraphFormat.SetTabStopsNum(parr->GetSize());
                for (int i = 0, n = parr->GetSize(); i < n; ++i)
                {
                    UInt ts = (UInt)parr->GetElementPtr(i)->ToNumber(penv);
                    parr->SetElement(i, GASValue((GASNumber)ts));
                    ParagraphFormat.SetTabStopsElement(i, ts);
                }
                return GASObject::SetMember(penv, name, GASValue(parr), flags);
            }
        }
        else if (name == "underline")
        {
            TextFormat.SetUnderline(val.ToBool(penv));
        }
        else if (name == "url")
        {
            TextFormat.SetUrl(val.ToString(penv).ToCStr());
        }
        else if (name == "target")
        {
        }
        else
        {
            if (penv->GetVersion() >= 8)
            {
                if (name == "letterSpacing")
                {
                    GASNumber num = val.ToNumber(penv);
                    if (num < -720)
                        num = -720;
                    else if (num > 720)
                        num = 720;
                    TextFormat.SetLetterSpacing((Float)num);
                }
                else if (name == "kerning")
                {
                    TextFormat.SetKerning(val.ToBool(penv));
                }
            }
            if (penv->CheckExtensions())
            {
                if (name == "alpha")
                {
                    GASNumber num = val.ToNumber(penv);
                    if (num < 0)
                        num = 0;
                    else if (num > 100)
                        num = 100;
                    TextFormat.SetAlpha((UInt8)(num * 255.0 / 100.0));
                }
            }
        }
        set = true;
    }
    if (set)
        return GASObject::SetMember(penv, name, val, flags);
    return false;
}

// Emits GASTextFormatObject::GetObjectType (returns Object_TextFormat = 0x1E,
// GASObjectInterface slot 2).
GASPrototype<GASTextFormatObject> *Emit_GASTextFormatObject(GASStringContext *psc, GASObject *pprototype)
{
    return new GASPrototype<GASTextFormatObject>(psc, pprototype);
}

// FUNCTION: 0x009A1CB0
void GASTextFormatObject::SetParagraphFormat(GASStringContext *psc, const GFxTextParagraphFormat &paraFmt)
{
    ParagraphFormat = paraFmt;
    GASValue nullValue(GASValue::NULLTYPE);

    if (paraFmt.IsAlignmentSet())
    {
        const char *palign = "left";
        switch (paraFmt.GetAlignment())
        {
        case GFxTextParagraphFormat::Align_Right:
            palign = "right";
            break;
        case GFxTextParagraphFormat::Align_Justify:
            palign = "justify";
            break;
        case GFxTextParagraphFormat::Align_Center:
            palign = "center";
            break;
        }
        SetConstMemberRaw(psc, "align", GASValue(psc->CreateString(palign)));
    }
    else
        SetConstMemberRaw(psc, "align", nullValue);
    SetConstMemberRaw(psc, "bullet", paraFmt.IsBulletSet() ? GASValue(paraFmt.IsBullet()) : nullValue);
    SetConstMemberRaw(psc, "blockIndent",
                      paraFmt.IsBlockIndentSet() ? GASValue(GASNumber(paraFmt.GetBlockIndent())) : nullValue);
    SetConstMemberRaw(psc, "indent", paraFmt.IsIndentSet() ? GASValue(GASNumber(paraFmt.GetIndent())) : nullValue);
    SetConstMemberRaw(psc, "leading", paraFmt.IsLeadingSet() ? GASValue(GASNumber(paraFmt.GetLeading())) : nullValue);
    SetConstMemberRaw(psc, "leftMargin",
                      paraFmt.IsLeftMarginSet() ? GASValue(GASNumber(paraFmt.GetLeftMargin())) : nullValue);
    SetConstMemberRaw(psc, "rightMargin",
                      paraFmt.IsRightMarginSet() ? GASValue(GASNumber(paraFmt.GetRightMargin())) : nullValue);
    if (paraFmt.IsTabStopsSet())
    {
        UInt tabStopsNum = 0;
        const UInt *ptabStops = paraFmt.GetTabStops(&tabStopsNum);
        GPtr<GASArrayObject> parr = *new GASArrayObject(psc);
        parr->Resize(tabStopsNum);
        for (UInt i = 0; i < tabStopsNum; ++i)
            parr->SetElement(i, GASValue(GASNumber(ptabStops[i])));
        SetConstMemberRaw(psc, "tabStops", GASValue(parr.GetPtr()));
    }
    else
        SetConstMemberRaw(psc, "tabStops", nullValue);
}

// Computes text field dimensions and font ascent and descent for the supplied
// text format.
// From src/ThirdParty_Scaleform/0x009A20C0_FUN_009A20C0.cpp
// FUNCTION: 0x009A20C0
void GASTextFormatProto::GetTextExtent(const GASFnCall &fn)
{
    fn.Result->SetUndefined();
    if (!fn.NArgs)
        return;
    if (!fn.CheckThisPtr(GASObjectInterface::Object_TextFormat))
    {
        fn.ThisPtrError("TextFormat", 0, 0);
        return;
    }

    GASTextFormatObject *format = static_cast<GASTextFormatObject *>(fn.ThisPtr);
    GFxASCharacter *target = fn.Env->GetTarget();
    if (!target)
        return;
    target->AddRef();

    GASObject *result = new GASObject(fn.Env);
    {
        GASString text = fn.Arg(0).ToString(fn.Env);
        GFxTextDocView *doc =
            new GFxTextDocView(fn.Env->GetMovieRoot()->GetTextAllocator(), target->GetFontManager(), 0);
        doc->GetStyledText()->SetNewLine0D();
        doc->SetAutoSizeX();
        doc->SetAutoSizeY();

        {
            if (fn.Env->GetVersion() >= 7 && fn.NArgs >= 2)
            {
                GASNumber width = fn.Arg(1).ToNumber(fn.Env);
                doc->ClearAutoSizeX();
                doc->SetWordWrap();
                GRectF rect(0.0f, 0.0f, GSizeF(PixelsToTwips(static_cast<Float>(width)), 0.0f));
                doc->SetViewRect(rect);
            }
            doc->SetMultiline();

            GFxTextFormat textFormat;
            GFxTextParagraphFormat paragraphFormat;
            textFormat.InitByDefaultValues();
            paragraphFormat.InitByDefaultValues();
            textFormat = textFormat.Merge(format->TextFormat);
            paragraphFormat = paragraphFormat.Merge(format->ParagraphFormat);
            doc->SetDefaultTextFormat(textFormat);
            doc->SetDefaultParagraphFormat(paragraphFormat);
            doc->SetText(text.ToCStr());
            doc->Format();

            result->SetConstMemberRaw(fn.Env->GetSC(), "textFieldWidth", TwipsToPixels(doc->GetTextWidth() + 80.0));
            result->SetConstMemberRaw(fn.Env->GetSC(), "textFieldHeight", TwipsToPixels(doc->GetTextHeight() + 80.0));
            result->SetConstMemberRaw(fn.Env->GetSC(), "width",
                                      TwipsToPixels(static_cast<double>(doc->GetTextWidth())));
            result->SetConstMemberRaw(fn.Env->GetSC(), "height",
                                      TwipsToPixels(static_cast<double>(doc->GetTextHeight())));

            const bool italic = textFormat.IsItalic();
            const bool bold = textFormat.IsBold();
            const char *fontName = textFormat.GetFontName().ToCStr();
            unsigned flags = (bold ? GFxFont::FF_Bold : 0) | (italic ? GFxFont::FF_Italic : 0) | GFxFont::FF_DeviceFont;
            GFxFontHandle *font = doc->GetFontManager()->CreateFontHandle(fontName, flags, true, 0);
            GASNumber ascent = 0.0;
            GASNumber descent = 0.0;
            if (font)
            {
                ascent = font->GetFont()->GetAscent();
                descent = font->GetFont()->GetDescent();
            }
            if (ascent == 0.0)
                ascent = 960.0;
            if (descent == 0.0)
                descent = 1024.0 - ascent;

            const double size = PixelsToTwips(static_cast<double>(textFormat.GetFontSize())) * 0.0009765625;
            unsigned descentPixels = static_cast<unsigned>(TwipsToPixels(size * descent));
            unsigned ascentPixels = static_cast<unsigned>(TwipsToPixels(size * ascent));
            result->SetConstMemberRaw(fn.Env->GetSC(), "ascent", static_cast<GASNumber>(ascentPixels));
            result->SetConstMemberRaw(fn.Env->GetSC(), "descent", static_cast<GASNumber>(descentPixels));

            fn.Result->SetAsObject(result);
            if (font)
                font->Release();
        }
        doc->Release();
    }
    if (result)
        result->Release();
    target->Release();
}

// FUNCTION: 0x009A2710
void GASTextFormatObject::SetTextFormat(GASStringContext *psc, const GFxTextFormat &textFmt)
{
    TextFormat = textFmt;
    GASValue nullValue(GASValue::NULLTYPE);

    SetConstMemberRaw(psc, "bold", textFmt.IsBoldSet() ? GASValue(textFmt.IsBold()) : nullValue);
    SetConstMemberRaw(psc, "italic", textFmt.IsItalicSet() ? GASValue(textFmt.IsItalic()) : nullValue);
    SetConstMemberRaw(psc, "underline", textFmt.IsUnderlineSet() ? GASValue(textFmt.IsUnderline()) : nullValue);
    SetConstMemberRaw(psc, "size", textFmt.IsFontSizeSet() ? GASValue(textFmt.GetFontSize()) : nullValue);
    SetConstMemberRaw(psc, "font",
                      textFmt.IsFontListSet() ? GASValue(psc->CreateString(textFmt.GetFontList())) : nullValue);
    SetConstMemberRaw(psc, "color",
                      textFmt.IsColorSet() ? GASValue(GASNumber(textFmt.GetColor32() & 0xFFFFFFu)) : nullValue);
    SetConstMemberRaw(psc, "letterSpacing",
                      textFmt.IsLetterSpacingSet() ? GASValue(textFmt.GetLetterSpacing()) : nullValue);
    SetConstMemberRaw(psc, "kerning", textFmt.IsKerningSet() ? GASValue(textFmt.IsKerning()) : nullValue);
    SetConstMemberRaw(psc, "url", textFmt.IsUrlSet() ? GASValue(psc->CreateString(textFmt.GetUrl())) : nullValue);
    if (psc->pContext->CheckExtensions())
    {
        SetConstMemberRaw(psc, "alpha",
                          textFmt.IsColorSet() ? GASValue(GASNumber(textFmt.GetAlpha()) * 100.0 / 255.0) : nullValue);
    }
}

// FUNCTION: 0x009A2B70
GASTextFormatObject::GASTextFormatObject(GASStringContext *psc, GASObject *pprototype)
{
    Set__proto__(psc, pprototype);
}

// FUNCTION: 0x009A2C30 GASTextFormatObject::GetObjectType

// FUNCTION: 0x009A2C50 GASTextFormatObject::~GASTextFormatObject

// FUNCTION: 0x009A2CC0
GASTextFormatObject::GASTextFormatObject(GASEnvironment *penv)
{
    GASStringContext *psc = penv->GetSC();
    Set__proto__(psc, penv->GetPrototype(GASBuiltin_TextFormat));
    SetConstMemberRaw(psc, "align", GASValue(GASValue::NULLTYPE), GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(psc, "blockIndent", GASValue(GASValue::NULLTYPE), GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(psc, "bold", GASValue(GASValue::NULLTYPE), GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(psc, "bullet", GASValue(GASValue::NULLTYPE), GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(psc, "color", GASValue(GASValue::NULLTYPE), GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(psc, "font", GASValue(GASValue::NULLTYPE), GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(psc, "indent", GASValue(GASValue::NULLTYPE), GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(psc, "italic", GASValue(GASValue::NULLTYPE), GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(psc, "leading", GASValue(GASValue::NULLTYPE), GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(psc, "leftMargin", GASValue(GASValue::NULLTYPE), GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(psc, "rightMargin", GASValue(GASValue::NULLTYPE), GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(psc, "size", GASValue(GASValue::NULLTYPE), GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(psc, "tabStops", GASValue(GASValue::NULLTYPE), GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(psc, "target", GASValue(GASValue::NULLTYPE), GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(psc, "underline", GASValue(GASValue::NULLTYPE), GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(psc, "url", GASValue(GASValue::NULLTYPE), GASPropFlags::PropFlag_DontDelete);
    if (penv->GetVersion() >= 8)
    {
        SetConstMemberRaw(psc, "kerning", GASValue(GASValue::NULLTYPE), GASPropFlags::PropFlag_DontDelete);
        SetConstMemberRaw(psc, "letterSpacing", GASValue(GASValue::NULLTYPE), GASPropFlags::PropFlag_DontDelete);
    }
    if (penv->CheckExtensions())
        SetConstMemberRaw(psc, "alpha", GASValue(GASValue::NULLTYPE), GASPropFlags::PropFlag_DontDelete);
}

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

// FUNCTION: 0x009A39E0 GASPrototype<GASTextFormatObject,GASEnvironment>::GASPrototype
template GASPrototype<GASTextFormatObject, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                         const GASFunctionRef &);

// FUNCTION: 0x009A3C80 GASPrototype<GASTextFormatObject,GASEnvironment>::DoesImplement

const GASNameFunction GASTextFormatProto::FunctionTable[] = {{"getTextExtent", &GASTextFormatProto::GetTextExtent},
                                                             {0, 0}};

// FUNCTION: 0x009A3E80 GASPrototype<GASTextFormatObject,GASEnvironment>::~GASPrototype
template GASPrototype<GASTextFormatObject, GASEnvironment>::~GASPrototype();

// FUNCTION: 0x009A3F00
GASTextFormatProto::GASTextFormatProto(GASStringContext *psc, GASObject *pprototype, const GASFunctionRef &constructor)
    : GASPrototype<GASTextFormatObject>(psc, pprototype, constructor)
{
    InitFunctionMembers(psc, FunctionTable, pprototype);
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

// FUNCTION: 0x009A3FA0
GASFunctionRef GASTextFormatCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASTextFormatCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASTextFormatProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_TextFormat, proto);
    gc->pGlobal->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_TextFormat), GASValue(ctor));
    return ctor;
}

// FUNCTION: 0x009A3AC0 GASPrototype<GASTextFormatObject,GASEnvironment>::GetMemberRaw

// FUNCTION: 0x009A3D60 GASPrototype<GASTextFormatObject,GASEnvironment>::AddInterface
