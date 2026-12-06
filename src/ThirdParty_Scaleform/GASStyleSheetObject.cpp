// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GASStyleSheetProto.h"
#include "gfx/GFxAsBroadcaster.h"
#include "gfx/GFxTextFormat.h"
#include "GFxFileOpener.h"
#include "gfx/GFile.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxArray.h"
#include "gfx/GASStyleSheetCtorFunction.h"
#include "gfx/GFxText.h"

inline GPtr<GASObject> GASEnvironment::OperatorNew(const GASString &className, int nargs, int argsTopOff)
{
    return *OperatorNew(GetGC()->pGlobal, className, nargs, argsTopOff);
}

extern const GASNameFunction g_gasStyleSheetFunctionTable[];

extern const char g_gasStyleSheetWhiteSpace[];

// FUNCTION: 0x009AC2F0 GFxTextParagraphFormat::IsLeftAlignment

// FUNCTION: 0x009AC310
void GASStyleSheetProto::clear(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, StyleSheet, g_gasStyleSheetWhiteSpace);
    GASStyleSheetObject *object = static_cast<GASStyleSheetObject *>(fn.ThisPtr);
    if (object)
        object->GetTextStyleManager()->ClearStyles();
}

// FUNCTION: 0x009AC350
void GASStyleSheetProto::parseCSS(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, StyleSheet, g_gasStyleSheetWhiteSpace);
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

// FUNCTION: 0x009AC540 GASPrototype<GASStyleSheetObject,GASEnvironment>::SetConstructor

// FUNCTION: 0x009AC5E0
GFxCSSFileLoaderAndParserImpl::GFxCSSFileLoaderAndParserImpl() : Encoding(UTF8), pData(0), FileSize(0)
{
}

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
        pobj->SetMember(fn.Env, psc->CreateString("color"), psc->CreateString(colorStr));
    }
    if (tf.IsFontListSet())
    {
        pobj->SetMember(fn.Env, psc->CreateString("fontFamily"), psc->CreateString(tf.GetFontList()));
    }
    if (tf.IsFontSizeSet())
    {
        pobj->SetMember(fn.Env, psc->CreateString("fontSize"), tf.GetFontSize());
    }
    if (tf.IsItalicSet())
    {
        pobj->SetMember(fn.Env, psc->CreateString("fontStyle"),
                        tf.IsItalic() ? psc->CreateString("italic") : psc->CreateString("normal"));
    }
    if (tf.IsBoldSet())
    {
        pobj->SetMember(fn.Env, psc->CreateString("fontWeight"),
                        tf.IsBold() ? psc->CreateString("bold") : psc->CreateString("normal"));
    }
    if (tf.IsKerningSet())
    {
        pobj->SetMember(fn.Env, psc->CreateString("kerning"),
                        tf.IsKerning() ? psc->CreateString("true") : psc->CreateString("false"));
    }
    if (tf.IsLetterSpacingSet())
    {
        pobj->SetMember(fn.Env, psc->CreateString("letterSpacing"), tf.GetLetterSpacing());
    }
    if (pf.IsLeftMarginSet())
    {
        pobj->SetMember(fn.Env, psc->CreateString("marginLeft"), (GASNumber)(SInt)pf.GetLeftMargin());
    }
    if (pf.IsRightMarginSet())
    {
        pobj->SetMember(fn.Env, psc->CreateString("marginRight"), (GASNumber)(SInt)pf.GetRightMargin());
    }
    if (pf.IsAlignmentSet())
    {
        pobj->SetMember(fn.Env, psc->CreateString("textAlign"),
                        pf.IsLeftAlignment()     ? psc->CreateString("left")
                        : pf.IsCenterAlignment() ? psc->CreateString("center")
                        : pf.IsRightAlignment()  ? psc->CreateString("right")
                                                 : psc->CreateString("justify"));
    }
    if (tf.IsUnderlineSet())
    {
        pobj->SetMember(fn.Env, psc->CreateString("textDecoration"),
                        tf.IsUnderline() ? psc->CreateString("underline") : psc->CreateString("none"));
    }
    if (pf.IsIndentSet())
    {
        pobj->SetMember(fn.Env, psc->CreateString("textIndent"), (GASNumber)pf.GetIndent());
    }

    fn.Result->SetAsObject(pobj);
}

