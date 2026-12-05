// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxTextFormat.h"
#include "gfx/GFxArray.h"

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

// FUNCTION: 0x009A2C30 GASTextFormatObject::GetObjectType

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

// FUNCTION: 0x009A1480 GASPrototype<GASTextFormatObject,GASEnvironment>::SetConstructor
template bool GASPrototype<GASTextFormatObject, GASEnvironment>::SetConstructor(GASStringContext *, const GASValue &);

// FUNCTION: 0x009A3E80 GASPrototype<GASTextFormatObject,GASEnvironment>::~GASPrototype
template GASPrototype<GASTextFormatObject, GASEnvironment>::~GASPrototype();

// FUNCTION: 0x009A2B70
GASTextFormatObject::GASTextFormatObject(GASStringContext *psc, GASObject *pprototype)
{
    Set__proto__(psc, pprototype);
}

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

// FUNCTION: 0x009A39E0 GASPrototype<GASTextFormatObject,GASEnvironment>::GASPrototype
template GASPrototype<GASTextFormatObject, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                         const GASFunctionRef &);

// FUNCTION: 0x009A3F00
GASTextFormatProto::GASTextFormatProto(GASStringContext *psc, GASObject *pprototype, const GASFunctionRef &constructor)
    : GASPrototype<GASTextFormatObject>(psc, pprototype, constructor)
{
    InitFunctionMembers(psc, FunctionTable, pprototype);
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
// FUNCTION: 0x009A1440 GASStringContext::CreateString

// FUNCTION: 0x009A3C80 GASPrototype<GASTextFormatObject,GASEnvironment>::DoesImplement

const GASNameFunction GASTextFormatProto::FunctionTable[] = {{"getTextExtent", &GASTextFormatProto::GetTextExtent},
                                                             {0, 0}};
