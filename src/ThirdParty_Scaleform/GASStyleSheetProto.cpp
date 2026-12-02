// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GASStyleSheetProto.h"
#include "gfx/GFxTextFormat.h"
#include "GFxFileOpener.h"
#include "gfx/GFile.h"
#include "gfx/GFxPlayerImpl.h"

inline GPtr<GASObject> GASEnvironment::OperatorNew(const GASString &className, int nargs, int argsTopOff)
{
    return *OperatorNew(GetGC()->pGlobal, className, nargs, argsTopOff);
}

extern const char DAT_00B50920[];

// FUNCTION: 0x009AC310
void GASStyleSheetProto::clear(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, StyleSheet, DAT_00B50920);
    GASStyleSheetObject *object = static_cast<GASStyleSheetObject *>(fn.ThisPtr);
    if (object)
        object->GetTextStyleManager()->ClearStyles();
}

// FUNCTION: 0x009AC350
void GASStyleSheetProto::parseCSS(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, StyleSheet, DAT_00B50920);
    GASStyleSheetObject *object = static_cast<GASStyleSheetObject *>(fn.ThisPtr);
    if (object)
    {
        if (fn.NArgs < 1)
        {
            fn.Result->SetBool(false);
            return;
        }
        GASValue value(fn.Arg(0));
        const GASString text = value.ToString(fn.Env);
        fn.Result->SetBool(object->GetTextStyleManager()->ParseCSS(text.ToCStr(), text.GetSize()));
    }
}

// FUNCTION: 0x009AC6A0
void GASStyleSheetProto::getStyle(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, StyleSheet, "StyleSheet");
    GASStyleSheetObject *pthis = (GASStyleSheetObject *)fn.ThisPtr;
    if (!pthis)
        return;

    if (fn.NArgs < 1)
    {
        fn.Result->SetNull();
        return;
    }

    GASString styleName = fn.Arg(0).ToString(fn.Env);
    const GFxTextStyle *pstyle = NULL;
    if (styleName.GetSize() > 0 && styleName.ToCStr()[0] == '.')
        pstyle = pthis->GetTextStyleManager()->GetStyle(GFxTextStyleKey::CSS_Class, styleName.ToCStr() + 1,
                                                        styleName.GetSize() - 1);
    else
        pstyle =
            pthis->GetTextStyleManager()->GetStyle(GFxTextStyleKey::CSS_Tag, styleName.ToCStr(), styleName.GetSize());

    if (!pstyle)
    {
        fn.Result->SetNull();
        return;
    }

    GPtr<GASObject> pobj = *new GASObject(fn.Env);
    GASStringContext *psc = fn.Env->GetSC();
    const GFxTextFormat &tf = pstyle->TextFormat;
    const GFxTextParagraphFormat &pf = pstyle->ParagraphFormat;

    if (tf.IsColorSet())
    {
        GFxString colorStr;
        colorStr.AppendChar('#');
        GColor c = tf.GetColor();
        const char *hex = "0123456789ABCDEF";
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
                        pf.IsLeftAlignment()     ? psc->CreateConstString("left")
                        : pf.IsCenterAlignment() ? psc->CreateConstString("center")
                        : pf.IsRightAlignment()  ? psc->CreateConstString("right")
                                                 : psc->CreateConstString("justify"));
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

// FUNCTION: 0x009AD2E0
void GASStyleSheetProto::load(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, StyleSheet, DAT_00B50920);
    GASStyleSheetObject *pthis = static_cast<GASStyleSheetObject *>(fn.ThisPtr);
    if (!pthis)
        return;
    if (fn.NArgs == 0)
    {
        fn.Result->SetBool(false);
        return;
    }
    GASString urlStr = fn.Arg(0).ToString(fn.Env);
    GPtr<GFxASCSSFileLoader> pcssloader = *new GFxCSSFileLoaderAndParserImpl();
    fn.Env->GetMovieRoot()->AddCssLoadQueueEntry(pthis, pcssloader, urlStr.ToCStr());
    fn.Result->SetBool(true);
}

// FUNCTION: 0x009ADC30
void GASStyleSheetProto::transform(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, StyleSheet, "StyleSheet");
    GASStyleSheetObject *pthis = (GASStyleSheetObject *)fn.ThisPtr;
    if (!pthis)
        return;

    if (fn.NArgs < 1)
        return;

    GASObject *pobj = fn.Arg(0).ToObject(fn.Env);
    if (!pobj)
        return;

    GPtr<GASObject> ptf = fn.Env->OperatorNew(fn.Env->GetBuiltin(GASBuiltin_TextFormat));

    CSSTextFormatLoader loader(fn.Env, static_cast<GASTextFormatObject *>(ptf.GetPtr()));
    pobj->VisitMembers(fn.Env->GetSC(), &loader, 0);
    fn.Result->SetAsObject(ptf);
}

// FUNCTION: 0x009AC5E0
GFxCSSFileLoaderAndParserImpl::GFxCSSFileLoaderAndParserImpl() : Encoding(UTF8), pData(0), FileSize(0)
{
}

// FUNCTION: 0x009ADD10 GFxCSSFileLoaderAndParserImpl::`scalar deleting destructor'

// FUNCTION: 0x009AC610
GFxCSSFileLoaderAndParserImpl::~GFxCSSFileLoaderAndParserImpl()
{
    if (pData)
        GFREE(pData);
}

// FUNCTION: 0x009AC640
void GFxCSSFileLoaderAndParserImpl::Load(const char *filename, GFxFileOpener *pfo)
{
    GPtr<GFile> pfile = *pfo->OpenFile(filename);
    if (pfile)
    {
        if (pfile->IsValid())
        {
            FileSize = pfile->GetLength();
            if (FileSize)
            {
                pData = (UByte *)GALLOC(FileSize);
                pfile->Read(pData, FileSize);
            }
        }
    }
}

// FUNCTION: 0x009ADFE0
void GFxCSSFileLoaderAndParserImpl::Init(GASEnvironment *penv, GASObject *ptarget)
{
    GASStyleSheetObject *pstyle = static_cast<GASStyleSheetObject *>(ptarget);
    if (!pData)
    {
        pstyle->NotifyOnLoad(penv, false);
        return;
    }
    int len = FileSize;
    const void *pbuff = pData;
    UInt16 *pwide = (UInt16 *)pData;
    if (pwide[0] == 0xFEFF)
    {
        pwide++;
        pbuff = pwide;
        len = len / 2 - 1;
        Encoding = UTF16;
        for (int i = 0; i < len; i++)
            pwide[i] = GByteUtil::LEToSystem(pwide[i]);
    }
    else if (pwide[0] == 0xFFFE)
    {
        pwide++;
        len = len / 2 - 1;
        pbuff = pwide;
        Encoding = UTF16;
        for (int i = 0; i < len; i++)
            pwide[i] = GByteUtil::BEToSystem(pwide[i]);
    }
    else if (len > 2 && pData[0] == 0xEF && pData[1] == 0xBB && pData[2] == 0xBF)
    {
        pbuff = (const UByte *)pbuff + 3;
        len -= 3;
    }
    bool ret;
    switch (Encoding)
    {
    case UTF16:
        ret = pstyle->GetTextStyleManager()->ParseCSS((const wchar_t *)pbuff, len);
        break;
    default:
        ret = pstyle->GetTextStyleManager()->ParseCSS((const char *)pbuff, len);
    }
    GFREE(pData);
    pData = 0;
    pstyle->NotifyOnLoad(penv, ret);
}