// FUNCTION: 0x009AD2E0
void GASStyleSheetProto::load(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, StyleSheet, g_gasStyleSheetWhiteSpace);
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

// FUNCTION: 0x009AD3E0
void CSSStringBuilder::Visit(const GASString &name, const GASValue &val, UByte flags)
{
    GUNUSED(flags);
    if (name == "fontFamily")
        *pDest += "font-family";
    else if (name == "fontSize")
        *pDest += "font-size";
    else if (name == "fontStyle")
        *pDest += "font-style";
    else if (name == "fontWeight")
        *pDest += "font-weight";
    else if (name == "letterSpacing")
        *pDest += "letter-spacing";
    else if (name == "marginLeft")
        *pDest += "margin-left";
    else if (name == "marginRight")
        *pDest += "margin-right";
    else if (name == "textAlign")
        *pDest += "text-align";
    else if (name == "textDecoration")
        *pDest += "text-decoration";
    else if (name == "textIndent")
        *pDest += "text-indent";
    else
        *pDest += name.ToCStr();
    *pDest += ":";
    *pDest += val.ToString(pEnv).ToCStr();
    *pDest += ";";
}

// FUNCTION: 0x009AD560
void GASStyleSheetProto::setStyle(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, StyleSheet, g_gasStyleSheetWhiteSpace);
    GASStyleSheetObject *pthis = static_cast<GASStyleSheetObject *>(fn.ThisPtr);
    if (!pthis || fn.NArgs < 1)
        return;
    if (fn.NArgs >= 2 && !fn.Arg(1).IsNull())
    {
        GASString styleName = fn.Arg(0).ToString(fn.Env);
        GASObject *pobj = fn.Arg(1).ToObject(fn.Env);
        if (!pobj)
            return;
        GFxString css;
        css.AppendString(styleName.ToCStr());
        css.AppendChar('{');
        CSSStringBuilder visitor(fn.Env, &css);
        pobj->VisitMembers(fn.Env->GetSC(), &visitor, 0);
        css.AppendChar('}');
        pthis->GetTextStyleManager()->ParseCSS(css.ToCStr(), css.GetSize());
    }
    else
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

// FUNCTION: 0x009AD710
void CSSTextFormatLoader::Visit(const GASString &name, const GASValue &val, UByte flags)
{
    GUNUSED(flags);
    GASString valStr = val.ToString(pEnv);
    const char *pstr = valStr.ToCStr();
    char *pendptr = 0;
    UPInt len = valStr.GetSize();
    if (name == "color")
    {
        pTextFormatObj->TextFormat.SetColor32(strtol(pstr + 1, &pendptr, 16));
    }
    else if (name == "display")
    {
    }
    else if (name == "fontFamily")
        pTextFormatObj->TextFormat.SetFontList(pstr, len);
    else if (name == "fontSize")
        pTextFormatObj->TextFormat.SetFontSize((Float)strtod(pstr, &pendptr));
    else if (name == "fontStyle")
    {
        if (!strncmp("normal", pstr, len < 4 ? len : 4))
            pTextFormatObj->TextFormat.SetItalic(false);
        else if (!strncmp("italic", pstr, len < 9 ? len : 9))
            pTextFormatObj->TextFormat.SetItalic(true);
    }
    else if (name == "fontWeight")
    {
        if (!strncmp("normal", pstr, len < 6 ? len : 6))
            pTextFormatObj->TextFormat.SetBold(false);
        else if (!strncmp("bold", pstr, len < 4 ? len : 4))
            pTextFormatObj->TextFormat.SetBold(true);
    }
    else if (name == "kerning")
    {
        if (!strncmp("true", pstr, len < 4 ? len : 4))
            pTextFormatObj->TextFormat.SetKerning(false);
        else if (!strncmp("false", pstr, len < 5 ? len : 5))
            pTextFormatObj->TextFormat.SetKerning(true);
    }
    else if (name == "letterSpacing")
        pTextFormatObj->TextFormat.SetLetterSpacing((Float)strtod(pstr, &pendptr));
    else if (name == "marginLeft")
    {
        Float val = (Float)strtod(pstr, &pendptr);
        pTextFormatObj->ParagraphFormat.SetLeftMargin((UInt)val);
    }
    else if (name == "marginRight")
    {
        Float val = (Float)strtod(pstr, &pendptr);
        pTextFormatObj->ParagraphFormat.SetRightMargin((UInt)val);
    }
    else if (name == "textAlign")
    {
        if (!strncmp("left", pstr, len < 4 ? len : 4))
            pTextFormatObj->ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Left);
        else if (!strncmp("center", pstr, len < 6 ? len : 6))
            pTextFormatObj->ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Center);
        else if (!strncmp("right", pstr, len < 5 ? len : 5))
            pTextFormatObj->ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Right);
        else if (!strncmp("justify", pstr, len < 7 ? len : 7))
            pTextFormatObj->ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Justify);
    }
    else if (name == "textDecoration")
    {
        if (!strncmp("none", pstr, len < 4 ? len : 4))
            pTextFormatObj->TextFormat.SetUnderline(false);
        else if (!strncmp("underline", pstr, len < 9 ? len : 9))
            pTextFormatObj->TextFormat.SetUnderline(true);
    }
    else if (name == "textIndent")
    {
        Float val = (Float)strtod(pstr, &pendptr);
        pTextFormatObj->ParagraphFormat.SetIndent((SInt)val);
    }
}

const char g_gasStyleSheetWhiteSpace[] = "StyleSheet";

const GASNameFunction g_gasStyleSheetFunctionTable[] = {{"clear", &GASStyleSheetProto::clear},
                                                        {"getStyle", &GASStyleSheetProto::getStyle},
                                                        {"getStyleNames", &GASStyleSheetProto::getStyleNames},
                                                        {"load", &GASStyleSheetProto::load},
                                                        {"parseCSS", &GASStyleSheetProto::parseCSS},
                                                        {"setStyle", &GASStyleSheetProto::setStyle},
                                                        {"transform", &GASStyleSheetProto::transform},
                                                        {0, 0}};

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

// FUNCTION: 0x009ADD10 GFxCSSFileLoaderAndParserImpl::`scalar deleting destructor'

static __forceinline GPtr<GASArrayObject> NewArray(GASEnvironment *env, const GASString &name)
{
    return *static_cast<GASArrayObject *>(env->OperatorNew(env->GetGC()->pGlobal, name));
}

// FUNCTION: 0x009ADD30 std::ghash_set<std::ghash_node<GFxTextStyleKey,GFxTextStyle *,GFxTextStyleKey::HashFunctor>,std::ghash_node<GFxTextStyleKey,GFxTextStyle *,GFxTextStyleKey::HashFunctor>::node_hashf,std::ghash_node<GFxTextStyleKey,GFxTextStyle *,GFxTextStyleKey::HashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxTextStyleKey,GFxTextStyle *,GFxTextStyleKey::HashFunctor>,std::ghash_node<GFxTextStyleKey,GFxTextStyle *,GFxTextStyleKey::HashFunctor>::node_hashf> >::begin

// FUNCTION: 0x009ADD70
void GASStyleSheetProto::getStyleNames(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, StyleSheet, "StyleSheet");
    GASStyleSheetObject *pthis = (GASStyleSheetObject *)fn.ThisPtr;
    if (!pthis)
        return;

    GPtr<GASArrayObject> parr = NewArray(fn.Env, fn.Env->GetBuiltin(GASBuiltin_Array));
    GASStringContext *psc = fn.Env->GetSC();
    GFxString keystr;
    const GFxTextStyleManager::StyleHash &styles = pthis->GetTextStyleManager()->GetStyles();
    for (GFxTextStyleManager::StyleHash::const_iterator iter = styles.begin();
         iter != pthis->GetTextStyleManager()->GetStyles().end(); ++iter)
    {
        keystr.Clear();
        if (iter->first.Type == GFxTextStyleKey::CSS_Class)
            keystr.AppendChar('.');
        keystr += iter->first.Value;
        parr->PushBack(psc->CreateString(keystr));
    }
    fn.Result->SetAsObject(parr);
}

// FUNCTION: 0x009ADF20
void GASStyleSheetObject::NotifyOnLoad(GASEnvironment *penv, bool success)
{
    penv->Push(success);
    GASAsBroadcaster::BroadcastMessage(penv, this, penv->CreateConstString("onLoad"), 1, penv->GetTopIndex());
    penv->Drop1();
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

// Returns Object_StyleSheet (0x1F) for GASStyleSheetObject (GASObjectInterface
// slot 2).
// FUNCTION: 0x009AE0D0
GASObjectInterface::ObjectType GASStyleSheetObject::GetObjectType() const
{
    return Object_StyleSheet;
}

// FUNCTION: 0x009AE0F0 GASStyleSheetObject::~GASStyleSheetObject

// FUNCTION: 0x009AE150
GASStyleSheetObject::GASStyleSheetObject(GASEnvironment *penv)
{
    GASStringContext *psc = penv->GetSC();
    Set__proto__(psc, penv->GetPrototype(GASBuiltin_StyleSheet));
    GASAsBroadcaster::Initialize(psc, this);
    GASAsBroadcaster::AddListener(penv, this, this);
}

// FUNCTION: 0x009AE1D0
void GASStyleSheetProto::GlobalCtor(const GASFnCall &fn)
{
    GPtr<GASStyleSheetObject> sheet;
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_StyleSheet &&
        !fn.ThisPtr->IsBuiltinPrototype())
        sheet = static_cast<GASStyleSheetObject *>(fn.ThisPtr);
    else
        sheet = *new GASStyleSheetObject(fn.Env);
    fn.Result->SetAsObject(sheet);
}

// FUNCTION: 0x009AE260 GASPrototype<GASStyleSheetObject,GASEnvironment>::GASPrototype
template GASPrototype<GASStyleSheetObject, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                         const GASFunctionRef &);

// FUNCTION: 0x009AE500
GASStyleSheetProto::GASStyleSheetProto(GASStringContext *psc, GASObject *pprototype, const GASFunctionRef &constructor)
    : GASPrototype<GASStyleSheetObject>(psc, pprototype, constructor)
{
    InitFunctionMembers(psc, g_gasStyleSheetFunctionTable, pprototype);
}

// FUNCTION: 0x009AE540
GASStyleSheetCtorFunction::GASStyleSheetCtorFunction(GASStringContext *)
    : GASCFunctionObject(GASStyleSheetProto::GlobalCtor)
{
}

// FUNCTION: 0x009AE560
GASObject *GASStyleSheetCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASStyleSheetObject(penv);
}

// FUNCTION: 0x009AE590
GASFunctionRef GASStyleSheetCtorFunction::Register(GASGlobalContext *pgc)
{
    GASStringContext sc(pgc, 8);
    GASFunctionRef ctor(*new GASStyleSheetCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASStyleSheetProto(&sc, pgc->GetPrototype(GASBuiltin_Object), ctor);
    pgc->SetPrototype(GASBuiltin_StyleSheet, proto);
    GASFunctionRef textFieldCtor =
        static_cast<GASTextFieldProto *>(pgc->GetPrototype(GASBuiltin_TextField).GetPtr())->GetConstructor();
    textFieldCtor->SetMemberRaw(&sc, pgc->GetBuiltin(GASBuiltin_StyleSheet), GASValue(ctor));
    return ctor;
}

// FUNCTION: 0x009AC430 GASPrototype<GASStyleSheetObject,GASEnvironment>::InitFunctionMembers

// FUNCTION: 0x009AE370 GASPrototype<GASStyleSheetObject,GASEnvironment>::AddInterface
