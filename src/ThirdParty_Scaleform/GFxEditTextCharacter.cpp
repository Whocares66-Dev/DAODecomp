// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
// The text field object of GFx 2.2.61 (exe 0x0091F890..0x0092F920), functions in exe order: the header-inline
// COMDATs it emits first, GFxEditTextCharacter and its definition, GASTextFieldObject, GASTextFieldProto and
// GASTextFieldCtorFunction, the text clipboard and key map.

#define GFXTEXTIMAGEDESC_OUT_OF_LINE
#include <wchar.h>
#include "gfx/GStd.h"
#include "gfx/GFunctions.h"
// GFxString: reference-counted UTF-8 strings, and GFxWStringBuffer, a growable
// wide-character buffer.
#include <ctype.h>
#include <wctype.h>
#include "GFxString.h"
#include "GStd.h"

#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxASString.h"
#include "gfx/GFxValue.h"

#include "gfx/Text/GFxStyledText.h"

#include "gfx/GRange.h"

#include "gfx/GUTF8Util.h"
#include "gfx/GFxEditTextCharacter.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxTextFormat.h"
#include "gfx/GFxIMEManager.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxBitmapData.h"
#include "gfx/GFxAsBroadcaster.h"
#include "gfx/GFxMovieDef.h"
#include "gfx/Text/GFxTextEditorKit.h"
#include "gfx/GASStyleSheetCtorFunction.h"

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)
#include <math.h>
#include <string.h>
#include "gfx/GASTextFieldCtorFunction.h"

template
    __declspec(noinline) void GTL::garray_base<GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone>,
                                               GTL::garray<GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> > >::
        insert(UPInt, const GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> &);

extern const unsigned short g_gfxTextAlignTable[6];

static __forceinline void SetTextFieldDirty(GFxEditTextCharacter *ch)
{
    GFxMovieRoot *root = ch->GetMovieRoot();
    if (root)
        root->SetDirtyFlag();
}

#include "gfx/GRenderer.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxShape.h"
#include "gfx/GFxShapeCharacterDef.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxFontResource.h"
#include "gfx/Text/GFxTextDocView.h"
#include "gfx/GFxRectangle.h"
#include "gfx/GFxMouse.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxArray.h"
#include "gfx/GASStyleSheetProto.h"
#include "gfx/Text/GFxStyleSheet.h"

struct GFxASCharacterComdatAccessor : public GFxASCharacter
{
    bool CallIsUsedAsMask() const
    {
        return GFxASCharacter::IsUsedAsMask();
    }

    static GeomDataType MakeGeomData()
    {
        return GeomDataType();
    }
};

#include <float.h>

unsigned int __cdecl gfc_sprintf(char *, unsigned int, const char *, ...);

#include "gfx/GFxText.h"
#include <new>
#include "gfx/GFxShapeWithStyles.h"

class GASStyleSheetObject;

const GASNameFunction g_gasTextFieldFunctionTable[] = {
    {"appendText", &GASTextFieldProto::appendText},
    {"appendHtml", &GASTextFieldProto::appendHtml},
    {"copyToClipboard", &GASTextFieldProto::copyToClipboard},
    {"cutToClipboard", &GASTextFieldProto::cutToClipboard},
    {"getCharBoundaries", &GASTextFieldProto::getCharBoundaries},
    {"getCharIndexAtPoint", &GASTextFieldProto::getCharIndexAtPoint},
    {"getExactCharBoundaries", &GASTextFieldProto::getExactCharBoundaries},
    {"getFirstCharInParagraph", &GASTextFieldProto::getFirstCharInParagraph},
    {"getIMECompositionStringStyle", &GASTextFieldProto::GetIMECompositionStringStyle},
    {"getLineIndexAtPoint", &GASTextFieldProto::getLineIndexAtPoint},
    {"getLineIndexOfChar", &GASTextFieldProto::getLineIndexOfChar},
    {"getLineOffset", &GASTextFieldProto::getLineOffset},
    {"getLineMetrics", &GASTextFieldProto::getLineMetrics},
    {"getLineText", &GASTextFieldProto::getLineText},
    {"getLineLength", &GASTextFieldProto::getLineLength},
    {"pasteFromClipboard", &GASTextFieldProto::pasteFromClipboard},
    {"setIMECompositionStringStyle", &GASTextFieldProto::SetIMECompositionStringStyle},
    {"setImageSubstitutions", &GASTextFieldProto::setImageSubstitutions},
    {"updateImageSubstitution", &GASTextFieldProto::updateImageSubstitution},
    {0, 0}};

GASNameFunction g_gasTextFieldCharacterFunctionTable[] = {{"getDepth", &GFxASCharacter::CharacterGetDepth},
                                                          {"getTextFormat", &GASTextFieldProto::getTextFormat},
                                                          {"getNewTextFormat", &GASTextFieldProto::getNewTextFormat},
                                                          {"setTextFormat", &GASTextFieldProto::setTextFormat},
                                                          {"setNewTextFormat", &GASTextFieldProto::setNewTextFormat},
                                                          {"replaceSel", &GASTextFieldProto::replaceSel},
                                                          {"replaceText", &GASTextFieldProto::replaceText},
                                                          {"removeTextField", &GASTextFieldProto::removeTextField},
                                                          {0, 0}};

// Allocates storage and initializes the Scaleform reference-count markers.
#include "GRefCountBaseImpl.h"

static __forceinline bool HasStyleSheet(const GFxEditTextCharacter &field)
{
    // The first member of the optional CSS holder is the stylesheet reference.
    return field.pCSS && field.pCSS->pASStyleSheet;
}

typedef GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor> WatchpointHashNode;

template <> void WatchpointHashNode::operator=(const WatchpointHashNode::node_ref &source);

#include "gfx/GFxFontManager.h"
#include "GFxFontManagerStates.h"
#include "GFxTextImageDesc.h"
#include "gfx/Text/GFxTextCore.h"

void EmitTextDocViewRemoveText(GFxTextDocView *doc, UPInt startPos, UPInt endPos)
{
    doc->RemoveText(startPos, endPos);
}

#include "gfx/GFxObjectProto.h"
#include "gfx/GFxTagLoaders.h"

extern const char *const g_gfxTagLoaderNames[3];

#include "GFxTextClipboard.h"
#include "gfx/GFxResourceHandle.h"
#include "GFxResource.h"
#include "gfx/GRefCount.h"
#include "GFxResourceData/DataInterface.h"
#include <windows.h>
#include "gfx/GFxShapeBase.h"
#include "gfx/GMath2D.h"
#include "gfx/GFxFontCacheManager.h"
#include "gfx/GFxTextLineBuffer.h"
#include "gfx/GArray.h"
#include "gfx/GFxRandom.h"

template __declspec(noinline) void GTL::garray_base<
    GFxTextLineBuffer::Line *, GTL::garray<GFxTextLineBuffer::Line *> >::insert(UPInt,
                                                                                GFxTextLineBuffer::Line *const &);

#ifdef GFC_BUILD_DEBUG

#endif

static __forceinline UInt HashFormatWords(const UInt (&words)[4], UInt size)
{
    const UByte *bytes = reinterpret_cast<const UByte *>(words);
    UInt hash = 5381;
    do
    {
        --size;
        hash = hash * 0x1003f + bytes[size];
    } while (size > 0);
    return hash;
}

struct Val8
{
    int unk0;
    GPtr<GRefCountBaseImpl> unk4;
};

typedef GASStringHash<Val8> MyHash;

#include "GFxTextKeyMap.h"

class GFxASCharacter;

#include "GFxTextFilter.h"
#include "gfx/GFxButton.h"
#include "gfx/GFxButtonCharacter.h"

// FUNCTION: 0x0091F890
int gfc_stricmp(const char *dest, const char *src)
{
    return _stricmp(dest, src);
}

// From src/ThirdParty_Scaleform/0x0091F8A0_gfc_wcslen.cpp
// FUNCTION: 0x0091F8A0
UPInt gfc_wcslen(const wchar_t *text)
{
    return wcslen(text);
}

// From src/ThirdParty_Scaleform/0x0091F8C0_GFxString_operator_equals.cpp
// FUNCTION: 0x0091F8C0 GFxString::operator==

// FUNCTION: 0x0091F910 GASString::~GASString

// FUNCTION: 0x0091F920 GASString::operator==
bool (GASString::*CompareActionString())(const char *) const
{
    return &GASString::operator==;
}

// FUNCTION: 0x0091F970 GASString::AssignNode

// FUNCTION: 0x0091F990 GASValue::~GASValue

// FUNCTION: 0x0091F9A0 GASValue::SetString

// FUNCTION: 0x0091F9D0 GASValue::SetNumber

// FUNCTION: 0x0091F9F0 GASValue::SetBool

// FUNCTION: 0x0091FA10 GASEnvironment::CreateConstString
GASString (GASEnvironment::*MakeConstActionString())(const char *) const
{
    return &GASEnvironment::CreateConstString;
}

// FUNCTION: 0x0091FA50 GASEnvironment::CreateString
GASString (GASEnvironment::*MakeActionString())(const GFxString &) const
{
    return &GASEnvironment::CreateString;
}

// FUNCTION: 0x0091FA80 GASStringContext::CreateConstString

// FUNCTION: 0x0091FAC0 GRange::ShrinkRange

// FUNCTION: 0x0091FAE0 GRange::Intersects

// FUNCTION: 0x0091FB10 GRange::CompareTo

// FUNCTION: 0x0091FB50 GFxTextFormat::IsUrlSet

// FUNCTION: 0x0091FB70 GFxTextIMEStyle::SetElement

// FUNCTION: 0x0091FBA0 GFxCharacter::GetMovieRoot

// FUNCTION: 0x0091FBC0 GFxCharacter::GetResourceMovieDef

// FUNCTION: 0x0091FBD0 GFxCharacter::GetFontManager

// FUNCTION: 0x0091FBE0 GFxCharacter::GetLevelMovie

// FUNCTION: 0x0091FBF0 GFxCharacter::GetASRootMovie

// FUNCTION: 0x0091FC00 GFxCharacter::OnEventLoad

// FUNCTION: 0x0091FC40 GFxCharacter::OnKeyEvent

// FUNCTION: 0x0091FC60 GFxCharacter::PropagateMouseEvent

// FUNCTION: 0x0091FC70 GFxCharacter::PropagateKeyEvent

GFxTextIMEStyle *GASTextFieldObject::GetIMECompositionStringStyles()
{
    if (pIMECompositionStringStyles)
        return pIMECompositionStringStyles;
    GASObject *protoVar = Get__proto__();
    if (protoVar && protoVar->GetObjectType() == GASObject::Object_TextFieldASObject)
    {
        GASTextFieldObject *textprotoVar = static_cast<GASTextFieldObject *>(protoVar);
        return textprotoVar->GetIMECompositionStringStyles();
    }
    return NULL;
}

// FUNCTION: 0x0091FC80 GFxASCharacter::IsUsedAsMask

// FUNCTION: 0x0091FC90 GFxASCharacter::SetBlendMode

// FUNCTION: 0x0091FCA0 GFxASCharacter::SetVisible

// FUNCTION: 0x0091FCD0 GFxASCharacter::GetVisible

// FUNCTION: 0x0091FCE0 GFxASCharacter::GetAcceptAnimMoves

// FUNCTION: 0x0091FCF0 GFxASCharacter::GetFocusRect

// FUNCTION: 0x0091FD20 GFxASCharacter::SetDisplayCallback

// FUNCTION: 0x0091FD40
void GFxASCharacter::DoDisplayCallback()
{
    if (pDisplayCallback)
        pDisplayCallback(DisplayCallbackUserPtr);
}

// FUNCTION: 0x0091FD60 GFxASCharacter::SetMemberRaw

// FUNCTION: 0x0091FD90 GFxASCharacter::GetMemberRaw

// FUNCTION: 0x0091FDC0
void GFxASCharacter::SetStateChangeFlags(UInt8 flags)
{
    StateChangeFlags = flags;
}

// FUNCTION: 0x0091FDD0
UInt8 GFxASCharacter::GetStateChangeFlags()
{
    return StateChangeFlags;
}

// FUNCTION: 0x0091FDE0
// Tests for infinities and NaNs by checking the binary64 exponent.
int FUN_0091FDE0(double number)
{
    union {
        double value;
        unsigned __int64 bits;
    } representation;
    representation.value = number;
    return (representation.bits & 0x7ff0000000000000ui64) == 0x7ff0000000000000ui64;
}

// FUNCTION: 0x0091FE10 GFxEditTextCharacter::SetDirtyFlag

// FUNCTION: 0x0091FE30 GFxEditTextCharacter::SetHtml

// FUNCTION: 0x0091FE50 GFxEditTextCharacter::SetPassword

// FUNCTION: 0x0091FE70 GFxEditTextCharacter::SetMouseWheelEnabled

void GASTextFieldObject::SetIMECompositionStringStyles(const GFxTextIMEStyle &imeStylesArg)
{
    if (!pIMECompositionStringStyles)
        pIMECompositionStringStyles = new GFxTextIMEStyle(imeStylesArg);
    else
        *pIMECompositionStringStyles = imeStylesArg;
}

// FUNCTION: 0x0091FE90 GFxTextIMEStyle::operator=

// FUNCTION: 0x0091FF20
static GFxTextIMEStyle::Category GFx_StringToIMEStyleCategory(const GASString &categoryStrArg)
{
    GFxTextIMEStyle::Category catVar = GFxTextIMEStyle::SC_MaxNum;
    if (categoryStrArg == "compositionSegment")
        catVar = GFxTextIMEStyle::SC_CompositionSegment;
    else if (categoryStrArg == "clauseSegment")
        catVar = GFxTextIMEStyle::SC_ClauseSegment;
    else if (categoryStrArg == "convertedSegment")
        catVar = GFxTextIMEStyle::SC_ConvertedSegment;
    else if (categoryStrArg == "phraseLengthAdj")
        catVar = GFxTextIMEStyle::SC_PhraseLengthAdj;
    else if (categoryStrArg == "lowConfSegment")
        catVar = GFxTextIMEStyle::SC_LowConfSegment;
    return catVar;
}

// FUNCTION: 0x0091FFB0
void GFxTextClipboard::ReleaseStyledText()
{
    if (pStyledText)
    {
        pStyledText->Release();
        pStyledText = NULL;
    }
}

// FUNCTION: 0x0091FFD0
void GFxTextClipboard::SetPlainText(const wchar_t *textArg, UPInt lenArg)
{
    PlainText.SetString(textArg, lenArg);
    OnTextStore(PlainText.ToWStr(), PlainText.GetLength());
}

void GFxTextClipboard::SetText(const GFxString &strArg)
{
    ReleaseStyledText();
    UPInt lenVar = strArg.GetLength();
    PlainText.Resize(lenVar + 1);
    GUTF8Util::DecodeString(PlainText.GetBuffer(), strArg.ToCStr(), (SPInt)lenVar);
    OnTextStore(PlainText.ToWStr(), PlainText.GetLength());
}

// FUNCTION: 0x00920010
void GFxTextClipboard::SetText(const wchar_t *textArg, UPInt lenArg)
{
    ReleaseStyledText();
    SetPlainText(textArg, lenArg);
}

// FUNCTION: 0x00920040
void GFxTextClipboard::SetStyledText(class GFxStyledText *styledTextArg)
{
    if (pStyledText)
        pStyledText->Release();
    pStyledText = styledTextArg;
    if (pStyledText)
        pStyledText->AddRef();
}

// FUNCTION: 0x00920070
void GFxTextClipboard::SetTextAndStyledText(const wchar_t *textArg, UPInt lenArg, class GFxStyledText *styledTextArg)
{
    SetText(textArg, lenArg);
    SetStyledText(styledTextArg);
}

// FUNCTION: 0x00920110 PixelsToTwips<float>

// FUNCTION: 0x00920150 std::find_lower_bound<KeyMapEntryComparator>

// FUNCTION: 0x009201A0 std::find_lower_bound<KeyCodeComparator>

class GFxStyledText *GFxTextClipboard::GetStyledText() const
{
    return pStyledText;
}

// FUNCTION: 0x009201F0 std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>::operator=

// FUNCTION: 0x00920240 GASString::operator=

// FUNCTION: 0x00920270 GASObjectInterface::SetConstMemberRaw

// FUNCTION: 0x009202F0 GASObjectInterface::SetConstMemberRaw

// FUNCTION: 0x00920370 GASObjectInterface::GetConstMemberRaw

// FUNCTION: 0x009203E0 GASObjectInterface::Get__constructor__

// FUNCTION: 0x00920440 GASObject::Set__proto__

// FUNCTION: 0x009204C0 GFxFontHandle::GFxFontHandle

// From src/ThirdParty_Scaleform/0x00920540_FUN_00920540.cpp
// FUNCTION: 0x00920540
inline __declspec(noinline) GFxTextImageDesc::GFxTextImageDesc() throw()
    : BaseLineX(0), BaseLineY(0), ScreenWidth(0), ScreenHeight(0)
{
}

// FUNCTION: 0x00920570 GFxTextParagraphFormat::GFxTextParagraphFormat
// FUNCTION: 0x009205B0 GFxTextParagraphFormat::~GFxTextParagraphFormat

// FUNCTION: 0x00920600 GFxStyledText::HTMLImageTagInfo::HTMLImageTagInfo

namespace
{
struct KeyMapEntryComparator
{
    int Compare(const GFxTextKeyMap::KeyMapEntry &p1Arg, const GFxTextKeyMap::KeyMapEntry &p2Arg) const
    {
        return (int)p1Arg.KeyCode - (int)p2Arg.KeyCode;
    }
};

struct KeyCodeComparator
{
    int Compare(const GFxTextKeyMap::KeyMapEntry &p1Arg, UInt keyCodeArg) const
    {
        return (int)p1Arg.KeyCode - (int)keyCodeArg;
    }
};

} // namespace

// The original calls this instantiation out of line (0x009261F0, instantiated in GFxEditTextCharacter.cpp);
// garray_base::insert is GINLINE for
// GFxButtonCharacterDef::Read (0x0096FAC0), which inlines it.
template __declspec(noinline) void GTL::garray_base<
    GFxTextKeyMap::KeyMapEntry, GTL::garray<GFxTextKeyMap::KeyMapEntry> >::insert(UPInt,
                                                                                  const GFxTextKeyMap::KeyMapEntry &);

// FUNCTION: 0x00920640 GFxTextDocView::DocumentListener::Editor_OnKey

// FUNCTION: 0x00920650 GFxTextDocView::DocumentListener::Editor_OnCharacter

// FUNCTION: 0x00920660 GFxTextDocView::RemoveText

// FUNCTION: 0x00920690 GASObject::DoesImplement

// FUNCTION: 0x009206A0 GASFunctionObject::GetObjectType

// From src/ThirdParty_Scaleform/0x009206B0_FUN_009206B0.cpp
// FUNCTION: 0x009206B0
bool GASCFunctionObject::IsNull() const
{
    return pFunction == 0;
}

// FUNCTION: 0x009206C0
GFxEditTextCharacterDef::~GFxEditTextCharacterDef()
{
}

// FUNCTION: 0x00920720 GFxEditTextCharacterDef::GetResourceTypeCode

// FUNCTION: 0x00920730 GFxEditTextCharacter::IsReadOnly

// Creates the document's editor kit on first use: read-only/selectable from the
// definition, the movie's text clipboard and key map, and the rich-clipboard
// flag.
// FUNCTION: 0x00920760
GFxTextEditorKit *GFxEditTextCharacter::CreateEditorKit()
{
    GFxTextEditorKit *kit = pDocument->GetEditorKit();
    if (kit == NULL)
    {
        kit = pDocument->CreateEditorKit();
        if (pDef->IsReadOnly())
            kit->SetReadOnly();
        if (pDef->IsSelectable())
            kit->SetSelectable();

        GPtr<GFxTextClipboard> clipboard = GetMovieRoot()->GetSharedImpl()->GetTextClipboard();
        kit->SetClipboard(clipboard);
        GPtr<GFxTextKeyMap> keyMap = GetMovieRoot()->GetSharedImpl()->GetTextKeyMap();
        kit->SetKeyMap(keyMap);

        if (DoesUseRichClipboard())
            kit->SetUseRichClipboard();
        else
            kit->ClearUseRichClipboard();
    }
    return kit;
}

// FUNCTION: 0x00920870
GFxEditTextCharacter::TextDocumentListener::TextDocumentListener()
    : DocumentListener(Mask_OnScroll | Mask_OnMaxScrollChanged | Mask_OnViewChanged)
{
    GFxEditTextCharacter *owner = reinterpret_cast<GFxEditTextCharacter *>(
        reinterpret_cast<char *>(this) - offsetof(GFxEditTextCharacter, TextDocListener));
    GPtr<GFxTranslator> translator = owner->GetMovieRoot()->GetTranslator();
    if (translator && translator->HandlesCustomWordWrapping())
        HandlersMask |= Mask_OnLineFormat;
}

// FUNCTION: 0x009208D0
void GFxEditTextCharacter::TextDocumentListener::View_OnChanged(GFxTextDocView &)
{
    GFxEditTextCharacter *owner = reinterpret_cast<GFxEditTextCharacter *>(
        reinterpret_cast<char *>(this) - offsetof(GFxEditTextCharacter, TextDocListener));
    owner->SetDirtyFlag();
}

// The translator wraps lines in pixels: the description is converted from twips
// (the character widths in place) and the proposed break copied back.
// FUNCTION: 0x009208F0
bool GFxEditTextCharacter::TextDocumentListener::View_OnLineFormat(GFxTextDocView &,
                                                                   GFxTextDocView::LineFormatDesc &desc)
{
    GFxEditTextCharacter *owner = reinterpret_cast<GFxEditTextCharacter *>(
        reinterpret_cast<char *>(this) - offsetof(GFxEditTextCharacter, TextDocListener));
    GPtr<GFxTranslator> ptranslator = owner->GetMovieRoot()->GetTranslator();
    if (ptranslator)
    {
        GFxTranslator::LineFormatDesc tdesc;
        tdesc.CurrentLineWidth = TwipsToPixels(desc.CurrentLineWidth);
        tdesc.DashSymbolWidth = TwipsToPixels(desc.DashSymbolWidth);
        tdesc.LineStartPos = desc.LineStartPos;
        tdesc.LineWidthBeforeWordWrap = TwipsToPixels(desc.LineWidthBeforeWordWrap);
        tdesc.NumCharsInLine = desc.NumCharsInLine;
        tdesc.pWidths = desc.pWidths;
        tdesc.pParaText = desc.pParaText;
        tdesc.ParaTextLen = desc.ParaTextLen;
        tdesc.ProposedWordWrapPoint = desc.ProposedWordWrapPoint;
        tdesc.VisibleRectWidth = TwipsToPixels(desc.VisibleRectWidth);
        tdesc.UseHyphenation = desc.UseHyphenation;
        for (UPInt i = 0; i < tdesc.NumCharsInLine; ++i)
            desc.pWidths[i] = TwipsToPixels(desc.pWidths[i]);
        if (ptranslator->OnWordWrapping(&tdesc))
        {
            desc.ProposedWordWrapPoint = tdesc.ProposedWordWrapPoint;
            desc.UseHyphenation = tdesc.UseHyphenation;
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00920A10
GFxString GFxEditTextCharacter::TextDocumentListener::GetCharacterPath()
{
    GFxString path;
    reinterpret_cast<GFxEditTextCharacter *>(reinterpret_cast<char *>(this) -
                                             offsetof(GFxEditTextCharacter, TextDocListener))
        ->GetAbsolutePath(&path);
    return path;
}

// FUNCTION: 0x00920A40 GFxEditTextCharacter::HasStyleSheet

// FUNCTION: 0x00920A60
void GFxEditTextCharacter::UpdateVariable()
{
    if (!VariableName.IsEmpty())
    {
        GASEnvironment *environment = GetASEnvironment();
        if (environment)
        {
            VariableVal.SetString(environment->CreateString(pDocument->GetText()));
            environment->SetVariable(VariableName, VariableVal);
        }
    }
}

// FUNCTION: 0x00920B20
void GASTextFieldProto::setTextFormat(const GASFnCall &fn)
{
    if (!fn.ThisPtr || fn.ThisPtr->GetObjectType() != GASObjectInterface::Object_TextField)
        return;
    GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
    if (!HasStyleSheet(*field))
    {
        if (fn.NArgs == 1)
        {
            GASObject *obj = fn.Arg(0).ToObject(fn.Env);
            if (obj && obj->GetObjectType() == GASObjectInterface::Object_TextFormat)
            {
                GASTextFormatObject *fmt = static_cast<GASTextFormatObject *>(obj);
                field->pDocument->SetTextFormat(fmt->TextFormat);
                field->pDocument->SetParagraphFormat(fmt->ParagraphFormat);
                field->SetDirtyFlag();
            }
        }
        else if (fn.NArgs == 2)
        {
            GASObject *obj = fn.Arg(1).ToObject(fn.Env);
            if (obj && obj->GetObjectType() == GASObjectInterface::Object_TextFormat)
            {
                GASTextFormatObject *fmt = static_cast<GASTextFormatObject *>(obj);
                field->pDocument->SetTextFormat(fmt->TextFormat, (UInt)fn.Arg(0).ToNumber(fn.Env));
                field->pDocument->SetParagraphFormat(fmt->ParagraphFormat, (UInt)fn.Arg(0).ToNumber(fn.Env));
                field->SetDirtyFlag();
            }
        }
        else if (fn.NArgs >= 3)
        {
            GASObject *obj = fn.Arg(2).ToObject(fn.Env);
            if (obj && obj->GetObjectType() == GASObjectInterface::Object_TextFormat)
            {
                GASTextFormatObject *fmt = static_cast<GASTextFormatObject *>(obj);
                UInt first = (UInt)fn.Arg(0).ToNumber(fn.Env);
                UInt last = (UInt)fn.Arg(1).ToNumber(fn.Env);
                if (first <= last)
                {
                    field->pDocument->SetTextFormat(fmt->TextFormat, first, last);
                    field->pDocument->SetParagraphFormat(fmt->ParagraphFormat, first, last);
                    field->SetDirtyFlag();
                }
            }
        }
    }
}

// FUNCTION: 0x00920DA0
void GASTextFieldProto::getNewTextFormat(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        const GFxTextFormat *textFormat = field->pDocument->GetDefaultTextFormat();
        const GFxTextParagraphFormat *paragraphFormat = field->pDocument->GetDefaultParagraphFormat();

        GPtr<GASTextFormatObject> format = *new GASTextFormatObject(fn.Env);
        if (textFormat)
            format->SetTextFormat(fn.Env->GetSC(), *textFormat);
        if (paragraphFormat)
            format->SetParagraphFormat(fn.Env->GetSC(), *paragraphFormat);
        fn.Result->SetAsObject(format);
    }
    else
        fn.Result->SetUndefined();
}

// FUNCTION: 0x00920E70
void GASTextFieldProto::replaceText(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (!HasStyleSheet(*field) && fn.NArgs >= 3)
        {
            GASNumber begin = fn.Arg(0).ToNumber(fn.Env);
            GASNumber end = fn.Arg(1).ToNumber(fn.Env);
            GASString text = fn.Arg(2).ToString(fn.Env);
            UInt length = text.GetLength();
            UPInt first = (UPInt)begin;
            UPInt last = (UPInt)end;
            if (first <= last)
            {
                const GFxTextFormat *textFormat;
                const GFxTextParagraphFormat *paragraphFormat;
                if (first >= field->pDocument->GetLength())
                {
                    textFormat = field->pDocument->GetDefaultTextFormat();
                    paragraphFormat = field->pDocument->GetDefaultParagraphFormat();
                }
                else
                {
                    field->pDocument->GetTextAndParagraphFormat(&textFormat, &paragraphFormat, first);
                }
                wchar_t buffer[1024];
                if (length < sizeof(buffer) / sizeof(buffer[0]))
                {
                    GUTF8Util::DecodeString(buffer, text.ToCStr());
                    field->pDocument->ReplaceText(buffer, first, last);
                }
                else
                {
                    wchar_t *decoded = static_cast<wchar_t *>(GALLOC((length + 1) * sizeof(wchar_t)));
                    GUTF8Util::DecodeString(decoded, text.ToCStr());
                    field->pDocument->ReplaceText(decoded, first, last);
                    GFREE(decoded);
                }
                if (field->pDocument->HasEditorKit())
                    field->pDocument->GetEditorKit()->SetCursorPos(first + length, false);
                if (paragraphFormat)
                    field->pDocument->SetParagraphFormat(*paragraphFormat, first, first + length);
                if (textFormat)
                    field->pDocument->SetTextFormat(*textFormat, first, first + length);
                field->SetDirtyFlag();
            }
        }
    }
}

// FUNCTION: 0x009210B0
void GASTextFieldProto::replaceSel(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (!HasStyleSheet(*field) && fn.NArgs >= 1 && field->pDocument->HasEditorKit())
        {
            GASString text = fn.Arg(0).ToString(fn.Env);

            const GFxTextFormat *textFormat = field->pDocument->GetDefaultTextFormat();
            const GFxTextParagraphFormat *paragraphFormat = field->pDocument->GetDefaultParagraphFormat();

            UInt length = text.GetLength();
            UPInt first = field->pDocument->GetEditorKit()->GetBeginSelection();
            UPInt last = field->pDocument->GetEditorKit()->GetEndSelection();
            wchar_t buffer[1024];
            if (length < sizeof(buffer) / sizeof(buffer[0]))
            {
                GUTF8Util::DecodeString(buffer, text.ToCStr());
                field->pDocument->ReplaceText(buffer, first, last);
            }
            else
            {
                wchar_t *bufferPtr = (wchar_t *)GALLOC((length + 1) * sizeof(wchar_t));
                GUTF8Util::DecodeString(bufferPtr, text.ToCStr());
                field->pDocument->ReplaceText(bufferPtr, first, last);
                GFREE(bufferPtr);
            }
            field->pDocument->GetEditorKit()->SetCursorPos(first + length, false);
            if (paragraphFormat)
                field->pDocument->SetParagraphFormat(*paragraphFormat, first, first + length);
            if (textFormat)
                field->pDocument->SetTextFormat(*textFormat, first, first + length);
            field->SetDirtyFlag();
        }
    }
}

// FUNCTION: 0x00921280
void GASTextFieldProto::appendText(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (!HasStyleSheet(*field) && fn.NArgs >= 1)
        {
            GASString text = fn.Arg(0).ToString(fn.Env);
            field->pDocument->AppendText(text.ToCStr());
            SetTextFieldDirty(field);
        }
    }
}

// FUNCTION: 0x00921330
void GASTextFieldProto::appendHtml(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (!HasStyleSheet(*field) && fn.NArgs >= 1)
        {
            GASString text = fn.Arg(0).ToString(fn.Env);
            field->pDocument->AppendHtml(text.ToCStr());
            SetTextFieldDirty(field);
        }
    }
}

// FUNCTION: 0x009213E0
void GASTextFieldProto::getCharIndexAtPoint(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 2)
        {
            GASNumber x = fn.Arg(0).ToNumber(fn.Env);
            GASNumber y = fn.Arg(1).ToNumber(fn.Env);
            UPInt index = field->pDocument->GetCharIndexAtPoint(Float(PixelsToTwips(x)), Float(PixelsToTwips(y)));
            if (!GTL::IsMax(index))
                fn.Result->SetNumber(GASNumber(index));
            else
                fn.Result->SetNumber(-1);
        }
    }
}

// FUNCTION: 0x009214E0
void GASTextFieldProto::getLineIndexAtPoint(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 2)
        {
            GASNumber x = fn.Arg(0).ToNumber(fn.Env);
            GASNumber y = fn.Arg(1).ToNumber(fn.Env);
            UInt index = field->pDocument->GetLineIndexAtPoint(Float(PixelsToTwips(x)), Float(PixelsToTwips(y)));
            if (!GTL::IsMax(index))
                fn.Result->SetNumber(GASNumber(index));
            else
                fn.Result->SetNumber(-1);
        }
    }
}

// FUNCTION: 0x009215E0
void GASTextFieldProto::getLineOffset(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 1)
        {
            SInt index = SInt(fn.Arg(0).ToNumber(fn.Env));
            if (index < 0)
                fn.Result->SetNumber(-1);
            else
            {
                UPInt offset = field->pDocument->GetLineOffset(UInt(index));
                if (!GTL::IsMax(offset))
                    fn.Result->SetNumber(GASNumber(offset));
                else
                    fn.Result->SetNumber(-1);
            }
        }
    }
}

// FUNCTION: 0x009216B0
void GASTextFieldProto::getLineLength(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 1)
        {
            SInt index = SInt(fn.Arg(0).ToNumber(fn.Env));
            if (index < 0)
                fn.Result->SetNumber(-1);
            else
            {
                UPInt length = field->pDocument->GetLineLength(UInt(index));
                if (!GTL::IsMax(length))
                    fn.Result->SetNumber(GASNumber(length));
                else
                    fn.Result->SetNumber(-1);
            }
        }
    }
}

// FUNCTION: 0x00921780
void GASTextFieldProto::getLineMetrics(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 1)
        {
            SInt index = SInt(fn.Arg(0).ToNumber(fn.Env));
            GFxTextDocView::LineMetrics metrics;
            if (index >= 0 && field->pDocument->GetLineMetrics(UInt(index), &metrics))
            {
                void *storage = GRefCountBaseImpl::operator new(sizeof(GASObject));
                GPtr<GASObject> object;
                object.GetRawRef() = storage ? ::new (storage) GASObject(fn.Env) : 0;
                {
                    GASValue metric(GASValue::NUMBER);
                    metric.NV.NumberValue = TwipsToPixels(static_cast<GASNumber>(metrics.Ascent));
                    object->SetConstMemberRaw(fn.Env->GetSC(), "ascent", metric);
                    if (metric.T.Type >= GASValue::STRING)
                        metric.DropRefs();

                    metric.T.Type = GASValue::NUMBER;
                    metric.NV.NumberValue = TwipsToPixels(static_cast<GASNumber>(metrics.Descent));
                    object->SetConstMemberRaw(fn.Env->GetSC(), "descent", metric);
                    if (metric.T.Type >= GASValue::STRING)
                        metric.DropRefs();

                    metric.T.Type = GASValue::NUMBER;
                    metric.NV.NumberValue = TwipsToPixels(static_cast<GASNumber>(metrics.Width));
                    object->SetConstMemberRaw(fn.Env->GetSC(), "width", metric);
                    if (metric.T.Type >= GASValue::STRING)
                        metric.DropRefs();

                    metric.T.Type = GASValue::NUMBER;
                    metric.NV.NumberValue = TwipsToPixels(static_cast<GASNumber>(metrics.Height));
                    object->SetConstMemberRaw(fn.Env->GetSC(), "height", metric);
                    if (metric.T.Type >= GASValue::STRING)
                        metric.DropRefs();

                    metric.T.Type = GASValue::NUMBER;
                    metric.NV.NumberValue = TwipsToPixels(static_cast<GASNumber>(metrics.Leading));
                    object->SetConstMemberRaw(fn.Env->GetSC(), "leading", metric);
                    if (metric.T.Type >= GASValue::STRING)
                        metric.DropRefs();

                    metric.T.Type = GASValue::NUMBER;
                    metric.NV.NumberValue = TwipsToPixels(static_cast<GASNumber>(metrics.FirstCharXOff));
                    object->SetConstMemberRaw(fn.Env->GetSC(), "x", metric);
                }
                fn.Result->SetAsObject(object);
            }
            else
                fn.Result->SetUndefined();
        }
    }
}

// FUNCTION: 0x00921A30
void GASTextFieldProto::getLineText(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 1)
        {
            SInt index = SInt(fn.Arg(0).ToNumber(fn.Env));
            if (index < 0)
                fn.Result->SetUndefined();
            else
            {
                UPInt length = 0;
                const wchar_t *line = field->pDocument->GetLineText(UInt(index), &length);
                if (line)
                {
                    GFxString text;
                    text.AppendString(line, (SPInt)length);
                    GASString string = fn.Env->CreateString(text);
                    fn.Result->SetString(string);
                }
                else
                    fn.Result->SetString(fn.Env->CreateConstString(""));
            }
        }
    }
}

// FUNCTION: 0x00921B50
void GASTextFieldProto::getFirstCharInParagraph(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 1)
        {
            SInt index = SInt(fn.Arg(0).ToNumber(fn.Env));
            if (index < 0)
                fn.Result->SetNumber(-1);
            else
            {
                UPInt offset = field->pDocument->GetFirstCharInParagraph(UInt(index));
                if (!GTL::IsMax(offset))
                    fn.Result->SetNumber(GASNumber(offset));
                else
                    fn.Result->SetNumber(-1);
            }
        }
    }
}

// FUNCTION: 0x00921C20
void GASTextFieldProto::getLineIndexOfChar(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 1)
        {
            SInt index = SInt(fn.Arg(0).ToNumber(fn.Env));
            if (index < 0)
                fn.Result->SetNumber(-1);
            else
            {
                UInt offset = field->pDocument->GetLineIndexOfChar(UInt(index));
                if (!GTL::IsMax(offset))
                    fn.Result->SetNumber(GASNumber(offset));
                else
                    fn.Result->SetNumber(-1);
            }
        }
    }
}

// FUNCTION: 0x00921CF0
void GASTextFieldProto::copyToClipboard(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        GFxTextEditorKit *editor = field->pDocument->GetEditorKit();
        if (editor)
        {
            bool richText = editor->DoesUseRichClipboard();
            UInt first = (UInt)editor->GetBeginSelection();
            UInt last = (UInt)editor->GetEndSelection();
            if (fn.NArgs >= 1)
                richText = fn.Arg(0).ToBool(fn.Env);
            if (fn.NArgs >= 2)
                first = (UInt)fn.Arg(1).ToNumber(fn.Env);
            if (fn.NArgs >= 3)
                last = (UInt)fn.Arg(2).ToNumber(fn.Env);
            editor->CopyToClipboard(first, last, richText);
        }
    }
}

// FUNCTION: 0x00921E10
void GASTextFieldProto::cutToClipboard(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (field->pDocument->HasEditorKit())
        {
            GFxTextEditorKit *editor = field->pDocument->GetEditorKit();
            bool richText = editor->DoesUseRichClipboard();
            UInt first = (UInt)editor->GetBeginSelection();
            UInt last = (UInt)editor->GetEndSelection();
            if (fn.NArgs >= 1)
                richText = fn.Arg(0).ToBool(fn.Env);
            if (fn.NArgs >= 2)
                first = (UInt)fn.Arg(1).ToNumber(fn.Env);
            if (fn.NArgs >= 3)
                last = (UInt)fn.Arg(2).ToNumber(fn.Env);
            editor->CutToClipboard(first, last, richText);
            SetTextFieldDirty(field);
        }
    }
}

// FUNCTION: 0x00921F60
void GASTextFieldProto::pasteFromClipboard(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (field->pDocument->HasEditorKit())
        {
            GFxTextEditorKit *editor = field->pDocument->GetEditorKit();
            bool richText = editor->DoesUseRichClipboard();
            UInt first = (UInt)editor->GetBeginSelection();
            UInt last = (UInt)editor->GetEndSelection();
            if (fn.NArgs >= 1)
                richText = fn.Arg(0).ToBool(fn.Env);
            if (fn.NArgs >= 2)
                first = (UInt)fn.Arg(1).ToNumber(fn.Env);
            if (fn.NArgs >= 3)
                last = (UInt)fn.Arg(2).ToNumber(fn.Env);
            editor->PasteFromClipboard(first, last, richText);
            SetTextFieldDirty(field);
        }
    }
}

// FUNCTION: 0x009220B0
void GFxEditTextCharacter::ClearCompositionString()
{
    if (pDocument->HasEditorKit())
    {
        GPtr<GFxTextCompositionString> composition = pDocument->GetEditorKit()->GetCompositionString();
        composition->SetText(L"");
        SetDirtyFlag();
    }
}

// FUNCTION: 0x00922110
void GFxEditTextCharacter::ReleaseCompositionString()
{
    if (pDocument->HasEditorKit())
    {
        pDocument->GetEditorKit()->ReleaseCompositionString();
        SetTextFieldDirty(this);
    }
}

static __forceinline void ScaleImageRow(Float (&row)[3], Float factor)
{
    for (unsigned i = 0; i < 3; ++i)
        row[i] *= factor;
}

// FUNCTION: 0x00922140
void GFxEditTextCharacter::SetCompositionStringText(const wchar_t *pstr, UPInt len)
{
    if (pDocument->HasEditorKit())
    {
        GPtr<GFxTextCompositionString> cs = pDocument->GetEditorKit()->GetCompositionString();
        if (cs)
        {
            cs->SetText(pstr, len);
            SetTextFieldDirty(this);
        }
    }
}

// FUNCTION: 0x009221A0
void GFxEditTextCharacter::SetCompositionStringPosition(UPInt pos)
{
    if (pDocument->HasEditorKit())
    {
        GPtr<GFxTextCompositionString> cs = pDocument->GetEditorKit()->GetCompositionString();
        if (cs)
        {
            cs->SetPosition(pos);
            SetTextFieldDirty(this);
        }
    }
}

// FUNCTION: 0x00922200
UPInt GFxEditTextCharacter::GetCompositionStringPosition() const
{
    if (pDocument->HasEditorKit())
    {
        GPtr<GFxTextCompositionString> cs = pDocument->GetEditorKit()->GetCompositionString();
        if (cs)
            return cs->GetPosition();
    }
    return GFC_MAX_UPINT;
}

// FUNCTION: 0x00922240
UPInt GFxEditTextCharacter::GetCompositionStringLength() const
{
    if (pDocument->HasEditorKit())
    {
        GPtr<GFxTextCompositionString> cs = pDocument->GetEditorKit()->GetCompositionString();
        if (cs)
            return cs->GetLength();
    }
    return 0;
}

// FUNCTION: 0x00922290
void GFxEditTextCharacter::SetCursorInCompositionString(UPInt pos)
{
    if (pDocument->HasEditorKit())
    {
        GPtr<GFxTextCompositionString> cs = pDocument->GetEditorKit()->GetCompositionString();
        if (cs)
        {
            cs->SetCursorPosition(pos);
            SetTextFieldDirty(this);
        }
    }
}

// FUNCTION: 0x009222F0
void GFxEditTextCharacter::HighlightCompositionStringText(UPInt posInCompStr, UPInt len,
                                                          GFxTextIMEStyle::Category hcategory)
{
    if (pDocument->HasEditorKit())
    {
        GPtr<GFxTextCompositionString> cs = pDocument->GetEditorKit()->GetCompositionString();
        if (cs)
        {
            cs->HighlightText(posInCompStr, len, hcategory);
            SetTextFieldDirty(this);
        }
    }
}

// FUNCTION: 0x00922350
UInt32 GFxEditTextCharacter::GetSelectedTextColor() const
{
    if (pDocument->HasEditorKit())
        return pDocument->GetEditorKit()->GetActiveSelectionTextColor();
    return 0xFFFFFFFFu;
}

// FUNCTION: 0x00922370
UInt32 GFxEditTextCharacter::GetSelectedBackgroundColor() const
{
    if (pDocument->HasEditorKit())
        return pDocument->GetEditorKit()->GetActiveSelectionBackgroundColor();
    return 0xFF000000u;
}

// FUNCTION: 0x00922390 GASTextFieldObject::GetIMECompositionStringStyles

// FUNCTION: 0x009223C0 GFxTextHighlightInfo::operator=

// FUNCTION: 0x009223E0
GFxTextHighlightInfo GASTextFieldProto::ParseStyle(const GASFnCall &fn, UInt paramIndex,
                                                   const GFxTextHighlightInfo &initialHInfo)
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
                    if (!GASNumberUtil::IsNaNOrInfinity(c))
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
                    if (!GASNumberUtil::IsNaNOrInfinity(c))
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
                    if (!GASNumberUtil::IsNaNOrInfinity(c))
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

// From src/ThirdParty_Scaleform/0x00922880_FUN_00922880.cpp
// FUNCTION: 0x00922880
GFxTextClipboard::GFxTextClipboard() : GFxState(GFxState::State_TextClipboard), pStyledText(0)
{
}

// From src/ThirdParty_Scaleform/0x009228C0_FUN_009228C0.cpp
// FUNCTION: 0x009228C0
GFxTextClipboard::~GFxTextClipboard()
{
    ReleaseStyledText();
}

// FUNCTION: 0x009228F0
const GFxTextKeyMap::KeyMapEntry *GFxTextKeyMap::FindFirstEntry(UInt keyCodeArg) const
{
    UPInt iVar = GTL::find_lower_bound(Map, keyCodeArg, KeyCodeComparator());
    if (iVar < Map.size() && Map[iVar].KeyCode == keyCodeArg)
        return &Map[iVar];
    return NULL;
}

// FUNCTION: 0x00922930
const GFxTextKeyMap::KeyMapEntry *GFxTextKeyMap::FindNextEntry(const KeyMapEntry *curArg) const
{
    UPInt curIdxVar = curArg - &Map[0];
    if (curIdxVar + 1 < Map.size() && Map[curIdxVar + 1].KeyCode == curArg->KeyCode)
    {
        return &Map[curIdxVar + 1];
    }
    return NULL;
}

// FUNCTION: 0x00922970
const GFxTextKeyMap::KeyMapEntry *GFxTextKeyMap::Find(UInt keyCodeArg, const GFxSpecialKeysState &specKeysArg,
                                                      KeyState stateArg) const
{
    const KeyMapEntry *pVar = FindFirstEntry(keyCodeArg);
    while (pVar)
    {
        if (pVar->State == stateArg && (pVar->SpecKeysPressed & specKeysArg.States) == pVar->SpecKeysPressed)
            return pVar;
        pVar = FindNextEntry(pVar);
    }
    return NULL;
}

// FUNCTION: 0x009229C0 std::garray_base<GASValue,std::garray<GASValue> >::reserve

// FUNCTION: 0x00922A50 std::garray_base<GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> >::reserve

// FUNCTION: 0x00922AE0 GFxStyledText::HTMLImageTagInfo::~HTMLImageTagInfo

// FUNCTION: 0x00922B30 std::garray_base<GFxTextDocView::ImageSubstitutor::Element>::reserve

// FUNCTION: 0x00922BC0 std::garray_base<GFxStyledText::HTMLImageTagInfo>::reserve

// FUNCTION: 0x00922C50 GFxLogBase<GFxCharacter>::LogScriptWarning

// FUNCTION: 0x00922CB0 std::ghash_node<GFxString,GPtr<GFxTextImageDesc> >::operator=

// FUNCTION: 0x00922D00 GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone>::GRangeData

// FUNCTION: 0x00922D40 std::ghash_node<enum GASBuiltinType,GPtr<GASObject>,std::gfixed_size_hash<enum GASBuiltinType> >::operator=

// FUNCTION: 0x00922D90 GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone>::IsDataEqual

// FUNCTION: 0x00922DC0 std::ghashset_entry<std::ghash_node<GASString,GASLazyClassFactory,GASStringHashFunctor>>::ghashset_entry

inline void GFxEditTextCharacter::TextDocumentListener::View_OnVScroll(GFxTextDocView &view, UInt)
{
    FUN_00927F90(view);
}

// FUNCTION: 0x00922E00 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::FindNearestRangeIndex

// FUNCTION: 0x00922F10 GFxResourceBinding::GetResourceData

// FUNCTION: 0x00922F80 GFxCharacter::GetRectBounds

// FUNCTION: 0x00922FA0 GASEnvironment::GetTopIndex

// FUNCTION: 0x00922FC0 GFxTextHighlightInfo::GetTextColor

#if defined(GFC_BUILD_DEBUG) && (defined(DEBUG_LINE_WIDTHS) || defined(DEBUG_VIS_RECT))
static void DrawRect(GRenderer *prenderer, const GRenderer::Matrix &mat, const GRectF &rect, GColor color)
{
    GRenderer::Cxform colorCxform;
    colorCxform.M_[0][0] = (1.0f / 255.0f) * color.GetRed();
    colorCxform.M_[1][0] = (1.0f / 255.0f) * color.GetGreen();
    colorCxform.M_[2][0] = (1.0f / 255.0f) * color.GetBlue();
    colorCxform.M_[3][0] = (1.0f / 255.0f) * color.GetAlpha();
    prenderer->SetCxform(colorCxform);

    GPointF coords[4];
    static const UInt16 indices[6] = {0, 1, 2, 2, 1, 3};

    GRenderer::Matrix m(mat);
    GRectF newRect;
    GFx_RecalculateRectToFit16Bit(m, rect, &newRect);
    prenderer->SetMatrix(m);

    coords[0] = newRect.TopLeft();
    coords[1] = newRect.TopRight();
    coords[2] = newRect.BottomLeft();
    coords[3] = newRect.BottomRight();

    const SInt16 icoords[18] = {

        (SInt16)coords[0].x, (SInt16)coords[0].y, (SInt16)coords[1].x, (SInt16)coords[1].y,
        (SInt16)coords[2].x, (SInt16)coords[2].y, (SInt16)coords[3].x, (SInt16)coords[3].y};

    prenderer->FillStyleColor(GColor(255, 255, 255, 255));
    prenderer->SetVertexData(icoords, 9, GRenderer::Vertex_XY16i);

    prenderer->SetIndexData(indices, 6, GRenderer::Index_16);
    prenderer->DrawIndexedTriList(0, 0, 6, 0, 2);

    prenderer->SetVertexData(0, 0, GRenderer::Vertex_None);
    prenderer->SetIndexData(0, 0, GRenderer::Index_None);
}
#endif

void GFxTextLineBuffer::SetHScrollOffset(UInt offsetArg)
{
    Geom.HScrollOffset = offsetArg;
}

#ifdef GFC_BUILD_DEBUG
void GFxTextLineBuffer::Dump() const
{
    printf("Dumping lines...\n");
    printf("VisibleRect: { %f, %f, {%f, %f}}\n", Geom.VisibleRect.Left, Geom.VisibleRect.Top, Geom.VisibleRect.Width(),
           Geom.VisibleRect.Height());
    ConstIterator linesIt = Begin();
    UInt i = 0;
    for (; !linesIt.IsFinished(); ++linesIt)
    {
        const Line &line = *linesIt;
        printf("Line[%d]\n", i++);
        printf("   TextPos = %d, NumGlyphs = %d, Len = %d\n", line.GetTextPos(), line.GetNumGlyphs(),
               line.GetTextLength());
        printf("   Bounds = { %f, %f, {%f, %f}}\n", line.GetOffsetX(), line.GetOffsetY(), Float(line.GetWidth()),
               Float(line.GetHeight()));
    }
    printf("...end\n\n");
}

void GFxTextLineBuffer::CheckIntegrity() const
{
    ConstIterator linesIt = Begin();
    UInt nextpos = 0;
    for (; !linesIt.IsFinished(); ++linesIt)
    {
        const Line &line = *linesIt;
        UInt l = 0;
        GlyphIterator git = const_cast<Line &>(line).Begin();
        for (; !git.IsFinished(); ++git)
        {
            const GFxTextLineBuffer::GlyphEntry &glyph = git.GetGlyph();
            l += glyph.GetLength();
        }
        if (!(line.GetTextPos() == nextpos || line.GetTextPos() == nextpos + 1))
        {
            Dump();
            GASSERT(0);
        }
        nextpos = line.GetTextPos() + l;
    }
}
#endif

// FUNCTION: 0x00923000 GFxTextHighlightInfo::GetUnderlineColor

// FUNCTION: 0x00923080 GFxEditTextCharacterDef::`scalar deleting destructor'

// FUNCTION: 0x009230A0
void GFxEditTextCharacterDef::Read(GFxLoadProcess *pArg, GFxTagType tagTypeArg)
{
    GUNUSED(tagTypeArg);
    GASSERT(tagTypeArg == GFxTag_DefineEditText);
    GFxStream *inVar = pArg->GetStream();

    inVar->ReadRect(&TextRect);

    inVar->LogParse("  TextRect = { l: %f, t: %f, r: %f, b: %f }\n", (float)TextRect.Left, (float)TextRect.Top,
                    (float)TextRect.Right, (float)TextRect.Bottom);

    inVar->Align();
    bool hasTextVar = inVar->ReadUInt(1) ? true : false;
    SetWordWrap(inVar->ReadUInt(1) != 0);
    SetMultiline(inVar->ReadUInt(1) != 0);
    SetPassword(inVar->ReadUInt(1) != 0);
    SetReadOnly(inVar->ReadUInt(1) != 0);

    inVar->LogParse("  WordWrap = %d, Multiline = %d, Password = %d, ReadOnly = %d\n", (int)IsWordWrap(),
                    (int)IsMultiline(), (int)IsPassword(), (int)IsReadOnly());

    bool hasColorVar = inVar->ReadUInt(1) ? true : false;
    bool hasMaxLengthVar = inVar->ReadUInt(1) ? true : false;
    bool hasFontVar = inVar->ReadUInt(1) ? true : false;

    inVar->ReadUInt(1);
    SetAutoSize(inVar->ReadUInt(1) != 0);
    bool hasLayoutVar = inVar->ReadUInt(1) ? true : false;
    SetSelectable(inVar->ReadUInt(1) == 0);
    SetBorder(inVar->ReadUInt(1) != 0);
    inVar->ReadUInt(1);

    SetHtml(inVar->ReadUInt(1) != 0);
    SetUseDeviceFont(inVar->ReadUInt(1) == 0);

    inVar->LogParse("  AutoSize = %d, Selectable = %d, Border = %d, Html = %d, "
                    "UseDeviceFont = %d\n",
                    (int)IsAutoSize(), (int)IsSelectable(), (int)IsBorder(), (int)IsHtml(), (int)DoesUseDeviceFont());

    if (hasFontVar)
    {
        FontId = GFxResourceId(inVar->ReadU16());
        TextHeight = (Float)inVar->ReadU16();
        inVar->LogParse("  HasFont: font id = %d\n", FontId.GetIdIndex());

        GFxResourceHandle hresVar;
        pArg->GetResourceHandle(&hresVar, FontId);
        pFont.SetFromHandle(hresVar);
    }

    if (hasColorVar)
    {
        inVar->ReadRgba(&Color);
        inVar->LogParse("  HasColor\n");
    }

    if (hasMaxLengthVar)
    {
        MaxLength = inVar->ReadU16();
        inVar->LogParse("  HasMaxLength: len = %d\n", MaxLength);
    }

    if (hasLayoutVar)
    {
        SetHasLayout();
        Alignment = (alignment)inVar->ReadU8();
        LeftMargin = (Float)inVar->ReadU16();
        RightMargin = (Float)inVar->ReadU16();
        Indent = (Float)inVar->ReadS16();
        Leading = (Float)inVar->ReadS16();
        inVar->LogParse("  HasLayout: alignment = %d, leftmarg = %f, rightmarg = "
                        "%f, indent = %f, leading = %f\n",
                        (int)Alignment, LeftMargin, RightMargin, Indent, Leading);
    }

    char *nameVar = inVar->ReadString();
    VariableName = nameVar;
    GFREE(nameVar);

    if (hasTextVar)
    {
        char *strVar = inVar->ReadString();
        DefaultText = strVar;
        GFREE(strVar);
    }
    inVar->LogParse("EditTextChar, varname = %s, text = %s\n", VariableName.ToCStr(), DefaultText.ToCStr());
}

// FUNCTION: 0x009235F0
void GFxEditTextCharacterDef::InitEmptyTextDef()
{
    SetEmptyTextDef();

    Color = GColor((UByte)0, (UByte)0, (UByte)0, (UByte)255);
    TextHeight = PixelsToTwips(12.f);
    SetReadOnly();
    SetSelectable();
    SetUseDeviceFont();
    SetAAForReadability();
}

// Broadcasts a queued text-field event using the remaining arguments.
// FUNCTION: 0x00923640
void FUN_00923640(const GASFnCall &fn)
{
    GASString eventName = fn.Arg(0).ToString(fn.Env);
    GASEnvironment *env = fn.Env;
    GASAsBroadcaster::BroadcastMessage(env, fn.ThisPtr, eventName, fn.NArgs - 1, env->GetTopIndex() - 1);
}

// FUNCTION: 0x009236B0
void GASTextFieldProto::removeTextField(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (field->GetDepth() < 16384)
        {
            field->LogScriptWarning("%s.removeMovieClip() failed - depth must be >= 0\n", field->GetName().ToCStr());
            return;
        }
        field->RemoveDisplayObject();
    }
}

// FUNCTION: 0x00923710
void GFxEditTextCharacter::ProcessImageTags(GFxStyledText::HTMLImageTagInfoArray &imageInfoArray)
{
    GASEnvironment *env = GetASEnvironment();

    UPInt n = imageInfoArray.size();

    if (n > 0)
    {
        GFxMovieRoot *root = GetMovieRoot();
        if (root)
            root->SetDirtyFlag();
    }

    for (UPInt i = 0; i < n; ++i)
    {
        GFxStyledText::HTMLImageTagInfo &imgTagInfo = imageInfoArray[i];
        GASSERT(imgTagInfo.pTextImageDesc);

        GFxResourceBindData resBindData;
        GPtr<GFxMovieDefImpl> md = env->GetTarget()->GetResourceMovieDef();
        if (md)
        {
            bool loadImg = false;
            if (imgTagInfo.Url.GetLength() > 0 && (imgTagInfo.Url[0] == 'i' || imgTagInfo.Url[0] == 'I'))
            {
                GFxString lowerUrl = imgTagInfo.Url.ToLower();
                if (lowerUrl.Substring(0, 6) == "img://")
                    loadImg = true;
                else if (lowerUrl.Substring(0, 8) == "imgps://")
                    loadImg = true;
            }
            if (!loadImg)
            {
                if (!md->GetExportedResource(&resBindData, imgTagInfo.Url))
                {
                    env->LogScriptWarning("ProcessImageTags: can't find a resource for export name '%s'\n",
                                          imgTagInfo.Url.ToCStr());
                    continue;
                }
                GASSERT(resBindData.pResource.GetPtr() != 0);

                if (resBindData.pResource->GetResourceType() == GFxResource::RT_Image)
                {
                    loadImg = true;
                }
                else if (resBindData.pResource->GetResourceType() == GFxResource::RT_SpriteDef)
                {
                    // Sprite exports do not supply a bitmap for this tag.
                }
            }
            if (loadImg)
            {
                GPtr<GASBitmapData> bmpData = *GASBitmapData::LoadBitmap(env, imgTagInfo.Url);
                if (!bmpData)
                {
                    env->LogScriptWarning("ProcessImageTags: can't load the image '%s'\n", imgTagInfo.Url.ToCStr());
                    continue;
                }
                GFxImageResource *imgRes = bmpData->GetImage();
                GASSERT(imgRes);
                GPtr<GFxShapeWithStyles> imgShape = *new GFxShapeWithStyles(0x1FE2);
                GASSERT(imgShape);
                imgShape->SetToImage(imgRes, true);
                imgTagInfo.pTextImageDesc->pImageShape = imgShape;

                Float origWidth = 0, origHeight = 0;
                Float screenWidth = 0, screenHeight = 0;
                screenWidth = origWidth = (Float)PixelsToTwips(imgRes->GetWidth());
                screenHeight = origHeight = (Float)PixelsToTwips(imgRes->GetHeight());
                if (imgTagInfo.Width)
                    screenWidth = Float(imgTagInfo.Width);
                if (imgTagInfo.Height)
                    screenHeight = Float(imgTagInfo.Height);

                Float baseLineY = origHeight - PixelsToTwips(1.0f);
                baseLineY += imgTagInfo.VSpace;
                imgTagInfo.pTextImageDesc->ScreenWidth = (UInt)screenWidth;
                imgTagInfo.pTextImageDesc->ScreenHeight = (UInt)screenHeight;
                imgTagInfo.pTextImageDesc->Matrix.AppendTranslation(0, -baseLineY);
                GMatrix2D &matrix = imgTagInfo.pTextImageDesc->Matrix;
                const Float scaleX = screenWidth / origWidth;
                const Float scaleY = screenHeight / origHeight;
                ScaleImageRow(matrix.M_[0], scaleX);
                ScaleImageRow(matrix.M_[1], scaleY);

                pDocument->SetCompleteReformatReq();
            }
        }
    }
}

// FUNCTION: 0x00923B60
GRectF GFxEditTextCharacter::GetCursorBounds(UPInt cursorPos, Float *phscroll, Float *pvscroll)
{
    if (pDocument->HasEditorKit())
    {
        GFxTextEditorKit *peditor = pDocument->GetEditorKit();
        GRectF newCursorRect;
        if (peditor->CalcAbsCursorRectOnScreen(cursorPos, &newCursorRect))
        {
            if (phscroll)
                *phscroll = (Float)pDocument->GetHScrollOffset();
            if (pvscroll)
                *pvscroll = (Float)pDocument->GetVScrollOffset();
            return newCursorRect;
        }
    }
    if (phscroll)
        *phscroll = 0;
    if (pvscroll)
        *pvscroll = 0;
    return GRectF();
}

// FUNCTION: 0x00923C40
GFxFontResource *GFxEditTextCharacter::GetFontResource()
{
    if (!pDef->FontId.GetIdIndex())
        return NULL;
    GFxResourceBindData fontData = pBinding->GetResourceData(pDef->pFont);
    if (fontData.pResource->GetResourceType() != GFxResource::RT_Font)
    {
        GPtr<GFxLog> plog = GetLog();
        if (plog)
            plog->LogError("Error: Font id = %d is referring to non-font resource in "
                           "text field id = %d, def text = '%s'\n",
                           pDef->FontId.GetIdIndex(), GetId().GetIdIndex(), pDef->DefaultText.ToCStr());
        return NULL;
    }
    return (GFxFontResource *)fontData.pResource.GetPtr();
}

// FUNCTION: 0x00923D10
void GFxEditTextCharacter::CreateCompositionString()
{
    if (pDocument->HasEditorKit())
    {
        GPtr<GFxTextCompositionString> cs = pDocument->GetEditorKit()->CreateCompositionString();
        if (ASTextFieldObj)
        {
            GFxTextIMEStyle *pstyles = ASTextFieldObj->GetIMECompositionStringStyles();
            if (pstyles)
                cs->UseStyles(*pstyles);
        }
        cs->SetText(L"");
        cs->SetPosition(pDocument->GetEditorKit()->GetCursorPos());
        SetTextFieldDirty(this);
    }
}

// FUNCTION: 0x00923DB0
void GSTDCALL GFx_CSMTextSettings(GFxLoadProcess *load, const GFxTagInfo &)
{
    GFxStream *stream = load->GetStream();
    UInt16 id = stream->ReadU16();
    stream = load->GetStream();
    volatile UInt flags = stream->ReadUInt(2);
    UInt grid = stream->ReadUInt(3);
    Float thickness = stream->ReadFloat();
    Float sharpness = stream->ReadFloat();
    if (stream->IsVerboseParse())
    {
        load->LogParse("CSMTextSettings, id = %d\n", id);
        load->LogParse("  FlagType = %s, GridFit = %s\n", const_cast<const UInt &>(flags) == 0 ? "System" : "Internal",
                       g_gfxTagLoaderNames[grid]);
        load->LogParse("  Thinkness = %f, Sharpnesss = %f\n", thickness, sharpness);
    }

    GFxResourceHandle handle;
    if (load->GetResourceHandle(&handle, GFxResourceId(id)))
    {
        GFxResource *resource = handle.GetResourcePtr();
        if (!resource)
            return;
        if ((resource->GetResourceTypeCode() & 0xff00) == 0x8300)
            static_cast<GFxEditTextCharacterDef *>(resource)->SetAAForReadability();
        else if ((resource->GetResourceTypeCode() & 0xff00) == 0x8200)
            static_cast<GFxStaticTextCharacterDef *>(resource)->SetAAForReadability();
    }
}

// FUNCTION: 0x00923FA0
void GASTextFieldProto::MakeStyle(const GASFnCall &fnArg, const GFxTextHighlightInfo &hinfoArg)
{
    GPtr<GASObject> objVar = *new GASObject(fnArg.Env);
    if (hinfoArg.HasUnderlineStyle())
    {
        const char *styleVar;
        switch (hinfoArg.GetUnderlineStyle())
        {
        case GFxTextHighlightInfo::Underline_Single:
            styleVar = "single";
            break;
        case GFxTextHighlightInfo::Underline_Thick:
            styleVar = "thick";
            break;
        case GFxTextHighlightInfo::Underline_Dotted:
            styleVar = "dotted";
            break;
        case GFxTextHighlightInfo::Underline_DitheredSingle:
            styleVar = "ditheredSingle";
            break;
        case GFxTextHighlightInfo::Underline_DitheredThick:
            styleVar = "ditheredThick";
            break;
        default:
            styleVar = NULL;
        }
        if (styleVar)
            objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "underlineStyle",
                                      GASValue(fnArg.Env->CreateConstString(styleVar)));
    }
    if (hinfoArg.HasUnderlineColor())
    {
        GASNumber cVar = (GASNumber)(hinfoArg.GetUnderlineColor().ToColor32() & 0xFFFFFFu);
        objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "underlineColor", GASValue(cVar));
    }
    if (hinfoArg.HasBackgroundColor())
    {
        GASNumber cVar = (GASNumber)(hinfoArg.GetBackgroundColor().ToColor32() & 0xFFFFFFu);
        objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "backgroundColor", GASValue(cVar));
    }
    if (hinfoArg.HasTextColor())
    {
        GASNumber cVar = (GASNumber)(hinfoArg.GetTextColor().ToColor32() & 0xFFFFFFu);
        objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "textColor", GASValue(cVar));
    }
    fnArg.Result->SetAsObject(objVar);
}

// FUNCTION: 0x009241D0
void GASTextFieldProto::GetIMECompositionStringStyle(const GASFnCall &fnArg)
{
    fnArg.Result->SetUndefined();
    if (fnArg.ThisPtr)
    {
        GPtr<GASTextFieldObject> asTextObjVar;
        if (fnArg.ThisPtr->GetObjectType() == Object_TextField)
        {
            GFxEditTextCharacter *thisVar = static_cast<GFxEditTextCharacter *>(fnArg.ThisPtr);
            asTextObjVar = thisVar->ASTextFieldObj;
        }
        else if (fnArg.ThisPtr->GetObjectType() == Object_TextFieldASObject)
        {
            asTextObjVar = static_cast<GASTextFieldObject *>(fnArg.ThisPtr);
        }
        if (asTextObjVar)
        {
            GFxTextIMEStyle *imeStylesVar = asTextObjVar->GetIMECompositionStringStyles();
            if (imeStylesVar)
            {
                GASString categoryStrVar(fnArg.Arg(0).ToString(fnArg.Env));
                GFxTextIMEStyle::Category catVar = GFx_StringToIMEStyleCategory(categoryStrVar);
                if (catVar >= GFxTextIMEStyle::SC_MaxNum)
                    return;
                const GFxTextHighlightInfo &hinfoVar = imeStylesVar->GetElement(catVar);
                MakeStyle(fnArg, hinfoVar);
            }
        }
    }
}

// FUNCTION: 0x00924320 std::garray<GASValue>::resize_impl

// FUNCTION: 0x009243E0 std::garray<GFxTextKeyMap::KeyMapEntry>::resize_impl

// FUNCTION: 0x009244B0 std::garray<GFxTextDocView::ImageSubstitutor::Element>::resize_impl

// FUNCTION: 0x00924580 std::garray<GWeakPtr<GASObject> >::resize_impl

// FUNCTION: 0x00924650 std::ghashset_entry<std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>>::ghashset_entry
// FUNCTION: 0x00928310 std::ghash_set<std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>>::add<std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>::node_ref>
// FUNCTION: 0x009284E0 GFxTextDocView::CreateImageSubstitutor
// FUNCTION: 0x0092A680 GFxASCharacter::SetHitTestDisableFlag
// FUNCTION: 0x0092ABE0 GFxEditTextCharacter::IsSelectable

template void GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::InsertRange(
    SPInt, UPInt, const GFxEditTextCharacter::CSSHolder::UrlZone &);

// FUNCTION: 0x00924770 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::GetIteratorByNearestIndex

// FUNCTION: 0x00924890 std::ghash_set<std::ghash_node<GASString,GASLazyClassFactory,GASStringHashFunctor>>::clear

// FUNCTION: 0x009248F0 std::ghash_node<GASString,GASLazyClassFactory,GASStringHashFunctor>::operator=

// FUNCTION: 0x00924950 GFxFontHandle::Release

// FUNCTION: 0x009249B0
GFxEditTextCharacterDef::GFxEditTextCharacterDef()
    : FontId(0), TextHeight(1.0f), MaxLength(0), LeftMargin(0), RightMargin(0), Indent(0), Leading(0)
{
    Flags = 0;
    Alignment = ALIGN_LEFT;
    Color.SetRed(0);
    Color.SetGreen(0);
    Color.SetBlue(0);
    Color.SetAlpha(255);
    static_cast<volatile Float &>(TextRect.Left) = 0;
    static_cast<volatile Float &>(TextRect.Top) = 0;
    Float zero = 0;
    Float end = zero + zero;
    TextRect.Right = end;
    TextRect.Bottom = end;
}

// FUNCTION: 0x00924A40
void GSTDCALL GFx_DefineEditTextLoader(GFxLoadProcess *load, const GFxTagInfo &tag)
{
    UInt16 id = load->ReadU16();
    GFxEditTextCharacterDef *definition = new GFxEditTextCharacterDef;
    load->LogParse("EditTextChar, id = %d\n", id);
    definition->Read(load, tag.TagType);
    load->AddResource(GFxResourceId(id), definition);
    if (definition)
        definition->Release();
}

// FUNCTION: 0x00924AF0
void GASTextFieldProto::getCharBoundaries(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 1)
        {
            UInt index = (UInt)fn.Arg(0).ToNumber(fn.Env);
            const float origin = 0.0f;
            GRectF characterBounds(GPointF(origin, origin), GSizeF(origin, origin));
            if (field->pDocument->GetCharBoundaries(&characterBounds, index))
            {
                GPtr<GASRectangleObject> rectangle = *new GASRectangleObject(fn.Env);

                GASRect bounds;
                bounds.Left = TwipsToPixels(GASNumber(characterBounds.Left));
                bounds.Top = TwipsToPixels(GASNumber(characterBounds.Top));
                bounds.Right = TwipsToPixels(GASNumber(characterBounds.Right));
                bounds.Bottom = TwipsToPixels(GASNumber(characterBounds.Bottom));

                rectangle->SetProperties(fn.Env, bounds);

                fn.Result->SetAsObject(rectangle.GetPtr());
            }
            else
                fn.Result->SetNull();
        }
    }
}

// FUNCTION: 0x00924C60
void GASTextFieldProto::getExactCharBoundaries(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 1)
        {
            UInt index = (UInt)fn.Arg(0).ToNumber(fn.Env);
            const float origin = 0.0f;
            GRectF characterBounds(GPointF(origin, origin), GSizeF(origin, origin));
            if (field->pDocument->GetExactCharBoundaries(&characterBounds, index))
            {
                GPtr<GASRectangleObject> rectangle = *new GASRectangleObject(fn.Env);

                GASRect bounds;
                bounds.Left = TwipsToPixels(GASNumber(characterBounds.Left));
                bounds.Top = TwipsToPixels(GASNumber(characterBounds.Top));
                bounds.Right = TwipsToPixels(GASNumber(characterBounds.Right));
                bounds.Bottom = TwipsToPixels(GASNumber(characterBounds.Bottom));
                rectangle->SetProperties(fn.Env, bounds);

                fn.Result->SetAsObject(rectangle.GetPtr());
            }
            else
                fn.Result->SetNull();
        }
    }
}

// FUNCTION: 0x00924DD0 GASTextFieldObject::SetIMECompositionStringStyles

// FUNCTION: 0x00924E20
void GASTextFieldProto::SetIMECompositionStringStyle(const GASFnCall &fnArg)
{
    if (fnArg.ThisPtr)
    {
        GPtr<GASTextFieldObject> asTextObjVar;
        if (fnArg.ThisPtr->GetObjectType() == Object_TextField)
        {
            GFxEditTextCharacter *thisVar = static_cast<GFxEditTextCharacter *>(fnArg.ThisPtr);
            asTextObjVar = thisVar->ASTextFieldObj;
        }
        else if (fnArg.ThisPtr->GetObjectType() == Object_TextFieldASObject)
        {
            asTextObjVar = static_cast<GASTextFieldObject *>(fnArg.ThisPtr);
        }
        if (asTextObjVar)
        {
            if (fnArg.NArgs >= 1)
            {
                GASString categoryStrVar(fnArg.Arg(0).ToString(fnArg.Env));
                GFxTextIMEStyle::Category catVar = GFx_StringToIMEStyleCategory(categoryStrVar);
                if (catVar >= GFxTextIMEStyle::SC_MaxNum)
                    return;

                GFxTextIMEStyle *imeStylesVar = asTextObjVar->GetIMECompositionStringStyles();
                GFxTextIMEStyle imeStylesPtrVar;
                if (imeStylesVar)
                    imeStylesPtrVar = *imeStylesVar;
                imeStylesPtrVar.SetElement(catVar, ParseStyle(fnArg, 1, imeStylesPtrVar.GetElement(catVar)));
                asTextObjVar->SetIMECompositionStringStyles(imeStylesPtrVar);
            }
        }
    }
}

// FUNCTION: 0x00925040 std::garray<GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> >::resize_impl

// FUNCTION: 0x00925120 std::ghashset_entry<GFxString,GPtr<GFxTextImageDesc> >::clear

// FUNCTION: 0x009252B0 std::ghashset_entry<std::ghash_node<GASString,GASObject::Watchpoint,GASStringHashFunctor> >::clear

// FUNCTION: 0x00925440 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::ExpandRange

// FUNCTION: 0x009254D0 GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone>::operator=

// FUNCTION: 0x00925520 GASPagedStack<GASValue>::PushPage

// FUNCTION: 0x00925590 std::ghash_node<GASString,GASLazyClassFactory,GASStringHashFunctor>::operator=

// FUNCTION: 0x009255F0 GFxTextFormat::GFxTextFormat

// FUNCTION: 0x00925640 GFxTextFormat::~GFxTextFormat

// From src/ThirdParty_Scaleform/0x009256D0_FUN_009256D0.cpp
// FUNCTION: 0x009256D0
void GFxEditTextCharacter::GetInitialFormats(GFxTextFormat *ptextFmt, GFxTextParagraphFormat *pparaFmt)
{
    ptextFmt->InitByDefaultValues();
    pparaFmt->InitByDefaultValues();

    if (pDef->FontId.GetIdIndex() != 0)
    {
        GFxResourceBindData rbd = pBinding->GetResourceData(pDef->pFont);
        if (!rbd.pResource)
        {
            GPtr<GFxLog> plog = GetLog();
            if (plog)
            {
                plog->LogError("Error: Resource for font id = %d is not found in text field id = %d, def text = '%s'\n",
                               pDef->FontId.GetIdIndex(), GetId().GetIdIndex(), pDef->DefaultText.ToCStr());
            }
        }
        else if (rbd.pResource->GetResourceType() != GFxResource::RT_Font)
        {
            GPtr<GFxLog> plog = GetLog();
            if (plog)
            {
                plog->LogError("Error: Font id = %d is referring to non-font resource in text field id = %d, "
                               "def text = '%s'\n",
                               pDef->FontId.GetIdIndex(), GetId().GetIdIndex(), pDef->DefaultText.ToCStr());
            }
        }
        else
        {
            GFxFontResource *pfont = static_cast<GFxFontResource *>(rbd.pResource.GetPtr());
            if (pfont)
            {
                ptextFmt->SetFontName(pfont->GetName());
                if (!pDef->IsHtml())
                {
                    ptextFmt->SetBold(pfont->IsBold());
                    ptextFmt->SetItalic(pfont->IsItalic());
                    if (!pDef->DoesUseDeviceFont() && ((unsigned char)(~(pfont->GetFont()->GetFontFlags() >> 6)) & 1))
                    {
                        GPtr<GFxFontHandle> pfontHandle = *new GFxFontHandle(0, pfont);
                        ptextFmt->SetFontHandle(pfontHandle);
                    }
                }
            }
        }
    }

    ptextFmt->SetFontSizeInTwips((UInt)pDef->TextHeight);
    ptextFmt->SetColor(pDef->Color);

    GFxTextParagraphFormat defaultParaFmt;
    switch (pDef->Alignment)
    {
    case GFxEditTextCharacterDef::ALIGN_LEFT:
        pparaFmt->SetAlignment(GFxTextParagraphFormat::Align_Left);
        break;
    case GFxEditTextCharacterDef::ALIGN_RIGHT:
        pparaFmt->SetAlignment(GFxTextParagraphFormat::Align_Right);
        break;
    case GFxEditTextCharacterDef::ALIGN_CENTER:
        pparaFmt->SetAlignment(GFxTextParagraphFormat::Align_Center);
        break;
    case GFxEditTextCharacterDef::ALIGN_JUSTIFY:
        pparaFmt->SetAlignment(GFxTextParagraphFormat::Align_Justify);
        break;
    }

    if (pDef->HasLayout())
    {
        pparaFmt->SetLeftMargin((UInt)TwipsToPixels(pDef->LeftMargin));
        pparaFmt->SetRightMargin((UInt)TwipsToPixels(pDef->RightMargin));
        pparaFmt->SetIndent((SInt)TwipsToPixels(pDef->Indent));
        pparaFmt->SetLeading((SInt)TwipsToPixels(pDef->Leading));
    }
}

// FUNCTION: 0x00925AC0 GFxTextFormat::operator=

// FUNCTION: 0x00925B50
void GASTextFieldProto::getTextFormat(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        UPInt first = 0, last = GFC_MAX_UPINT;
        if (fn.NArgs >= 1)
        {
            GASNumber value = fn.Arg(0).ToNumber(fn.Env);
            if (value >= 0)
                first = (UInt)value;
        }
        if (fn.NArgs >= 2)
        {
            GASNumber value = fn.Arg(1).ToNumber(fn.Env);
            if (value >= 0)
                last = (UInt)value;
        }
        if (first <= last)
        {
            GFxTextFormat textFormat;
            GFxTextParagraphFormat paragraphFormat;
            field->pDocument->GetTextAndParagraphFormat(&textFormat, &paragraphFormat, first, last);

            GPtr<GASTextFormatObject> format = *new GASTextFormatObject(fn.Env);
            format->SetTextFormat(fn.Env->GetSC(), textFormat);
            format->SetParagraphFormat(fn.Env->GetSC(), paragraphFormat);
            fn.Result->SetAsObject(format);
        }
        else
            fn.Result->SetUndefined();
    }
    else
        fn.Result->SetUndefined();
}

// FUNCTION: 0x00925D20
void GASTextFieldProto::setNewTextFormat(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (!HasStyleSheet(*field) && fn.NArgs >= 1)
        {
            GASObject *object = fn.Arg(0).ToObject(fn.Env);
            if (object && object->GetObjectType() == GASObjectInterface::Object_TextFormat)
            {
                GASTextFormatObject *format = static_cast<GASTextFormatObject *>(object);

                const GFxTextFormat *textFormat = field->pDocument->GetDefaultTextFormat();
                const GFxTextParagraphFormat *paragraphFormat = field->pDocument->GetDefaultParagraphFormat();
                field->pDocument->SetDefaultTextFormat(textFormat->Merge(format->TextFormat));
                field->pDocument->SetDefaultParagraphFormat(paragraphFormat->Merge(format->ParagraphFormat));
            }
        }
    }
}

extern "C" void _ReadWriteBarrier(void);

namespace
{
struct LinkMouseSlot
{
    UPInt Index;
    bool Hover, Active;
    UInt8 Reserved[2];
};

__forceinline LinkMouseSlot *MouseSlots(GFxEditTextCharacter::CSSHolder *css)
{
    return reinterpret_cast<LinkMouseSlot *>(&css->UrlZones + 1);
}

__forceinline UInt32 &ZoneActive(GFxEditTextCharacter::CSSHolder::UrlZone &zone)
{
    return reinterpret_cast<UInt32 *>(&zone.SavedFmt + 1)[0];
}

__forceinline UInt32 &ZoneHover(GFxEditTextCharacter::CSSHolder::UrlZone &zone)
{
    return reinterpret_cast<UInt32 *>(&zone.SavedFmt + 1)[1];
}

#pragma inline_depth(0)

__forceinline bool FindUrlRange(GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> *ranges, UPInt count,
                                const GRange *pair, UPInt &i)
{
    do
    {
        if (ranges->Intersects(*pair))
            return true;
        ++i;
        ++ranges;
    } while (i < count);
    return false;
}

} // namespace
#pragma inline_depth()

// From src/ThirdParty_Scaleform/0x00925E10_FUN_00925E10.cpp
// FUNCTION: 0x00925E10
void GFxEditTextCharacter::ApplyLinkStyle(unsigned action, unsigned index, const GRange *pair) throw()
{
    CSSHolder *s = pCSS.pObject;
    if (!s || !s->pASStyleSheet)
        return;

    const char *style = 0;
    GRangeData<CSSHolder::UrlZone> *range;
    switch (action)
    {
    case 0: {
        unsigned slot = index;
        if (MouseSlots(s)[slot].Index > 0)
        {
            if (MouseSlots(s)[slot].Active)
                return;
            MouseSlots(s)[slot].Active = true;
            range = &pCSS->UrlZones.Ranges[MouseSlots(pCSS.pObject)[slot].Index - 1];
            if (ZoneActive(range->GetData()) > 0)
            {
                _ReadWriteBarrier();
                ++ZoneActive(range->GetData());
                return;
            }
        }
        else
        {
            UPInt count = s->UrlZones.Ranges.size();
            UPInt i = 0;
            if (i >= count)
                return;
            if (!FindUrlRange(&s->UrlZones.Ranges[0], count, pair, i))
                return;
            GRangeData<CSSHolder::UrlZone> *base = &pCSS->UrlZones.Ranges[0];
            range = base + i;
            MouseSlots(pCSS.pObject)[slot].Index = ++i;
            MouseSlots(pCSS.pObject)[slot].Active = true;
        }

        if (!range)
            return;
        if (ZoneActive(range->GetData())++)
            return;
        style = "a:active";
        break;
    }
    case 1: {
        if (MouseSlots(s)[index].Index <= 0 || !MouseSlots(s)[index].Active)
            return;
        MouseSlots(pCSS.pObject)[index].Active = false;
        {
            UPInt i = MouseSlots(pCSS.pObject)[index].Index - 1;
            if (!MouseSlots(pCSS.pObject)[index].Hover)
                MouseSlots(pCSS.pObject)[index].Index = 0;
            range = &pCSS->UrlZones.Ranges[i];
        }

        if (ZoneActive(range->GetData()) > 0)
        {
            _ReadWriteBarrier();
            --ZoneActive(range->GetData());
            _ReadWriteBarrier();
            if (ZoneActive(range->GetData()) != 0)
                return;
            if (ZoneHover(range->GetData()) > 0)
                style = "a:hover";
        }
        break;
    }
    case 2: {
        unsigned slot = index;
        if (MouseSlots(s)[slot].Index > 0)
        {
            if (MouseSlots(s)[slot].Hover)
                return;
            MouseSlots(s)[slot].Hover = true;
            range = &pCSS->UrlZones.Ranges[MouseSlots(pCSS.pObject)[slot].Index - 1];
            if (ZoneHover(range->GetData()) > 0)
            {
                _ReadWriteBarrier();
                ++ZoneHover(range->GetData());
                return;
            }
        }
        else
        {
            UPInt count = s->UrlZones.Ranges.size();
            UPInt i = 0;
            if (i >= count)
                return;
            if (!FindUrlRange(&s->UrlZones.Ranges[0], count, pair, i))
                return;
            GRangeData<CSSHolder::UrlZone> *base = &pCSS->UrlZones.Ranges[0];
            range = base + i;
            MouseSlots(pCSS.pObject)[slot].Index = ++i;
            MouseSlots(pCSS.pObject)[slot].Hover = true;
        }

        if (!range || ZoneActive(range->GetData()))
            return;
        if (ZoneHover(range->GetData())++)
            return;
        style = "a:hover";
        break;
    }
    case 3: {
        if (MouseSlots(s)[index].Index <= 0 || !MouseSlots(s)[index].Hover)
            return;
        MouseSlots(pCSS.pObject)[index].Hover = false;
        range = &pCSS->UrlZones.Ranges[MouseSlots(pCSS.pObject)[index].Index - 1];
        if (!MouseSlots(pCSS.pObject)[index].Active)
            MouseSlots(pCSS.pObject)[index].Index = 0;

        if (ZoneHover(range->GetData()) > 0)
        {
            _ReadWriteBarrier();
            --ZoneHover(range->GetData());
            _ReadWriteBarrier();
            if (ZoneHover(range->GetData()) != 0)
                return;
            if (ZoneActive(range->GetData()) > 0)
                style = "a:active";
        }
        break;
    }
    default:
        return;
    }

    if (range->GetData().SavedFmt)
    {
        UPInt start = range->Index, end = start + range->Length;
        GFxTextDocView *document = pDocument;
        document->GetStyledText()->Remove(start, end >= start ? end - start : 0);
        const GFxStyledText *oldText = reinterpret_cast<const GFxStyledText *>(range->GetData().SavedFmt.GetPtr());
        document = pDocument;
        document->GetStyledText()->InsertStyledText(*oldText, start, GFC_MAX_UPINT);
    }

    if (style)
    {
        const GFxTextStyle *selected =
            pCSS->pASStyleSheet->GetTextStyleManager()->GetStyle(GFxTextStyleKey::CSS_Tag, style);
        if (selected)
        {
            const GFxTextStyle *anchor =
                pCSS->pASStyleSheet->GetTextStyleManager()->GetStyle(GFxTextStyleKey::CSS_Tag, "a");
            const GFxTextStyle *link =
                pCSS->pASStyleSheet->GetTextStyleManager()->GetStyle(GFxTextStyleKey::CSS_Tag, "a:link");
            GFxTextFormat format;
            if (anchor)
                format = format.Merge(anchor->TextFormat);
            if (link)
                format = format.Merge(link->TextFormat);
            format = format.Merge(selected->TextFormat);
            pDocument->SetTextFormat(format, range->Index, range->Index + range->Length);
        }
    }
}

// GFxTextKeyMap::AddKeyEntry (GFxTextField_unit.cpp) calls this out of line.
// FUNCTION: 0x009261F0 std::garray_base<GFxTextKeyMap::KeyMapEntry>::insert
template void GTL::garray_base<GFxTextKeyMap::KeyMapEntry, GTL::garray<GFxTextKeyMap::KeyMapEntry> >::insert(
    UPInt, const GFxTextKeyMap::KeyMapEntry &);

// FUNCTION: 0x00926260 std::garray_base<GASValue,std::garray<GASValue> >::push_back

// FUNCTION: 0x00926580 std::garray_base<GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> >::remove

// The non-const overload shares the const one's body (0x0092AC70).
GASObject *GFxEditTextCharacter::GetASObject()
{
    return ASTextFieldObj;
}

// FUNCTION: 0x009265F0 std::garray_base<GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> >::insert

// FUNCTION: 0x00926670 std::ghash_set<std::ghash_node<GASString,GASLazyClassFactory,GASStringHashFunctor>>::set_raw_capacity

// FUNCTION: 0x009267E0
void GFxEditTextCharacter::SetInitialFormatsAsDefault()
{
    GFxTextFormat text;
    GFxTextParagraphFormat paragraph;
    const GFxTextFormat *textFormat = pDocument->GetDefaultTextFormat();
    const GFxTextParagraphFormat *paragraphFormat = pDocument->GetDefaultParagraphFormat();
    if (!pDef->IsEmptyTextDef())
    {
        GetInitialFormats(&text, &paragraph);
        if (textFormat)
            text = textFormat->Merge(text);
        if (paragraphFormat)
            paragraph = paragraphFormat->Merge(paragraph);
    }
    else
    {
        if (textFormat)
            text = *textFormat;
        if (paragraphFormat)
            paragraph = *paragraphFormat;

        GFxTextFormat defaultText;
        GFxTextParagraphFormat defaultParagraph;
        defaultText.InitByDefaultValues();
        defaultParagraph.InitByDefaultValues();
        text = defaultText.Merge(text);
        paragraph = defaultParagraph.Merge(paragraph);
    }
    pDocument->SetDefaultTextFormat(text);
    pDocument->SetDefaultParagraphFormat(paragraph);
}

// FUNCTION: 0x00926AA0
void GFxEditTextCharacter::RemoveIdImageDescAssoc(const char *id)
{
    if (pImageDescAssoc)
    {
        GFxString key(id);
        pImageDescAssoc->remove(key);
    }
}

// FUNCTION: 0x00926AF0
void GFxTextKeyMap::AddKeyEntry(const KeyMapEntry &keyMapEntryArg)
{
    UPInt iVar = GTL::find_lower_bound(Map, keyMapEntryArg, KeyMapEntryComparator());
    Map.insert(iVar, keyMapEntryArg);
}

// FUNCTION: 0x00926B20
GFxTextKeyMap *GFxTextKeyMap::InitWindowsKeyMap()
{
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_EnterSelectionMode, GFxKey::Shift));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_LeaveSelectionMode, GFxKey::Shift, 0, State_Up));

    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Up, GFxKey::Up));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Down, GFxKey::Down));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Left, GFxKey::Left));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Right, GFxKey::Right));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_PageUp, GFxKey::PageUp));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_PageDown, GFxKey::PageDown));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_LineHome, GFxKey::Home));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_LineEnd, GFxKey::End));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_PageHome, GFxKey::PageUp, GFxSpecialKeysState::Key_CtrlPressed));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_PageEnd, GFxKey::PageDown, GFxSpecialKeysState::Key_CtrlPressed));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_DocHome, GFxKey::Home, GFxSpecialKeysState::Key_CtrlPressed));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_DocEnd, GFxKey::End, GFxSpecialKeysState::Key_CtrlPressed));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Backspace, GFxKey::Backspace));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Delete, GFxKey::Delete));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Return, GFxKey::Return));

    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Copy, GFxKey::C, GFxSpecialKeysState::Key_CtrlPressed));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Copy, GFxKey::Insert, GFxSpecialKeysState::Key_CtrlPressed));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Paste, GFxKey::V, GFxSpecialKeysState::Key_CtrlPressed));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Paste, GFxKey::Insert, GFxSpecialKeysState::Key_ShiftPressed));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Cut, GFxKey::X, GFxSpecialKeysState::Key_CtrlPressed));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Cut, GFxKey::Delete, GFxSpecialKeysState::Key_ShiftPressed));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_SelectAll, GFxKey::A, GFxSpecialKeysState::Key_CtrlPressed));
    return this;
}

// FUNCTION: 0x00926EA0 std::garray<GASValue>::~garray

// FUNCTION: 0x00926F20 GASEnvironment::Push<GASValue>

// FUNCTION: 0x009270F0 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::Iterator::InsertBefore

// FUNCTION: 0x00927110 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::Iterator::InsertAfter

// FUNCTION: 0x00927130 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::Iterator::Remove

// From src/ThirdParty_Scaleform/0x009272E0_FUN_009272E0.cpp
// FUNCTION: 0x009272E0 std::ghash_set<std::ghash_node<GASString,Val8,GASStringHashFunctor>,std::ghash_node<GASString,Val8,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,Val8,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,Val8,GASStringHashFunctor>,std::ghash_node<GASString,Val8,GASStringHashFunctor>::node_hashf> >::add<std::ghash_node<GASString,Val8,GASStringHashFunctor> >
void Emit_009272E0(MyHash *h, const GASString &k, const Val8 &v)
{
    h->add(k, v);
    h->set_capacity(16);
}

// FUNCTION: 0x00927410 GASEnvironment::Drop1

// FUNCTION: 0x00927440
void GFxEditTextCharacter::NotifyChanged()
{
    SetDirtyFlag();
    if (!VariableName.IsEmpty())
        UpdateVariable();

    GASEnvironment *env = GetASEnvironment();
    env->Push(GASValue(this));
    GASAsBroadcaster::BroadcastMessage(env, this, env->CreateConstString("onChanged"), 1, env->GetTopIndex());
    env->Drop1();
}

// FUNCTION: 0x00927540 GFxMovieRoot::ActionEntry::~ActionEntry

// FUNCTION: 0x009275A0
void GFxEditTextCharacter::ReplaceText(const wchar_t *ptext, UPInt beginPos, UPInt endPos, UPInt textLen)
{
    if (pDocument->HasEditorKit())
    {
        textLen = pDocument->ReplaceText(ptext, beginPos, endPos, textLen);
        pDocument->GetEditorKit()->SetCursorPos(beginPos + textLen, false);
        NotifyChanged();
    }
}

// Inserts the composition string (or the given text) at its position, clipped to the
// maximum length, then clears it and moves the cursor after the inserted text.
// FUNCTION: 0x009275F0
void GFxEditTextCharacter::CommitCompositionString(const wchar_t *pstr, UPInt len)
{
    if (pDocument->HasEditorKit())
    {
        GPtr<GFxTextCompositionString> cs = pDocument->GetEditorKit()->GetCompositionString();
        if (!pstr)
        {
            pstr = cs->GetText();
            len = cs->GetLength();
        }
        else if (len == GFC_MAX_UPINT)
        {
            len = gfc_wcslen(pstr);
        }
        if (pDocument->HasMaxLength() && pDocument->GetLength() + len > pDocument->GetMaxLength())
            len = pDocument->GetMaxLength() - pDocument->GetLength();
        pDocument->GetStyledText()->InsertString(pstr, cs->GetPosition(), len, cs->GetDefaultTextFormat(),
                                                 pDocument->GetDefaultParagraphFormat());
        cs->SetText(L"");
        UPInt newCursorPos = cs->GetPosition() + len;
        cs->SetPosition(newCursorPos);
        pDocument->GetEditorKit()->SetCursorPos(newCursorPos, false);
        NotifyChanged();
    }
}

// From src/ThirdParty_Scaleform/0x009276F0_FUN_009276F0.cpp
// FUNCTION: 0x009276F0
GFxTextKeyMap::GFxTextKeyMap() : GFxState(GFxState::State_TextKeyMap)
{
}

// FUNCTION: 0x00927730 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::SetRange

// FUNCTION: 0x00927C90 std::ghash_set<std::ghash_node<GASString,GASLazyClassFactory,GASStringHashFunctor> >::add<std::ghash_node<GASString,GASLazyClassFactory,GASStringHashFunctor>::node_ref>

// FUNCTION: 0x00927E00 std::ghash_set<GFxString,GPtr<GFxTextImageDesc> >::add

// FUNCTION: 0x00927F90
void GFxEditTextCharacter::TextDocumentListener::FUN_00927F90(GFxTextDocView &)
{
    GFxEditTextCharacter *field = reinterpret_cast<GFxEditTextCharacter *>(
        reinterpret_cast<char *>(this) - offsetof(GFxEditTextCharacter, TextDocListener));
    GASEnvironment *env = field->GetASEnvironment();
    GFxMovieRoot::ActionEntry action;
    action.SetAction(field, FUN_00923640, NULL);
    if (!env->GetMovieRoot()->HasActionEntry(action))
    {
        GASValueArray args;
        args.push_back(GASValue(env->CreateConstString("onScroller")));
        args.push_back(GASValue(field));
        env->GetMovieRoot()->InsertEmptyAction()->SetAction(field, FUN_00923640, &args);
    }
}

// FUNCTION: 0x009281E0
void GFxEditTextCharacter::TextDocumentListener::View_OnHScroll(GFxTextDocView &view, UInt)
{
    FUN_00927F90(view);
}

// Forwards View_OnMaxScrollChanged (slot 4) to the onScroller handler
// FUN_00927F90.
// FUNCTION: 0x009281F0
void GFxEditTextCharacter::TextDocumentListener::View_OnMaxScrollChanged(GFxTextDocView &view)
{
    FUN_00927F90(view);
}

// The editor changed the text: the owner notifies its listeners (onChanged).
// FUNCTION: 0x00928200
void GFxEditTextCharacter::TextDocumentListener::Editor_OnChanged(GFxTextEditorKit &)
{
    GFxEditTextCharacter *owner = reinterpret_cast<GFxEditTextCharacter *>(
        reinterpret_cast<char *>(this) - offsetof(GFxEditTextCharacter, TextDocListener));
    owner->NotifyChanged();
}

// FUNCTION: 0x00928250 std::ghash_set<std::ghash_node<enum GASBuiltinType,GPtr<GASObject>,std::gfixed_size_hash<enum GASBuiltinType> >,std::ghash_node<enum GASBuiltinType,GPtr<GASObject>,std::gfixed_size_hash<enum GASBuiltinType> >::node_hashf,std::ghash_node<enum GASBuiltinType,GPtr<GASObject>,std::gfixed_size_hash<enum GASBuiltinType> >::node_althashf,std::ghashset_entry<std::ghash_node<enum GASBuiltinType,GPtr<GASObject>,std::gfixed_size_hash<enum GASBuiltinType> >,std::ghash_node<enum GASBuiltinType,GPtr<GASObject>,std::gfixed_size_hash<enum GASBuiltinType> >::node_hashf> >::add<std::ghash_node<enum GASBuiltinType,GPtr<GASObject>,std::gfixed_size_hash<enum GASBuiltinType> >::node_ref>

// FUNCTION: 0x009282A0 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::SetRange

// From src/ThirdParty_Scaleform/0x00928520_GASTextFieldProto_updateImageSubstitution.cpp
// FUNCTION: 0x00928520
void GASTextFieldProto::updateImageSubstitution(const GASFnCall &fn)
{
    fn.Result->SetBool(false);
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *pthis = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 1)
        {
            GASString idStr = fn.Arg(0).ToString(fn.Env);
            if (pthis->pImageDescAssoc)
            {
                GPtr<GFxTextImageDesc> *pdesc;
                {
                    GFxString key(idStr.ToCStr());
                    pdesc = pthis->pImageDescAssoc->get(key);
                }
                if (pdesc)
                {
                    GFxTextImageDesc *desc = *pdesc;
                    if (fn.NArgs >= 2)
                    {
                        if (fn.Arg(1).IsNull() || fn.Arg(1).IsUndefined())
                        {
                            GFxTextDocView::ImageSubstitutor *pimgSubst = pthis->pDocument->CreateImageSubstitutor();
                            if (pimgSubst)
                            {
                                pimgSubst->RemoveImageDesc(desc);
                                pthis->pDocument->SetCompleteReformatReq();
                                pthis->RemoveIdImageDescAssoc(idStr.ToCStr());
                                pthis->SetDirtyFlag();
                            }
                        }
                        else
                        {
                            GASObject *pobj = fn.Arg(1).ToObject(fn.Env);
                            if (pobj && pobj->GetObjectType() == GASObjectInterface::Object_BitmapData)
                            {
                                GASBitmapData *pbmp = static_cast<GASBitmapData *>(pobj);
                                GFxImageResource *pimgRes = pbmp->GetImage();
                                GPtr<GFxShapeWithStyles> pshape = *new GFxShapeWithStyles(0x1fe2);
                                pshape->SetToImage(pimgRes, true);
                                desc->pImageShape = pshape;
                                pthis->SetDirtyFlag();
                            }
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x00928700 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::InsertRange

// FUNCTION: 0x009287C0 GFxTextDocView::ClearImageSubstitutor

// From src/ThirdParty_Scaleform/0x009287F0_FUN_009287F0.cpp
// FUNCTION: 0x009287F0
void GFxEditTextCharacter::FUN_009287F0()
{
    if (pCSS)
    {
        memset(&pCSS->UrlZones + 1, 0, 0x20);
        pCSS->UrlZones.RemoveAll();
        GFxStyledText *ptext;
        static_cast<GFxStyledText *volatile &>(ptext) = pDocument->GetStyledText();
        GFxString curUrl;
        UInt count = ptext->GetParagraphsCount();
        SPInt start = 0;
        UPInt length = 0;
        UInt32 zoneStorage[sizeof(CSSHolder::UrlZone) / sizeof(UInt32)];
        for (UInt i = 0; i < count; ++i)
        {
            const GFxTextParagraph *ppara = ptext->GetParagraph(i);
            GFxTextParagraph::FormatRunIterator it = ppara->GetIterator();
            for (; !it.IsFinished(); ++it)
            {
                SPInt pos = it->Index + ppara->GetStartIndex();
                if (it->pFormat->IsUrlSet())
                {
                    if (!curUrl.IsEmpty())
                    {
                        if (strcmp(curUrl.ToCStr(), it->pFormat->GetUrl().ToCStr()) != 0)
                        {
                            zoneStorage[1] = 0;
                            zoneStorage[2] = 0;
                            GFxStyledText *copied = pDocument->GetStyledText()->CopyStyledText(start, start + length);
                            zoneStorage[0] = reinterpret_cast<UInt32>(copied);
                            pCSS->UrlZones.InsertRange(start, length,
                                                       *reinterpret_cast<CSSHolder::UrlZone *>(zoneStorage));
                            curUrl.Clear();
                            if (copied)
                                copied->Release();
                        }
                        else
                        {
                            length += it->Length;
                        }
                    }
                    if (curUrl.IsEmpty())
                    {
                        start = pos;
                        length = it->Length;
                        curUrl = it->pFormat->GetUrl();
                    }
                }
            }
        }
        if (!curUrl.IsEmpty())
        {
            zoneStorage[1] = 0;
            zoneStorage[2] = 0;
            GFxStyledText *copied = pDocument->GetStyledText()->CopyStyledText(start, start + length);
            zoneStorage[0] = reinterpret_cast<UInt32>(copied);
            pCSS->UrlZones.InsertRange(start, length, *reinterpret_cast<CSSHolder::UrlZone *>(zoneStorage));
            if (copied)
                copied->Release();
        }
    }
}

// FUNCTION: 0x00928AA0
void GFxEditTextCharacter::ClearIdImageDescAssoc()
{
    delete pImageDescAssoc;
    pImageDescAssoc = NULL;
}

// FUNCTION: 0x00928AD0
void GFxEditTextCharacter::CSSHolderPtr::Delete(CSSHolder *p)
{
    delete p;
}

// FUNCTION: 0x00928B10 GASGlobalContext::AddBuiltinClassRegistry<GASStyleSheetCtorFunction>

// FUNCTION: 0x00928BB0
void GFxEditTextCharacter::SetTextValue(const char *pnewText, bool html)
{
    if (pCSS && pCSS->pASStyleSheet)
        html = true;
    unkC8 = pnewText;
    if (html)
        Flags |= Flags_OriginalIsHtml;
    else
        Flags &= ~Flags_OriginalIsHtml;
    const char *ptext = unkC8.ToCStr();
    bool translated = false;
    bool changed = false;
    if (!IsNoTranslate())
    {
        GPtr<GFxTranslator> ptrans = GetMovieRoot()->GetTranslator();
        if (ptrans)
        {
            GFxWStringBuffer::Reserve<512> reserveOut, reserveIn;
            GFxWStringBuffer outBuf(reserveOut), inBuf(reserveIn);
            if (html && !ptrans->CanReceiveHtml())
            {
                SetInitialFormatsAsDefault();
                pDocument->ParseHtml(ptext, GFC_MAX_UPINT, IsCondenseWhite(), 0,
                                     pCSS && pCSS->pASStyleSheet ? pCSS->pASStyleSheet->GetTextStyleManager() : 0);
                GFxWStringBuffer tmpBuf;
                pDocument->GetStyledText()->GetText(&tmpBuf);
                if (ptrans->NeedStripNewLines())
                    tmpBuf.StripTrailingNewLines();
                translated = ptrans->Translate(&outBuf, tmpBuf.ToWStr());
            }
            else
            {
                inBuf.Resize(GUTF8Util::GetLength(ptext) + 1);
                GUTF8Util::DecodeString(inBuf.GetBuffer(), ptext);
                translated = ptrans->Translate(&outBuf, inBuf.ToWStr());
            }
            if (translated)
            {
                if (ptrans->CanReturnHtml())
                {
                    SetInitialFormatsAsDefault();
                    GFxStyledText::HTMLImageTagInfoArray imageInfoArray;
                    pDocument->ParseHtml(outBuf.ToWStr(), GFC_MAX_UPINT, IsCondenseWhite(), &imageInfoArray,
                                         pCSS && pCSS->pASStyleSheet ? pCSS->pASStyleSheet->GetTextStyleManager() : 0);
                    if (imageInfoArray.size() > 0)
                        ProcessImageTags(imageInfoArray);
                }
                else
                    pDocument->SetText(outBuf.ToWStr());
                changed = true;
            }
        }
    }
    if (translated)
        goto done;
    if (html)
    {
        SetInitialFormatsAsDefault();
        GFxStyledText::HTMLImageTagInfoArray imageInfoArray;
        pDocument->ParseHtml(ptext, GFC_MAX_UPINT, IsCondenseWhite(), &imageInfoArray,
                             pCSS && pCSS->pASStyleSheet ? pCSS->pASStyleSheet->GetTextStyleManager() : 0);
        if (imageInfoArray.size() > 0)
            ProcessImageTags(imageInfoArray);
    }
    else
        pDocument->SetText(ptext);
done:
    GFxTextDocView *current = pDocument;
    if (current->GetEditorKit())
    {
        bool readOnly = current->GetEditorKit()->IsReadOnly();
        _ReadWriteBarrier();
        if (!readOnly)
        {
            UPInt length = current->GetStyledText()->GetLength();
            if (pDocument->GetEditorKit()->GetCursorPos() > length)
                pDocument->GetEditorKit()->SetCursorPos(length, false);
        }
    }
    if (pCSS && pCSS->pASStyleSheet && pDocument->MayHaveUrl())
        FUN_009287F0();
    if (changed)
        NotifyChanged();
    SetNeedUpdateGeomData();
}

// FUNCTION: 0x00928FD0
void GFxEditTextCharacter::AddIdImageDescAssoc(const char *id, GFxTextImageDesc *image)
{
    if (!pImageDescAssoc)
        pImageDescAssoc = new ImageDescHash;
    GPtr<GFxTextImageDesc> value(image);
    pImageDescAssoc->set(id, value);
}

// Builds one image substitution (subString, image, size, base line, id) from a
// setImageSubstitutions element.
// FUNCTION: 0x00929080
void GFxEditTextCharacter::ProceedImageSubstitution(const GASFnCall &fnArg, int idxArg, const GASValue *veArg)
{
    if (veArg && veArg->IsObject())
    {
        GASObject *eobjVar = veArg->ToObject(fnArg.Env);
        GASSERT(eobjVar);
        GASValue valVar;
        GFxTextDocView::ImageSubstitutor *imgSubstVar = pDocument->CreateImageSubstitutor();
        if (!imgSubstVar)
            return;
        GFxTextDocView::ImageSubstitutor::Element isElemVar;
        if (eobjVar->GetConstMemberRaw(fnArg.Env->GetSC(), "subString", &valVar))
        {
            GASString strVar = valVar.ToString(fnArg.Env);
            UPInt wstrLenVar = strVar.GetLength();
            wstrLenVar =
                GTL::gpmin(wstrLenVar, (UPInt)(sizeof(isElemVar.SubString) / sizeof(isElemVar.SubString[0]) - 1));

            GUTF8Util::DecodeString(isElemVar.SubString, strVar.ToCStr(), wstrLenVar + 1);
            isElemVar.SubStringLen = (UByte)wstrLenVar;

            if (isElemVar.SubStringLen > 15)
            {
                LogScriptWarning("%s.setImageSubstitutions() failed for #%d element - length of "
                                 "subString should not exceed 15 characters\n",
                                 GetName().ToCStr(), idxArg);
                return;
            }
        }
        else
        {

            LogScriptWarning("%s.setImageSubstitutions() failed for #%d element - "
                             "subString should be specified\n",
                             GetName().ToCStr(), idxArg);
            return;
        }
        GPtr<GFxShapeWithStyles> imgShapeVar;
        Float screenWidthVar = 0, screenHeightVar = 0;
        Float origWidthVar = 0, origHeightVar = 0;
        Float baseLineXVar = 0, baseLineYVar = 0;
        const char *idStrVar = NULL;
        if (eobjVar->GetConstMemberRaw(fnArg.Env->GetSC(), "image", &valVar))
        {
            GASObject *iobjVar = valVar.ToObject(fnArg.Env);
            if (iobjVar && iobjVar->GetObjectType() == Object_BitmapData)
            {
                GASBitmapData *bmpDataVar = static_cast<GASBitmapData *>(iobjVar);
                GFxImageResource *imgResVar = bmpDataVar->GetImage();
                imgShapeVar = *new GFxShapeWithStyles(0x1FE2);
                imgShapeVar->SetToImage(imgResVar, true);

                screenWidthVar = origWidthVar = (Float)PixelsToTwips(imgResVar->GetWidth());
                screenHeightVar = origHeightVar = (Float)PixelsToTwips(imgResVar->GetHeight());
                if (origWidthVar == 0 || origHeightVar == 0)
                {
                    LogScriptWarning("%s.setImageSubstitutions() failed for #%d element "
                                     "- image has one zero dimension\n",
                                     GetName().ToCStr(), idxArg);
                    return;
                }
            }
        }
        if (!imgShapeVar)
        {
            LogScriptWarning("%s.setImageSubstitutions() failed for #%d element - "
                             "'image' is not specified or not a BitmapData\n",
                             GetName().ToCStr(), idxArg);
            return;
        }
        if (eobjVar->GetConstMemberRaw(fnArg.Env->GetSC(), "width", &valVar))
        {
            GASNumber vVar = valVar.ToNumber(fnArg.Env);
            screenWidthVar = (Float)PixelsToTwips(vVar);
        }
        if (eobjVar->GetConstMemberRaw(fnArg.Env->GetSC(), "height", &valVar))
        {
            GASNumber vVar = valVar.ToNumber(fnArg.Env);
            screenHeightVar = (Float)PixelsToTwips(vVar);
        }
        if (eobjVar->GetConstMemberRaw(fnArg.Env->GetSC(), "baseLineX", &valVar))
        {
            GASNumber vVar = valVar.ToNumber(fnArg.Env);
            baseLineXVar = (Float)PixelsToTwips(vVar);
        }
        if (eobjVar->GetConstMemberRaw(fnArg.Env->GetSC(), "baseLineY", &valVar))
        {
            GASNumber vVar = valVar.ToNumber(fnArg.Env);
            baseLineYVar = (Float)PixelsToTwips(vVar);
        }
        else
        {

            baseLineYVar = origHeightVar - PixelsToTwips(1.0f);
        }
        if (eobjVar->GetConstMemberRaw(fnArg.Env->GetSC(), "id", &valVar))
        {
            idStrVar = valVar.ToString(fnArg.Env).ToCStr();
        }

        isElemVar.pImageDesc = *new GFxTextImageDesc;
        GASSERT(isElemVar.pImageDesc);
        isElemVar.pImageDesc->pImageShape = imgShapeVar;
        isElemVar.pImageDesc->BaseLineX = (SInt)baseLineXVar;
        isElemVar.pImageDesc->BaseLineY = (SInt)baseLineYVar;
        isElemVar.pImageDesc->ScreenWidth = (UInt)screenWidthVar;
        isElemVar.pImageDesc->ScreenHeight = (UInt)screenHeightVar;
        if (idStrVar)
            AddIdImageDescAssoc(idStrVar, isElemVar.pImageDesc);
        isElemVar.pImageDesc->Matrix.AppendTranslation(-baseLineXVar, -baseLineYVar);
        isElemVar.pImageDesc->Matrix.AppendScaling(screenWidthVar / origWidthVar, screenHeightVar / origHeightVar);

        imgSubstVar->AddImageDesc(isElemVar);
        pDocument->SetCompleteReformatReq();
        SetDirtyFlag();
    }
}

// FUNCTION: 0x009296A0
void GASTextFieldProto::setImageSubstitutions(const GASFnCall &fn)
{
    fn.Result->SetBool(false);
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 1)
        {
            if (fn.Arg(0).IsNull())
            {
                field->ClearIdImageDescAssoc();
                field->pDocument->ClearImageSubstitutor();
                field->pDocument->SetCompleteReformatReq();
                return;
            }
            GASObject *object = fn.Arg(0).ToObject(fn.Env);
            if (object)
            {
                if (object->GetObjectType() == GASObjectInterface::Object_Array)
                {
                    GASArrayObject *array = static_cast<GASArrayObject *>(object);
                    int count = array->GetSize();
                    for (int i = 0; i < count; ++i)
                        field->ProceedImageSubstitution(fn, i, array->GetElementPtr(i));
                }
                else
                    field->ProceedImageSubstitution(fn, 0, &fn.Arg(0));
            }
            else
            {
                field->LogScriptWarning("%s.setImageSubstitutions() failed: parameter should "
                                        "be either 'null', object or array\n",
                                        field->GetName().ToCStr());
            }
        }
    }
}

// FUNCTION: 0x009297C0
GASTextFieldObject::GASTextFieldObject(GASStringContext *psc, GASObject *pprototype) : GASObject()
{
    pIMECompositionStringStyles = 0;
    Set__proto__(psc, pprototype);
}

// FUNCTION: 0x00929820 GASTextFieldObject::GetASCharacter

// FUNCTION: 0x00929890
GASTextFieldObject::GASTextFieldObject(GASEnvironment *penv) : GASObject()
{
    pIMECompositionStringStyles = 0;
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_TextField));
}

// FUNCTION: 0x00929900
GASTextFieldObject::GASTextFieldObject(GASGlobalContext *gCtxt, GFxASCharacter *ptextfield)
    : GASObject(), pTextField(ptextfield)
{
    GASEnvironment *penv = ptextfield->GetASEnvironment();
    Set__proto__(penv->GetSC(), gCtxt->GetPrototype(GASBuiltin_TextField));
    pIMECompositionStringStyles = 0;
}

// FUNCTION: 0x009299A0
GASTextFieldObject::~GASTextFieldObject()
{
    delete pIMECompositionStringStyles;
}

// FUNCTION: 0x00929AF0 GASString::CompareBuiltIn_CaseCheck
bool (GASString::*CompareActionBuiltin())(const GASString &, bool) const
{
    return &GASString::CompareBuiltIn_CaseCheck;
}

// FUNCTION: 0x00929B40
GASObject *GASTextFieldCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASTextFieldObject(penv);
}

// FUNCTION: 0x00929B70
bool GFxEditTextCharacter::UpdateTextFromVariable()
{
    if (!VariableName.IsEmpty())
    {
        GASEnvironment *penv = GetASEnvironment();
        if (!penv)
            return false;
        GASValue val;
        if (penv->GetVariable(VariableName, &val))
        {
            if (!val.IsEqual(penv, VariableVal))
            {
                VariableVal = val;
                GASString str = val.ToString(penv);
                SetTextValue(str.ToCStr(), false);
                return true;
            }
        }
        else
            SetTextValue("", false);
        return false;
    }
    return true;
}

// FUNCTION: 0x00929C80
GASTextFieldProto::GASTextFieldProto(GASStringContext *context, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASTextFieldObject>(context, prototype, constructor)
{
    GASAsBroadcaster::InitializeProto(context, this);
    InitFunctionMembers(context, g_gasTextFieldCharacterFunctionTable, prototype);
    SetConstMemberRaw(context, "scroll", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(context, "hscroll", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(context, "maxscroll", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(context, "maxhscroll", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);

    SetConstMemberRaw(context, "background", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(context, "backgroundColor", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(context, "border", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(context, "borderColor", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(context, "bottomScroll", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(context, "mouseWheelEnabled", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);

    InitFunctionMembers(context, g_gasTextFieldFunctionTable, NULL);

    SetIMECompositionStringStyles(GFxTextCompositionString::GetDefaultStyles());
}

// FUNCTION: 0x00929F30
GASFunctionRef GASTextFieldCtorFunction::Register(GASGlobalContext *pgc)
{
    GASStringContext sc(pgc, 8);
    GASFunctionRef ctor(*new GASTextFieldCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASTextFieldProto(&sc, pgc->GetPrototype(GASBuiltin_Object), ctor);
    pgc->SetPrototype(GASBuiltin_TextField, proto);
    pgc->pGlobal->SetMemberRaw(&sc, pgc->GetBuiltin(GASBuiltin_TextField), GASValue(ctor));
    pgc->AddBuiltinClassRegistry<GASBuiltin_StyleSheet, GASStyleSheetCtorFunction>(&sc, ctor.GetObjectPtr());
    return ctor;
}

// FUNCTION: 0x0092A0B0
GFxEditTextCharacter::GFxEditTextCharacter(GFxEditTextCharacterDef *def, GFxMovieDefImpl *pbindingDefImpl,
                                           GFxASCharacter *parent, GFxResourceId id)
    : GASTextField(pbindingDefImpl, parent, id), pDef(def),
      VariableName(parent->GetASEnvironment()->CreateString(def->VariableName))
{
    pImageDescAssoc = NULL;
    pBinding = &pbindingDefImpl->GetResourceBinding();

    Flags = 0;

    Alignment = def->Alignment;
    SetPassword(def->IsPassword());
    SetHtml(def->IsHtml());
    SetMouseWheelEnabled(true);
    pShadow = 0;

    BackgroundColor = GColor(255, 255, 255, 0);
    BorderColor = GColor(0, 0, 0, 0);
    if (def->IsBorder())
    {
        BackgroundColor.SetAlpha(255);
        BorderColor.SetAlpha(255);
    }

    ASTextFieldObj = *new GASTextFieldObject(GetGC(), this);
    pProto = ASTextFieldObj->Get__proto__();

    GASAsBroadcaster::InitializeInstance(parent->GetASEnvironment()->GetSC(), this);
    GASAsBroadcaster::AddListener(parent->GetASEnvironment(), this, this);

    GPtr<GFxTextAllocator> ptextAlloc = parent->GetMovieRoot()->GetTextAllocator();
    pDocument = *new GFxTextDocView(ptextAlloc, parent->GetFontManager(), GetLog());
    pDocument->SetDocumentListener(&TextDocListener);
    pDocument->GetStyledText()->SetNewLine0D();

    SetInitialFormatsAsDefault();

    if (def->MaxLength > 0)
        pDocument->SetMaxLength(UPInt(def->MaxLength));

    pDocument->SetViewRect(def->TextRect);
    if (def->DoesUseDeviceFont())
    {
        pDocument->SetUseDeviceFont();
        pDocument->SetAAForReadability();
    }
    if (def->IsMultiline())
        pDocument->SetMultiline();
    else
        pDocument->ClearMultiline();

    const bool autoSizeByX = (def->IsAutoSize() && !(def->IsWordWrap() && def->IsMultiline()));
    const bool autoSizeByY = (def->IsAutoSize());
    if (autoSizeByX)
        pDocument->SetAutoSizeX();
    if (autoSizeByY)
        pDocument->SetAutoSizeY();
    if (def->IsWordWrap())
        pDocument->SetWordWrap();
    if (IsPassword())
        pDocument->SetPasswordMode();
    if (pDef->IsAAForReadability())
        pDocument->SetAAForReadability();
    if (!IsReadOnly() || pDef->IsSelectable())
    {
        CreateEditorKit();
    }

    if (pDef->DefaultText.GetLength() > 0)
    {
        bool varExists = false;
        if (!VariableName.IsEmpty())
        {
            GASEnvironment *penv = GetASEnvironment();
            if (penv)
            {
                GASValue val;
                varExists = penv->GetVariable(VariableName, &val);
            }
        }
        if (!varExists)
        {
            SetTextValue(pDef->DefaultText.ToCStr(), IsHtml());
            UpdateVariable();
        }
    }
    else
    {
        SetTextValue("", IsHtml());
    }

    UpdateTextFromVariable();

    pDocument->Format();
}

// FUNCTION: 0x0092A5A0 GASValue::SetInt

// From src/ThirdParty_Scaleform/0x0092A5D0_FUN_0092A5D0.cpp
// FUNCTION: 0x0092A5D0
void GFxTextFilter::UpdateShadowOffset()
{
    float angleRadians = (float)ShadowAngle * 3.1415927410125732 / 1800.0;
    double distanceValue = (double)ShadowDistance;
    ShadowOffsetX = (short)(cos(angleRadians) * distanceValue);
    ShadowOffsetY = (short)(sin(angleRadians) * distanceValue);
}

// FUNCTION: 0x0092A650 GFxASCharacter::GeomDataType::GeomDataType

// FUNCTION: 0x0092A6A0 GASEnvironment::CreateString
GASString (GASEnvironment::*MakeActionStringFromBytes())(const char *) const
{
    return &GASEnvironment::CreateString;
}

// FUNCTION: 0x0092A6D0 GASStringContext::CompareConstString_CaseCheck
bool (GASStringContext::*CompareContextConstant())(const GASString &, const char *)
{
    return &GASStringContext::CompareConstString_CaseCheck;
}

// FUNCTION: 0x0092A760 GFxTextDocView::GetBlurX

// FUNCTION: 0x0092A780 GFxTextDocView::GetBlurY

// FUNCTION: 0x0092A7A0 GFxTextDocView::GetBlurStrength

// FUNCTION: 0x0092A7C0 GFxTextDocView::GetShadowBlurX

// FUNCTION: 0x0092A7E0 GFxTextDocView::GetShadowBlurY

// FUNCTION: 0x0092A800 GFxTextDocView::GetShadowStrength

// FUNCTION: 0x0092A820 GFxTextDocView::SetKnockOut

// FUNCTION: 0x0092A840 GFxTextDocView::SetHideObject

// FUNCTION: 0x0092A860 GFxTextDocView::SetShadowQuality

// FUNCTION: 0x0092A880 GFxTextDocView::SetShadowAngle

// FUNCTION: 0x0092A8C0 GFxTextDocView::GetShadowAngle

// FUNCTION: 0x0092A8E0 GFxTextDocView::SetShadowDistance

// FUNCTION: 0x0092A910 GFxTextDocView::GetShadowDistance

// FUNCTION: 0x0092A930 GFxTextDocView::GetShadowAlpha

// FUNCTION: 0x0092A950 GFxTextDocView::SetVAlignment

// FUNCTION: 0x0092A970
// Tests for a NaN using the binary64 exponent and fraction.
int FUN_0092A970(double number)
{
    union {
        double value;
        unsigned __int64 bits;
    } representation;
    representation.value = number;
    return (representation.bits & 0x7ff0000000000000ui64) == 0x7ff0000000000000ui64 &&
           (representation.bits & 0x000fffffffffffffui64) != 0;
}

// FUNCTION: 0x0092A9B0 GFxMovieRoot::GetMouseState

// FUNCTION: 0x0092A9D0 GFxEditTextCharacter::SetCondenseWhite

// FUNCTION: 0x0092A9F0 GFxEditTextCharacter::SetHandCursor

// FUNCTION: 0x0092AA10 GFxEditTextCharacter::SetNoTranslate

// FUNCTION: 0x0092AA30 GFxEditTextCharacter::SetUseRichClipboard

// FUNCTION: 0x0092AA50 GFxEditTextCharacter::SetAlwaysShowSelection

// FUNCTION: 0x0092AA70 GFxEditTextCharacter::SetNoAutoSelection

// FUNCTION: 0x0092AA90 GFxEditTextCharacter::SetIMEDisabledFlag

// FUNCTION: 0x0092AAB0 GFxEditTextCharacter::GetTextValue

// FUNCTION: 0x0092AAC0
UInt32 GFxEditTextCharacter::GetStandardMemberBitMask() const
{
    return M_BitMask_PhysicalMembers | M_BitMask_CommonMembers | (1 << M_target) | (1 << M_url) | (1 << M_filters) |
           (1 << M_tabEnabled) | (1 << M_tabIndex) | (1 << M_quality) | (1 << M_highquality) | (1 << M_soundbuftime) |
           (1 << M_xmouse) | (1 << M_ymouse);
}

// FUNCTION: 0x0092AB00 [thunk]:GFxEditTextCharacter::GetObjectType`adjustor{108}'

// FUNCTION: 0x0092AB10 GFxCharacter::GetWorldMatrix

// FUNCTION: 0x0092AB30 GFxTextDocView::SetShadowColor

// FUNCTION: 0x0092AB50 GFxTextDocView::GetFontScaleFactor

// FUNCTION: 0x0092AB70 GFxTextFilter::operator=

// Re-reads the translator's wrapping capability into the listener's handler mask.
// FUNCTION: 0x0092AC10
void GFxEditTextCharacter::TextDocumentListener::UpdateLineFormatHandler()
{
    GFxEditTextCharacter *owner = reinterpret_cast<GFxEditTextCharacter *>(
        reinterpret_cast<char *>(this) - offsetof(GFxEditTextCharacter, TextDocListener));
    GPtr<GFxTranslator> translator = owner->GetMovieRoot()->GetTranslator();
    if (translator && translator->HandlesCustomWordWrapping())
        HandlersMask |= Mask_OnLineFormat;
    else
        HandlersMask &= ~Mask_OnLineFormat;
}

// Returns ASTextFieldObj at offset 0xEC (GFxEditTextCharacter::GetASObject,
// slots 53/54).
// FUNCTION: 0x0092AC70
GASObject *GFxEditTextCharacter::GetASObject() const
{
    return ASTextFieldObj;
}

// FUNCTION: 0x0092AC80 GFxEditTextCharacter::UpdateAutosizeSettings

// FUNCTION: 0x0092AD00
GFxASCharacter *GFxEditTextCharacter::GetTopMostMouseEntity(const GPointF &pt, bool testAll,
                                                            const GFxASCharacter *ignoreMC)
{
    if (IsHitTestDisableFlagSet() || !GetVisible())
        return 0;
    if (ignoreMC == this)
        return 0;

    Matrix m = GetMatrix();
    GPointF p;
    m.TransformByInverse(&p, pt);

    if (ClipDepth == 0 && PointTestLocal(p, HitTest_TestShape))
    {
        if (testAll || IsSelectable() ||
            (!IsSelectable() && IsHtml() && pDocument->MayHaveUrl() && pDocument->IsUrlAtPoint(p.x, p.y)))
            return this;

        GFxASCharacter *parent = GetParent();
        while (parent && parent->IsSprite())
        {
            if (static_cast<GFxSprite *>(parent)->ActsAsButton() && (!ignoreMC || parent != ignoreMC))
                return parent;
            parent = parent->GetParent();
        }
    }
    return 0;
}

// FUNCTION: 0x0092AE50
bool GFxEditTextCharacter::IsTabable() const
{
    if (GetVisible() && !IsReadOnly())
    {
        if (!IsTabEnabledFlagDefined())
        {
            GASObject *prototype = pProto;
            if (prototype)
            {
                GASValue value;
                GASEnvironment *environment = const_cast<GASEnvironment *>(GetASEnvironment());
                if (prototype->GetMemberRaw(environment->GetSC(), environment->CreateConstString("tabEnabled"), &value))
                    return value.ToBool(environment);
            }
        }
        return !IsTabEnabledFlagFalse();
    }
    return false;
}

// FUNCTION: 0x0092AF80
bool GFxEditTextCharacter::DoesAcceptMouseFocus() const
{
    return !IsReadOnly() || IsSelectable();
}

// FUNCTION: 0x0092AFD0
UInt GFxEditTextCharacter::GetCursorType() const
{
    if (IsHandCursor())
        return GFxMouseCursorEvent::HAND;
    return IsSelectable() ? GFxMouseCursorEvent::IBEAM : GFxMouseCursorEvent::ARROW;
}

// FUNCTION: 0x0092B020
bool GFxEditTextCharacter::PointTestLocal(const GPointF &pt, UInt8 hitTestMask) const
{
    if (IsHitTestDisableFlagSet())
        return false;
    if ((hitTestMask & HitTest_IgnoreInvisible) && !GetVisible())
        return false;
    const GRectF &r = pDocument->GetViewRect();
    return r.Contains(pt);
}

// FUNCTION: 0x0092B0B0 GFxEditTextCharacter::ResetBlink

// FUNCTION: 0x0092B0F0
void GFxEditTextCharacter::SetSelection(SPInt beginIndex, SPInt endIndex)
{
    if (!pDocument->GetEditorKit())
        CreateEditorKit();
    GFxTextEditorKit *kit = pDocument->GetEditorKit();
    if (kit)
    {
        if (beginIndex == -1 || endIndex == -1)
            kit->ClearSelection();
        else
            kit->SetSelection(beginIndex, endIndex);
        SetTextFieldDirty(this);
    }
}

// FUNCTION: 0x0092B160
SPInt GFxEditTextCharacter::GetCaretIndex()
{
    if (!IsReadOnly() || IsSelectable())
    {
        GFxTextEditorKit *kit = pDocument->GetEditorKit();
        if (kit)
            return kit->GetCursorPos();
    }
    return -1;
}

// FUNCTION: 0x0092B1C0
UPInt GFxEditTextCharacter::GetBeginIndex()
{
    if (!IsReadOnly() || IsSelectable())
    {
        GFxTextEditorKit *kit = pDocument->GetEditorKit();
        if (kit)
            return kit->GetBeginSelection();
    }
    return 0;
}

// FUNCTION: 0x0092B220
UPInt GFxEditTextCharacter::GetEndIndex()
{
    if ((!IsReadOnly() || IsSelectable()) && pDocument->HasEditorKit())
        return pDocument->GetEditorKit()->GetEndSelection();
    return 0;
}

// The queued key action: argument 0 is the kind (0 key down, 1 key up, 2 char),
// argument 1 the key code with the special-key state in the high word, or the
// character.
// FUNCTION: 0x0092B280
void GFxEditTextCharacter::KeyProcessing(const GASFnCall &fn)
{
    GFxEditTextCharacter *ptextField = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
    GFxTextEditorKit *peditor = ptextField->pDocument->GetEditorKit();
    if (peditor && (!ptextField->IsReadOnly() || ptextField->IsSelectable()))
    {
        switch (fn.Arg(0).ToInt32(fn.Env))
        {
        case 0: {
            int code = fn.Arg(1).ToInt32(fn.Env);
            ptextField->pDocument->GetEditorKit()->OnKeyDown(code & 0xFFFF, GFxSpecialKeysState(UInt8(code >> 16)));
            break;
        }
        case 1: {
            int code = fn.Arg(1).ToInt32(fn.Env);
            ptextField->pDocument->GetEditorKit()->OnKeyUp(code & 0xFFFF, GFxSpecialKeysState(UInt8(code >> 16)));
            break;
        }
        case 2:
            ptextField->pDocument->GetEditorKit()->OnChar(UInt16(fn.Arg(1).ToInt32(fn.Env)));
            break;
        }
    }
}

// FUNCTION: 0x0092B3A0
bool GFxEditTextCharacter::OnMouseWheelEvent(int mwDelta)
{
    if (IsMouseWheelEnabled() && IsSelectable())
    {
        SInt vscroll = pDocument->GetVScrollOffset();
        vscroll -= mwDelta;
        if (vscroll < 0)
            vscroll = 0;
        if (vscroll > (SInt)pDocument->GetMaxVScroll())
            vscroll = (SInt)pDocument->GetMaxVScroll();
        pDocument->SetVScrollOffset((UInt)vscroll);
        SetTextFieldDirty(this);
        return true;
    }
    return false;
}

// FUNCTION: 0x0092B440
void GFxEditTextCharacter::SetOverwriteMode(bool overwMode)
{
    if (pDocument->HasEditorKit())
    {
        if (overwMode)
            pDocument->GetEditorKit()->SetOverwriteMode();
        else
            pDocument->GetEditorKit()->ClearOverwriteMode();
    }
}

// FUNCTION: 0x0092B470
void GFxEditTextCharacter::SetWideCursor(bool wideCursor)
{
    if (pDocument->HasEditorKit())
    {
        if (wideCursor)
            pDocument->GetEditorKit()->SetWideCursor();
        else
            pDocument->GetEditorKit()->ClearWideCursor();
        SetTextFieldDirty(this);
    }
}

// FUNCTION: 0x0092B4B0
void GFxEditTextCharacter::OnEventUnload()
{
    GFxMovieRoot *proot = GetMovieRoot();
    if (proot)
    {
        GPtr<GFxIMEManager> pimeManager = proot->GetIMEManager();
        if (pimeManager)
        {
            if (pimeManager->IsTextFieldFocused(this))
                pimeManager->DoFinalize();
        }
    }
    SetTextFieldDirty(this);
    GFxASCharacter::OnEventUnload();
}

// FUNCTION: 0x0092B510
bool GFxEditTextCharacter::IsIMEEnabled() const
{
    return !IsIMEDisabledFlag() && !IsReadOnly() && !IsPassword();
}

// FUNCTION: 0x0092B560 GFxTextDocView::SetBlurX

// FUNCTION: 0x0092B5B0 GFxTextDocView::SetBlurY

// FUNCTION: 0x0092B600 GFxTextDocView::SetBlurStrength

// FUNCTION: 0x0092B650 GFxTextDocView::SetShadowBlurX

// FUNCTION: 0x0092B6A0 GFxTextDocView::SetShadowBlurY

// FUNCTION: 0x0092B6F0 GFxTextDocView::SetShadowStrength

// FUNCTION: 0x0092B740 GFxTextDocView::SetShadowAlpha

// FUNCTION: 0x0092B7C0 GFxMouseState::GetTopmostEntity

// FUNCTION: 0x0092B830 GFxMovieRoot::IsFocused

// FUNCTION: 0x0092B8C0 GFxEditTextCharacter::SetSelectable

// FUNCTION: 0x0092B8F0
void GFxEditTextCharacter::SetFilters(const GFxTextFilter &filters)
{
    if (pDocument)
        pDocument->SetFilters(filters);
}

// FUNCTION: 0x0092B910
bool GFxEditTextCharacter::SetStandardMember(StandardMember member, const GASValue &val, bool opcodeFlag)
{
    switch (member)
    {
    case M_x: {
        Matrix m = GetMatrix();
        GASNumber xval = PixelsToTwips(val.ToNumber(GetASEnvironment()));
        GPointF p;
        p.y = (Float)xval;
        p.x = (Float)xval;
        p = m.TransformByInverse(p);
        const GRectF &viewRect = pDocument->GetViewRect();
        p.x -= viewRect.Left;
        p = m.Transform(p);
        GASValue newVal;
        newVal.SetNumber(TwipsToPixels(p.x));
        if (GFxASCharacter::SetStandardMember(M_x, newVal, false))
        {
            if (pGeomData)
                pGeomData->X = int(xval > 0 ? xval + 0.5 : xval - 0.5);
            return true;
        }
        return false;
    }
    case M_y: {
        GASNumber yval = PixelsToTwips(val.ToNumber(GetASEnvironment()));
        Matrix m = GetMatrix();
        GPointF p(0.0f, (Float)yval);
        p = m.TransformByInverse(p);
        const GRectF &viewRect = pDocument->GetViewRect();
        p.y -= viewRect.Top;
        p = m.Transform(p);
        GASValue newVal;
        newVal.SetNumber(TwipsToPixels(p.y));
        if (GFxASCharacter::SetStandardMember(M_y, newVal, false))
        {
            if (pGeomData)
                pGeomData->Y = int(yval > 0 ? yval + 0.5 : yval - 0.5);
            return true;
        }
        return false;
    }
    case M_width: {
        Float width = (Float)PixelsToTwips(val.ToNumber(GetASEnvironment()));
        GRectF viewRect = pDocument->GetViewRect();
        viewRect.Right = viewRect.Left + width;
        pDocument->SetViewRect(viewRect);
        Flags |= Flags_NeedUpdateGeomData;
        return true;
    }
    case M_height: {
        Float height = (Float)PixelsToTwips(val.ToNumber(GetASEnvironment()));
        GRectF viewRect = pDocument->GetViewRect();
        viewRect.Bottom = viewRect.Top + height;
        pDocument->SetViewRect(viewRect);
        Flags |= Flags_NeedUpdateGeomData;
        return true;
    }
    case M_xscale:
    case M_yscale:
    case M_rotation:
        Flags |= Flags_NeedUpdateGeomData;
    default:
        break;
    }
    return GFxASCharacter::SetStandardMember(member, val, opcodeFlag) ? true : false;
}

// FUNCTION: 0x0092BCE0
bool GFxEditTextCharacter::IsUrlUnderMouseCursor(UInt mouseIndex, GPointF *point, GRange *range)
{
    GFxMovieRoot *root = GetMovieRoot();
    if (!root)
        return false;

    GPointF mousePosition = root->GetMouseState(mouseIndex)->GetLastPosition();
    GMatrix2D matrix;
    GetWorldMatrix(&matrix);
    GPointF localPosition;
    matrix.TransformByInverse(&localPosition, mousePosition);
    if (point)
        *point = localPosition;
    return pDocument->IsUrlAtPoint(localPosition.x, localPosition.y, range);
}

// FUNCTION: 0x0092BD90
bool GFxEditTextCharacter::OnButtonEvent(const GFxEventId &id)
{
    if (id.Id == GFxEventId::Event_Release)
    {
        if (IsHtml() && pDocument->MayHaveUrl())
        {
            // The point lives in its own block: the exe reuses its slot for the text
            // format pointer.
            UPInt pos = GFC_MAX_UPINT;
            {
                GPointF p;
                if (IsUrlUnderMouseCursor((SInt8)id.MouseIndex, &p))
                    pos = pDocument->GetCharIndexAtPoint(p.x, p.y);
            }
            if (pos != GFC_MAX_UPINT)
            {
                const GFxTextFormat *ptextFmt;
                if (pDocument->GetTextAndParagraphFormat(&ptextFmt, NULL, pos) && ptextFmt->IsUrlSet())
                {
                    const char *purl = ptextFmt->GetUrl().ToCStr();
                    GFxMovieRoot *proot = GetMovieRoot();
                    if (proot && GFxString::CompareNoCase(purl, "asfunction:", 11) == 0)
                    {
                        purl += 11;
                        const char *pcomma = strchr(purl, ',');
                        GFxString funcName;
                        GFxValue param;
                        UInt paramCnt = 0;
                        if (pcomma)
                        {
                            funcName.AppendString(purl, pcomma - purl);
                            paramCnt = 1;
                            param.SetString(pcomma + 1);
                        }
                        else
                            funcName = purl;
                        GFxValue result;
                        proot->Invoke(funcName.ToCStr(), &result, &param, paramCnt);
                    }
                }
            }
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x0092BF00
void GFxEditTextCharacter::OnFocus(FocusEventType event, GFxASCharacter *oldOrNewFocusCh, GFxFocusMovedType fmt)
{
    if (IsSelectable())
    {
        if (event == SetFocus)
        {
            if (!IsNoAutoSelection() && fmt != GFx_FocusMovedByMouse)
                SetSelection(0, static_cast<SPInt>(pDocument->GetLength()));

            if (pDocument->HasEditorKit())
            {
                pDocument->GetEditorKit()->OnSetFocus();
                SetDirtyFlag();
            }
        }
        else if (event == KillFocus && pDocument->HasEditorKit())
        {
            if (!DoesAlwaysShowSelection())
                pDocument->GetEditorKit()->ClearSelection();

            pDocument->GetEditorKit()->OnKillFocus();
            SetDirtyFlag();
        }
    }

    if (!IsReadOnly() || IsSelectable())
    {
        if (event == SetFocus)
            ResetBlink(true, true);

        GFxASCharacter::OnFocus(event, oldOrNewFocusCh, fmt);
    }
}

// FUNCTION: 0x0092C050
GRectF GFxEditTextCharacter::GetBounds(const Matrix &t) const
{
    return t.EncloseTransform(pDocument->GetViewRect());
}

// FUNCTION: 0x0092C080
void GFxEditTextCharacter::Display(GFxDisplayContext &context)
{
    GRenderer *renderer = context.GetRenderer();
    if (!renderer)
        return;
    Matrix world;
    GetWorldMatrix(&world);
    Cxform color;
    GetWorldCxform(&color);
    GFxMovieRoot *root = GetMovieRoot();
    if (!root)
        return;
    {
        GRectF bounds = world.EncloseTransform(pDocument->GetViewRect());
        if (!root->GetVisibleFrameRectInTwips().Intersects(bounds))
            if (!(context.GetRenderFlags() & GFxRenderConfig::RF_NoViewCull))
                return;
    }
    if (fabs(color.M_[3][0]) < 0.001f && fabs(color.M_[3][1]) < 1.0f)
        return;

    if (BorderColor.GetAlpha() > 0 || BackgroundColor.GetAlpha() > 0)
    {
        renderer->SetCxform(color);
        Matrix m(world);
        GRectF newRect;
        GFx_RecalculateRectToFit16Bit(m, pDocument->GetViewRect(), &newRect);
        renderer->SetMatrix(m);

        GRenderer::VertexXY16i icoords[4];
        GRenderer::VertexXY16i tl, br;
        tl.x = (SInt16)newRect.Left;
        icoords[0].x = tl.x;
        tl.y = (SInt16)newRect.Top;
        icoords[0].y = tl.y;
        icoords[1].x = (SInt16)newRect.Right;
        icoords[1].y = tl.y;
        icoords[2].x = tl.x;
        br.y = (SInt16)newRect.Bottom;
        icoords[2].y = br.y;
        icoords[3].x = (SInt16)newRect.Right;
        icoords[3].y = br.y;
        SInt16 linecoords[] = {tl.x, tl.y, (SInt16)newRect.Right, tl.y, (SInt16)newRect.Right, br.y, tl.x, br.y,
                               tl.x, tl.y};
        renderer->FillStyleColor(BackgroundColor);
        renderer->SetVertexData(icoords, 4, GRenderer::Vertex_XY16i);
        renderer->SetIndexData(g_gfxTextAlignTable, 6, GRenderer::Index_16);
        renderer->DrawIndexedTriList(0, 0, 6, 0, 2);
        renderer->SetVertexData(0, 0, GRenderer::Vertex_None);
        renderer->SetVertexData(linecoords, 5, GRenderer::Vertex_XY16i);
        renderer->LineStyleColor(BorderColor);
        renderer->DrawLineStrip(0, 4);
        renderer->SetVertexData(0, 0, GRenderer::Vertex_None);
        renderer->SetIndexData(0, 0, GRenderer::Index_None);
    }
    bool nextFrame = (Flags & Flags_NextFrame) != 0;
    Flags &= ~Flags_NextFrame;
    bool focused = root->IsFocused(this);
    pDocument->PreDisplay(context, world, color, focused);
    if (pShadow)
    {
        for (unsigned i = 0; i < pShadow->ShadowOffsets.size(); ++i)
        {
            Matrix shm(world);
            Cxform cx(color);
            cx.M_[0][0] = cx.M_[1][0] = cx.M_[2][0] = 0;
            cx.M_[0][1] = (Float)pShadow->ShadowColor.GetRed();
            cx.M_[1][1] = (Float)pShadow->ShadowColor.GetGreen();
            cx.M_[2][1] = (Float)pShadow->ShadowColor.GetBlue();
            shm.PrependTranslation(pShadow->ShadowOffsets[i].x, pShadow->ShadowOffsets[i].y);
            pDocument->Display(context, shm, cx, nextFrame);
        }
        if (pShadow->TextOffsets.size() == 0)
            pDocument->Display(context, world, color, nextFrame);
        else
        {
            for (unsigned i = 0; i < pShadow->TextOffsets.size(); ++i)
            {
                Matrix shm(world);
                shm.PrependTranslation(pShadow->TextOffsets[i].x, pShadow->TextOffsets[i].y);
                pDocument->Display(context, shm, color, nextFrame);
            }
        }
    }
    else
        pDocument->Display(context, world, color, nextFrame);

    if (pDocument->HasEditorKit() && root->IsFocused(this))
        pDocument->GetEditorKit()->Display(context, world, color);
    DoDisplayCallback();
    pDocument->PostDisplay(context, world, color, focused);
}

// FUNCTION: 0x0092C6C0
GFxASCharacter::GeomDataType &GFxEditTextCharacter::UpdateAndGetGeomData(GeomDataType &geomData, bool force)
{
    GetGeomData(geomData);
    if (force || (Flags & Flags_NeedUpdateGeomData))
    {
        GRectF viewRect = pDocument->GetViewRect();
        Matrix m = GetMatrix();
        Double x = m.M_[0][1] * viewRect.Top + m.M_[0][0] * viewRect.Left + m.M_[0][2];
        Double y = m.M_[1][1] * viewRect.Top + m.M_[1][0] * viewRect.Left + m.M_[1][2];
        geomData.X = int((x > 0) ? x + 0.5 : x - 0.5);
        geomData.Y = int((y > 0) ? y + 0.5 : y - 0.5);
        SetGeomData(geomData);
        Flags &= ~Flags_NeedUpdateGeomData;
    }
    return geomData;
}

// FUNCTION: 0x0092C7B0
bool GFxEditTextCharacter::GetMember(GASEnvironment *penv, const GASString &name, GASValue *val)
{
    StandardMember member = GetStandardMemberConstant(name);
    switch (member)
    {
    case M_x: {
        GeomDataType geomData;
        UpdateAndGetGeomData(geomData, false);
        val->SetNumber(TwipsToPixels(double(geomData.X)));
        return true;
    }
    case M_y: {
        GeomDataType geomData;
        UpdateAndGetGeomData(geomData, false);
        val->SetNumber(TwipsToPixels(double(geomData.Y)));
        return true;
    }
    case M_html:
        val->SetBool(IsHtml());
        return true;
    case M_htmlText:
        if (HasStyleSheet())
            val->SetString(penv->CreateString(unkC8));
        else if (IsHtml())
            val->SetString(penv->CreateString(pDocument->GetHtml()));
        else
            val->SetString(penv->CreateString(pDocument->GetText()));
        return true;
    case M_text:
        val->SetString(penv->CreateString(pDocument->GetText()));
        return true;
    case M_textColor: {
        GColor color = pDocument->GetDefaultTextFormat()->GetColor();
        UInt16 high = (UInt16)((color.GetRed() << 8) | color.GetGreen());
        val->SetInt((high << 8) | color.GetBlue());
        return true;
    }
    case M_textWidth:
        val->SetNumber((int)TwipsToPixels(pDocument->GetTextWidth()));
        return true;
    case M_textHeight:
        val->SetNumber((int)TwipsToPixels(pDocument->GetTextHeight()));
        return true;
    case M_length:
        val->SetNumber((unsigned)pDocument->GetLength());
        return true;
    case M_autoSize:
        if (!IsAutoSize())
            val->SetString(penv->CreateConstString("none"));
        else
            switch (pDocument->GetAlignment())
            {
            case GFxTextDocView::Align_Left:
                val->SetString(penv->CreateConstString("left"));
                break;
            case GFxTextDocView::Align_Right:
                val->SetString(penv->CreateConstString("right"));
                break;
            case GFxTextDocView::Align_Center:
                val->SetString(penv->CreateConstString("center"));
                break;
            default:
                val->SetUndefined();
                break;
            }
        return true;
    case M_wordWrap:
        val->SetBool(pDocument->IsWordWrap());
        return true;
    case M_multiline:
        val->SetBool(pDocument->IsMultiline());
        return true;
    case M_border:
        val->SetBool(BorderColor.GetAlpha() != 0);
        return true;
    case M_variable:
        if (!VariableName.IsEmpty())
            val->SetString(VariableName);
        else
            val->SetNull();
        return true;
    case M_selectable:
        val->SetBool(IsSelectable());
        return true;
    case M_embedFonts:
        val->SetBool(!pDocument->DoesUseDeviceFont());
        return true;
    case M_password:
        val->SetBool(IsPassword());
        return true;
    case M_shadowStyle:
        if (!penv->CheckExtensions())
            break;
        val->SetString(pShadow ? pShadow->ShadowStyleStr : penv->GetBuiltin(GASBuiltin_empty_));
        return true;
    case M_shadowColor:
        if (!penv->CheckExtensions())
            break;
        val->SetInt(pDocument->GetShadowColor());
        return true;
    case M_hscroll:
        val->SetNumber(TwipsToPixels(pDocument->GetHScrollOffset()));
        return true;
    case M_scroll:
        val->SetNumber(pDocument->GetVScrollOffset() + 1);
        return true;
    case M_maxscroll:
        val->SetNumber(pDocument->GetMaxVScroll() + 1);
        return true;
    case M_maxhscroll:
        val->SetNumber(TwipsToPixels(pDocument->GetMaxHScroll()));
        return true;
    case M_background:
        val->SetBool(BackgroundColor.GetAlpha() != 0);
        return true;
    case M_backgroundColor:
        val->SetNumber(BackgroundColor.ToColor32() & 0xffffff);
        return true;
    case M_borderColor:
        val->SetNumber(BorderColor.ToColor32() & 0xffffff);
        return true;
    case M_bottomScroll:
        val->SetNumber(pDocument->GetBottomVScroll() + 1);
        return true;
    case M_type:
        val->SetString(IsReadOnly() ? penv->CreateConstString("dynamic") : penv->CreateConstString("input"));
        return true;
    case M_maxChars: {
        UPInt maxLength = pDocument->GetMaxLength();
        if (!maxLength)
        {
            val->SetNull();
            return true;
        }
        val->SetNumber(maxLength);
        return true;
    }
    case M_condenseWhite:
        val->SetBool(IsCondenseWhite());
        return true;
    case M_antiAliasType:
        val->SetString(pDocument->IsAAForReadability() ? penv->CreateConstString("advanced")
                                                       : penv->CreateConstString("normal"));
        return true;
    case M_mouseWheelEnabled:
        val->SetBool(IsMouseWheelEnabled());
        return true;
    case M_styleSheet:
        val->SetUndefined();
        if (pCSS)
        {
            GASObject *pobj = pCSS->pASStyleSheet;
            if (pobj)
                val->SetAsObject(pobj);
        }
        return true;
    case M_hitTestDisable:
        if (!GetASEnvironment()->CheckExtensions())
            break;
        val->SetBool(IsHitTestDisableFlagSet());
        return true;
    case M_noTranslate:
        if (!GetASEnvironment()->CheckExtensions())
            break;
        val->SetBool(IsNoTranslate());
        return true;
    case M_caretIndex: {
        if (!penv->CheckExtensions())
            break;
        GFxTextEditorKit *peditor = pDocument->GetEditorKit();
        val->SetNumber(peditor ? (double)peditor->GetCursorPos() : -1.0);
        return true;
    }
    case M_selectionBeginIndex:
        if (!penv->CheckExtensions())
            break;
        val->SetNumber(IsSelectable() && pDocument->GetEditorKit() ? (double)GetBeginIndex() : -1.0);
        return true;
    case M_selectionEndIndex:
        if (!penv->CheckExtensions())
            break;
        val->SetNumber(IsSelectable() && pDocument->GetEditorKit() ? (double)GetEndIndex() : -1.0);
        return true;
    case M_autoFit:
        if (!penv->CheckExtensions())
            break;
        val->SetBool(pDocument->IsAutoFit());
        return true;
    case M_blurX:
        if (!penv->CheckExtensions())
            break;
        val->SetNumber(pDocument->GetBlurX());
        return true;
    case M_blurY:
        if (!penv->CheckExtensions())
            break;
        val->SetNumber(pDocument->GetBlurY());
        return true;
    case M_blurStrength:
        if (!penv->CheckExtensions())
            break;
        val->SetNumber(pDocument->GetBlurStrength());
        return true;
    case M_shadowAlpha:
        if (!penv->CheckExtensions())
            break;
        val->SetNumber(pDocument->GetShadowAlpha());
        return true;
    case M_shadowAngle:
        if (!penv->CheckExtensions())
            break;
        val->SetNumber(pDocument->GetShadowAngle());
        return true;
    case M_shadowBlurX:
        if (!penv->CheckExtensions())
            break;
        val->SetNumber(pDocument->GetShadowBlurX());
        return true;
    case M_shadowBlurY:
        if (!penv->CheckExtensions())
            break;
        val->SetNumber(pDocument->GetShadowBlurY());
        return true;
    case M_shadowDistance:
        if (!penv->CheckExtensions())
            break;
        val->SetNumber(pDocument->GetShadowDistance());
        return true;
    case M_shadowHideObject:
        if (!penv->CheckExtensions())
            break;
        val->SetBool(pDocument->IsHiddenObject());
        return true;
    case M_shadowKnockOut:
        if (!penv->CheckExtensions())
            break;
        val->SetBool(pDocument->IsKnockOut());
        return true;
    case M_shadowQuality:
        if (!penv->CheckExtensions())
            break;
        val->SetNumber(pDocument->GetShadowQuality());
        return true;
    case M_shadowStrength:
        if (!penv->CheckExtensions())
            break;
        val->SetNumber(pDocument->GetShadowStrength());
        return true;
    case M_numLines:
        if (!penv->CheckExtensions())
            break;
        val->SetNumber(pDocument->GetLinesCount());
        return true;
    case M_verticalAutoSize:
        if (!penv->CheckExtensions())
            break;
        if (!pDocument->IsAutoSizeY())
        {
            val->SetString(penv->CreateConstString("none"));
            return true;
        }
        switch (pDocument->GetVAlignment())
        {
        case GFxTextDocView::VAlign_None:
            val->SetString(penv->CreateConstString("none"));
            break;
        case GFxTextDocView::VAlign_Top:
            val->SetString(penv->CreateConstString("top"));
            break;
        case GFxTextDocView::VAlign_Bottom:
            val->SetString(penv->CreateConstString("bottom"));
            break;
        case GFxTextDocView::VAlign_Center:
            val->SetString(penv->CreateConstString("center"));
            break;
        default:
            val->SetUndefined();
            break;
        }
        return true;
    case M_fontScaleFactor:
        if (penv->CheckExtensions())
            val->SetNumber(pDocument->GetFontScaleFactor());
        break;
    case M_verticalAlign:
        if (!penv->CheckExtensions())
            break;
        switch (pDocument->GetVAlignment())
        {
        case GFxTextDocView::VAlign_None:
            val->SetString(penv->CreateConstString("none"));
            break;
        case GFxTextDocView::VAlign_Top:
            val->SetString(penv->CreateConstString("top"));
            break;
        case GFxTextDocView::VAlign_Bottom:
            val->SetString(penv->CreateConstString("bottom"));
            break;
        case GFxTextDocView::VAlign_Center:
            val->SetString(penv->CreateConstString("center"));
            break;
        default:
            val->SetUndefined();
            break;
        }
        return true;
    case M_textAutoSize:
        if (!penv->CheckExtensions())
            break;
        switch (pDocument->GetTextAutoSize())
        {
        case GFxTextDocView::TAS_Shrink:
            val->SetString(penv->CreateConstString("shrink"));
            break;
        case GFxTextDocView::TAS_Fit:
            val->SetString(penv->CreateConstString("fit"));
            break;
        default:
            val->SetString(penv->CreateConstString("none"));
            break;
        }
        break;
    case M_useRichTextClipboard:
        if (penv->CheckExtensions())
            val->SetBool(DoesUseRichClipboard());
        break;
    case M_alwaysShowSelection:
        if (penv->CheckExtensions())
            val->SetBool(DoesAlwaysShowSelection());
        break;
    case M_selectionTextColor: {
        if (!penv->CheckExtensions())
            break;
        GFxTextEditorKit *peditor = pDocument->GetEditorKit();
        if (!peditor)
            break;
        val->SetNumber(peditor->GetActiveSelectionTextColor());
        return true;
    }
    case M_selectionBkgColor: {
        if (!penv->CheckExtensions())
            break;
        GFxTextEditorKit *peditor = pDocument->GetEditorKit();
        if (!peditor)
            break;
        val->SetNumber(peditor->GetActiveSelectionBackgroundColor());
        return true;
    }
    case M_inactiveSelectionTextColor: {
        if (!penv->CheckExtensions())
            break;
        GFxTextEditorKit *peditor = pDocument->GetEditorKit();
        if (!peditor)
            break;
        val->SetNumber(peditor->GetInactiveSelectionTextColor());
        return true;
    }
    case M_inactiveSelectionBkgColor: {
        if (!penv->CheckExtensions())
            break;
        GFxTextEditorKit *peditor = pDocument->GetEditorKit();
        if (!peditor)
            break;
        val->SetNumber(peditor->GetInactiveSelectionBackgroundColor());
        return true;
    }
    case M_noAutoSelection:
        if (!penv->CheckExtensions())
            break;
        val->SetBool(IsNoAutoSelection());
        return true;
    case M_disableIME:
        if (!penv->CheckExtensions())
            break;
        val->SetBool(IsIMEDisabledFlag());
        return true;
    case M_outline:
    case M_shadowOutline:
        break;
    default:
        if (GetStandardMember(member, val, false))
            return true;
        break;
    }
    if (ASTextFieldObj)
        return ASTextFieldObj->GetMember(penv, name, val);
    if (name == "_global" && penv)
    {
        val->SetAsObject(penv->GetGC()->pGlobal);
        return true;
    }
    return false;
}

// FUNCTION: 0x0092D800
void GFxEditTextCharacter::OnEventLoad()
{
    GFxASCharacter::OnEventLoad();
    if (!pGeomData)
    {
        GeomDataType geomData;
        UpdateAndGetGeomData(geomData, true);
    }
}

// FUNCTION: 0x0092D880 std::garray_base<GPoint<float>,std::garray<GPoint<float> > >::push_back

// From src/ThirdParty_Scaleform/0x0092D8C0_FUN_0092D8C0.cpp
// FUNCTION: 0x0092D8C0
void GFxEditTextCharacter::PropagateMouseEvent(const GFxEventId &id)
{
    GFxMovieRoot *movie = GetMovieRoot();
    if (!movie)
        return;

    const GFxMouseState *ms = movie->GetMouseState(static_cast<SInt8>(id.MouseIndex));
    GPtr<GFxASCharacter> topMost = ms->GetTopmostEntity();
    if (topMost.GetPtr() != this)
    {
        if (pCSS && pCSS->pASStyleSheet && IsHtml() && pDocument->MayHaveUrl())
        {
            ApplyLinkStyle(1, static_cast<SInt8>(id.MouseIndex), 0);
            ApplyLinkStyle(3, static_cast<SInt8>(id.MouseIndex), 0);
        }
        GFxTextEditorKit *editor = pDocument->GetEditorKit();
        if (!editor || !editor->IsMouseCaptured())
            goto end;
    }

    if (!GetVisible())
        return;

    switch (id.Id)
    {
    case GFxEventId::Event_MouseUp: {
        if (HasStyleSheet() && IsHtml() && pDocument->MayHaveUrl())
        {
            const GFxMouseState *s = movie->GetMouseState(static_cast<SInt8>(id.MouseIndex));
            GRange range;
            if (IsUrlUnderMouseCursor(static_cast<SInt8>(id.MouseIndex), 0, &range) && pCSS && pCSS->pASStyleSheet &&
                !(s->GetButtonsState() & 1))
                ApplyLinkStyle(1, static_cast<SInt8>(id.MouseIndex), &range);
            ApplyLinkStyle(1, static_cast<SInt8>(id.MouseIndex), 0);
        }
        if (pDocument->GetEditorKit())
        {
            const GFxMouseState *s = movie->GetMouseState(static_cast<SInt8>(id.MouseIndex));
            GPointF p;
            Matrix m = GetWorldMatrix();
            m.TransformByInverse(&p, s->GetLastPosition());
            pDocument->GetEditorKit()->OnMouseUp(p.x, p.y, s->GetButtonsState());
        }
        break;
    }
    case GFxEventId::Event_MouseDown: {
        if (HasStyleSheet() && IsHtml() && pDocument->MayHaveUrl())
        {
            const GFxMouseState *s = movie->GetMouseState(static_cast<SInt8>(id.MouseIndex));
            GRange range;
            if (IsUrlUnderMouseCursor(static_cast<SInt8>(id.MouseIndex), 0, &range) && pCSS && pCSS->pASStyleSheet &&
                (s->GetButtonsState() & 1))
                ApplyLinkStyle(0, static_cast<SInt8>(id.MouseIndex), &range);
        }
        if (pDocument->GetEditorKit())
        {
            const GFxMouseState *s = movie->GetMouseState(static_cast<SInt8>(id.MouseIndex));
            GPointF p;
            Matrix m = GetWorldMatrix();
            m.TransformByInverse(&p, s->GetLastPosition());
            pDocument->GetEditorKit()->OnMouseDown(p.x, p.y, s->GetButtonsState());
        }
        break;
    }
    case GFxEventId::Event_MouseMove: {
        const GFxMouseState *s = movie->GetMouseState(static_cast<SInt8>(id.MouseIndex));
        if (pDocument->GetEditorKit())
        {
            GPointF p;
            Matrix m = GetWorldMatrix();
            m.TransformByInverse(&p, s->GetLastPosition());
            pDocument->GetEditorKit()->OnMouseMove(p.x, p.y);
        }
        if (pCSS && pCSS->pASStyleSheet && IsHtml() && pDocument->MayHaveUrl())
        {
            GRange range;
            bool b = IsUrlUnderMouseCursor(static_cast<SInt8>(id.MouseIndex), 0, &range);
            if (b)
                ApplyLinkStyle((s->GetButtonsState() & 1) ? 0 : 2, static_cast<SInt8>(id.MouseIndex), &range);
            else
            {
                ApplyLinkStyle(1, static_cast<SInt8>(id.MouseIndex), 0);
                ApplyLinkStyle(3, static_cast<SInt8>(id.MouseIndex), 0);
            }
            SetHandCursor(b);
            movie->ChangeMouseCursorType(static_cast<SInt8>(id.MouseIndex), GetCursorType());
        }
        else if (IsHtml() && pDocument->MayHaveUrl())
        {
            SetHandCursor(IsUrlUnderMouseCursor(static_cast<SInt8>(id.MouseIndex), 0, 0));
            movie->ChangeMouseCursorType(static_cast<SInt8>(id.MouseIndex), GetCursorType());
        }
        else if (IsHandCursor())
        {
            ApplyLinkStyle(3, static_cast<SInt8>(id.MouseIndex), 0);
            Flags &= ~Flags_HandCursor;
            movie->ChangeMouseCursorType(static_cast<SInt8>(id.MouseIndex), GetCursorType());
        }
        break;
    }
    }

end:
    GFxASCharacter::PropagateMouseEvent(id);
}

// FUNCTION: 0x0092DDB0
GFxEditTextCharacter::ShadowParams::ShadowParams(GASStringContext *psc)
    : ShadowStyleStr(psc->GetBuiltin(GASBuiltin_empty_))
{
    ShadowColor = GColor(0, 0, 0, 255);
}

// FUNCTION: 0x0092DDF0
bool GFxEditTextCharacter::OnKeyEvent(const GFxEventId &id, int *keyMask)
{
    if (!(*keyMask & GFxCharacter::KeyMask_FocusedItemHandled))
    {
        GFxMovieRoot *proot = GetMovieRoot();
        if (proot && proot->IsFocused(this))
        {
            if (id.Id == GFxEventId::Event_KeyDown || id.Id == GFxEventId::Event_KeyUp)
            {
                if (pDocument->HasEditorKit() && (!IsReadOnly() || IsSelectable()))
                {
                    GASValueArray params;
                    int keyCode = id.KeyCode | (id.SpecialKeysState.States << 16);
                    if (id.Id == GFxEventId::Event_KeyDown)
                        params.push_back(GASValue(0));
                    else
                        params.push_back(GASValue(1));
                    params.push_back(GASValue(keyCode));
                    proot->InsertEmptyAction()->SetAction(this, KeyProcessing, &params);
                }
                *keyMask |= GFxCharacter::KeyMask_FocusedItemHandled;
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: 0x0092DF90
bool GFxEditTextCharacter::OnCharEvent(UInt32 wcharCode)
{
    GFxMovieRoot *proot = GetMovieRoot();
    if (proot && pDocument->HasEditorKit() && (!IsReadOnly() || IsSelectable()))
    {
        GASValueArray params;
        params.push_back(GASValue(2));
        params.push_back(GASValue(int(wcharCode)));
        proot->InsertEmptyAction()->SetAction(this, KeyProcessing, &params);
    }
    return true;
}

// FUNCTION: 0x0092E0F0
void GFxEditTextCharacter::AdvanceFrame(bool nextFrame, Float framePos)
{
    UInt8 stateFlags = GetStateChangeFlags();
    if ((stateFlags & 3) && pDocument)
    {
        pDocument->SetCompleteReformatReq();
        TextDocListener.UpdateLineFormatHandler();
        SetTextValue(unkC8.ToCStr(), (Flags & Flags_OriginalIsHtml) != 0);
    }
    SetStateChangeFlags(stateFlags & ~3);
    if (nextFrame)
    {
        UpdateTextFromVariable();
        Flags |= Flags_NextFrame;
    }
    else
        Flags &= ~Flags_NextFrame;
    if (pDocument->GetEditorKit())
    {
        GFxMovieRoot *proot = GetMovieRoot();
        GFxTextEditorKit *pkit = pDocument->GetEditorKit();
        if (proot->IsFocused(this) || pkit->IsMouseCaptured())
        {
            pkit->Advance(proot->TimeElapsed);
            if (pkit->HasCursor())
                proot->SetDirtyFlag();
        }
    }
}

// FUNCTION: 0x0092E1E0 GFxEditTextCharacter::CSSHolderPtr::operator=

// FUNCTION: 0x0092E220
GFxEditTextCharacter::~GFxEditTextCharacter()
{
    delete pImageDescAssoc;
    pImageDescAssoc = 0;
    pDocument->Close();
    delete pShadow;
}

// FUNCTION: 0x0092E340
bool GFxEditTextCharacter::SetMember(GASEnvironment *envArg, const GASString &nameArg, const GASValue &valArg,
                                     const GASPropFlags &flagsArg)
{
    StandardMember memberVar = GetStandardMemberConstant(nameArg);

    if (SetStandardMember(memberVar, valArg, false))
        return true;

    switch (memberVar)
    {
    case M_html:
        SetHtml(valArg.ToBool(envArg));
        return true;

    case M_htmlText: {
        GASString strVar(valArg.ToStringVersioned(envArg, GetVersion()));
        SetTextValue(strVar.ToCStr(), IsHtml());
        return true;
    }

    case M_text: {
        ResetBlink(1);
        GASString strVar(valArg.ToStringVersioned(envArg, GetVersion()));
        SetTextValue(strVar.ToCStr(), false);
        return true;
    }

    case M_textColor: {

        UInt32 rgbVar = (UInt32)valArg.ToNumber(envArg);

        GFxTextFormat colorTextFmtVar;
        colorTextFmtVar.SetColor32(rgbVar);

        pDocument->SetTextFormat(colorTextFmtVar);

        colorTextFmtVar = *pDocument->GetDefaultTextFormat();
        colorTextFmtVar.SetColor32(rgbVar);
        pDocument->SetDefaultTextFormat(colorTextFmtVar);
        SetDirtyFlag();
        return true;
    }

    case M_autoSize: {
        GASString asStrVar(valArg.ToString(envArg));
        GFxString strVar = (valArg.IsBoolean()) ? ((valArg.ToBool(envArg)) ? "left" : "none") : asStrVar.ToCStr();

        GFxTextDocView::ViewAlignment oldAlignmentVar = pDocument->GetAlignment();
        bool oldAutoSizeVar = IsAutoSize();
        if (strVar == "none")
        {
            SetAutoSize(false);
            pDocument->SetAlignment(GFxTextDocView::Align_Left);
        }
        else
        {
            SetAutoSize();
            if (strVar == "left")
                pDocument->SetAlignment(GFxTextDocView::Align_Left);
            else if (strVar == "right")
                pDocument->SetAlignment(GFxTextDocView::Align_Right);
            else if (strVar == "center")
                pDocument->SetAlignment(GFxTextDocView::Align_Center);
        }
        if ((oldAlignmentVar != pDocument->GetAlignment()) || (oldAutoSizeVar != IsAutoSize()))
            UpdateAutosizeSettings();
        SetDirtyFlag();
        return true;
    }

    case M_wordWrap: {
        bool oldWordWrapVar = pDocument->IsWordWrap();
        bool wordWrapVar = valArg.ToBool(envArg);
        if (wordWrapVar != oldWordWrapVar)
        {
            if (wordWrapVar)
                pDocument->SetWordWrap();
            else
                pDocument->ClearWordWrap();
            UpdateAutosizeSettings();
        }
        SetDirtyFlag();
        return true;
    }

    case M_multiline: {
        bool oldMLVar = pDocument->IsMultiline();
        bool newMultilineVar = valArg.ToBool(envArg);
        if (oldMLVar != newMultilineVar)
        {
            if (newMultilineVar)
                pDocument->SetMultiline();
            else
                pDocument->ClearMultiline();
            UpdateAutosizeSettings();
        }
        SetDirtyFlag();
        return true;
    }

    case M_border: {
        bool bcVar = valArg.ToBool(envArg);
        if (bcVar)
            BorderColor.SetAlpha(255);
        else
            BorderColor.SetAlpha(0);
        SetDirtyFlag();
        return true;
    }

    case M_variable: {

        {
            VariableName = valArg.ToString(envArg);
            UpdateTextFromVariable();
        }
        return true;
    }

    case M_selectable: {
        SetSelectable(valArg.ToBool(envArg));
        return true;
    }

    case M_embedFonts: {
        if (valArg.ToBool(envArg))
            pDocument->ClearUseDeviceFont();
        else
            pDocument->SetUseDeviceFont();
        return true;
    }

    case M_password: {
        bool oldPpasswordVar = IsPassword();
        bool passwordVar = valArg.ToBool(envArg);
        if (oldPpasswordVar != passwordVar)
        {
            SetPassword(passwordVar);
            if (passwordVar)
                pDocument->SetPasswordMode();
            else
                pDocument->ClearPasswordMode();
            pDocument->SetCompleteReformatReq();
        }
        SetDirtyFlag();
        return true;
    }

    case M_hscroll: {
        SInt scrollValVar = (SInt)valArg.ToNumber(envArg);
        if (scrollValVar < 0)
            scrollValVar = 0;
        pDocument->SetHScrollOffset((UInt)PixelsToTwips(scrollValVar));
        SetDirtyFlag();
        return true;
    }

    case M_scroll: {
        SInt scrollValVar = (SInt)valArg.ToNumber(envArg);
        if (scrollValVar < 1)
            scrollValVar = 1;
        pDocument->SetVScrollOffset((UInt)(scrollValVar - 1));
        SetDirtyFlag();
        return true;
    }
    case M_background: {
        bool bcVar = valArg.ToBool(envArg);
        if (bcVar)
            BackgroundColor.SetAlpha(255);
        else
            BackgroundColor.SetAlpha(0);
        SetDirtyFlag();
        return true;
    }
    case M_backgroundColor: {
        GASNumber bcVar = valArg.ToNumber(envArg);
        if (!GASNumberUtil::IsNaN(bcVar))
        {
            UInt32 cVar = UInt32(bcVar);
            BackgroundColor = (BackgroundColor & 0xFF000000u) | (cVar & 0xFFFFFFu);
        }
        SetDirtyFlag();
        return true;
    }
    case M_borderColor: {
        GASNumber bcVar = valArg.ToNumber(envArg);
        if (!GASNumberUtil::IsNaN(bcVar))
        {
            UInt32 cVar = UInt32(bcVar);
            BorderColor = (BorderColor & 0xFF000000u) | (cVar & 0xFFFFFFu);
        }
        SetDirtyFlag();
        return true;
    }
    case M_type: {
        GASString typeStrVar = valArg.ToString(envArg);
        if (envArg->GetSC()->CompareConstString_CaseCheck(typeStrVar, "dynamic"))
        {
            if (pDocument->HasEditorKit())
            {
                pDocument->GetEditorKit()->SetReadOnly();
            }
        }
        else if (envArg->GetSC()->CompareConstString_CaseCheck(typeStrVar, "input"))
        {
            if (!HasStyleSheet())
            {
                GFxTextEditorKit *editorVar = CreateEditorKit();
                editorVar->ClearReadOnly();
            }
        }
        pDocument->SetReformatReq();
        return true;
    }
    case M_maxChars: {
        GASNumber mlVar = valArg.ToNumber(envArg);
        if (!GASNumberUtil::IsNaN(mlVar) && mlVar >= 0)
        {
            pDocument->SetMaxLength((UPInt)mlVar);
        }
        return true;
    }
    case M_condenseWhite: {
        SetCondenseWhite(valArg.ToBool(envArg));
        return true;
    }
    case M_antiAliasType: {
        GASString typeStrVar = valArg.ToString(envArg);
        if (envArg->GetSC()->CompareConstString_CaseCheck(typeStrVar, "normal"))
        {
            pDocument->ClearAAForReadability();
        }
        else if (envArg->GetSC()->CompareConstString_CaseCheck(typeStrVar, "advanced"))
        {
            pDocument->SetAAForReadability();
        }
        SetDirtyFlag();
        return true;
    }

    case M_mouseWheelEnabled: {
        SetMouseWheelEnabled(valArg.ToBool(envArg));
        return true;
    }

    case M_styleSheet: {
        GASObject *pobj = valArg.ToObject(envArg);
        if (pobj && pobj->GetObjectType() == Object_StyleSheet)
        {
            if (!pCSS)
                pCSS = new CSSHolder();
            pCSS->pASStyleSheet = static_cast<GASStyleSheetObject *>(pobj);
            if (pDocument->HasEditorKit())
                pDocument->GetEditorKit()->SetReadOnly();
            SetDirtyFlag();
        }
        else
        {
            if (pCSS)
                pCSS->pASStyleSheet = NULL;
        }
        return true;
    }

    case M_shadowStyle:
        if (!envArg->CheckExtensions())
            break;

        {
            SetDirtyFlag();
            GASString styleStrVar = valArg.ToString(envArg);
            const char *strPtrVar = styleStrVar.ToCStr();

            if (!pShadow)
                if ((pShadow = new ShadowParams(envArg->GetSC())) == 0)
                    return true;

            UInt32 rgbVar = pDocument->GetShadowColor();
            pShadow->ShadowColor.SetBlue((UByte)rgbVar);
            pShadow->ShadowColor.SetGreen((UByte)(rgbVar >> 8));
            pShadow->ShadowColor.SetRed((UByte)(rgbVar >> 16));

            pDocument->DisableSoftShadow();

        reset:
            pShadow->ShadowOffsets.clear();
            pShadow->TextOffsets.clear();

            const char *pVar = strPtrVar;
            GTL::garray<GPointF> *offsetsVar = 0;
            while (*pVar)
            {
                if (*pVar == 's' || *pVar == 'S')
                {
                    offsetsVar = &pShadow->ShadowOffsets;
                    pVar++;
                }
                else if (*pVar == 't' || *pVar == 'T')
                {
                    offsetsVar = &pShadow->TextOffsets;
                    pVar++;
                }
                else if (*pVar == '{' && offsetsVar)
                {
                    char pnVar[24];
                    pVar++;
                    const char *qVar = pVar;
                    while (*qVar && *qVar != ',')
                        qVar++;
                    if (!*qVar || qVar - pVar > 23)
                    {
                        strPtrVar = pShadow->ShadowStyleStr.ToCStr();
                        goto reset;
                    }
                    memcpy(pnVar, pVar, qVar - pVar);
                    pnVar[qVar - pVar] = 0;
                    Float xVar = (Float)((GASValue(envArg->CreateString(pnVar))).ToNumber(envArg) * 20.0);
                    qVar++;
                    pVar = qVar;

                    while (*qVar && *qVar != '}')
                        qVar++;
                    if (!*qVar || qVar - pVar > 23)
                    {
                        strPtrVar = pShadow->ShadowStyleStr.ToCStr();
                        goto reset;
                    }
                    memcpy(pnVar, pVar, qVar - pVar);
                    pnVar[qVar - pVar] = 0;
                    Float yVar = (Float)((GASValue(envArg->CreateString(pnVar))).ToNumber(envArg) * 20.0);
                    qVar++;
                    pVar = qVar;

                    offsetsVar->push_back(GPointF(xVar, yVar));
                }
                else
                {
                    strPtrVar = pShadow->ShadowStyleStr.ToCStr();
                    goto reset;
                }
            }

            if (*strPtrVar)
                pShadow->ShadowStyleStr = envArg->CreateString(strPtrVar);
            return true;
        }

    case M_shadowColor:
        if (envArg->CheckExtensions())
        {
            SetDirtyFlag();
            pDocument->SetShadowColor((UInt32)valArg.ToNumber(envArg));
            if (pShadow)
            {

                UInt32 rgbVar = pDocument->GetShadowColor();
                pShadow->ShadowColor.SetBlue((UByte)rgbVar);
                pShadow->ShadowColor.SetGreen((UByte)(rgbVar >> 8));
                pShadow->ShadowColor.SetRed((UByte)(rgbVar >> 16));
            }
            return true;
        }
        break;

    case M_hitTestDisable:
        if (envArg->CheckExtensions())
        {
            SetHitTestDisableFlag(valArg.ToBool(GetASEnvironment()));
            return 1;
        }
        break;

    case M_noTranslate:
        if (envArg->CheckExtensions())
        {
            SetNoTranslate(valArg.ToBool(GetASEnvironment()));
            pDocument->SetCompleteReformatReq();
            return 1;
        }
        break;

    case M_autoFit:
        if (envArg->CheckExtensions())
        {
            if (valArg.ToBool(envArg))
                pDocument->SetAutoFit();
            else
                pDocument->ClearAutoFit();
            SetDirtyFlag();
            return true;
        }
        break;

    case M_blurX:
        if (envArg->CheckExtensions())
        {
            pDocument->SetBlurX((Float)valArg.ToNumber(envArg));
            SetDirtyFlag();
            return true;
        }
        break;

    case M_blurY:
        if (envArg->CheckExtensions())
        {
            pDocument->SetBlurY((Float)valArg.ToNumber(envArg));
            SetDirtyFlag();
            return true;
        }
        break;

    case M_blurStrength:
        if (envArg->CheckExtensions())
        {
            pDocument->SetBlurStrength((Float)valArg.ToNumber(envArg));
            SetDirtyFlag();
            return true;
        }
        break;

    case M_outline:

        break;

    case M_shadowAlpha:
        if (envArg->CheckExtensions())
        {
            pDocument->EnableSoftShadow();
            pDocument->SetShadowAlpha((Float)valArg.ToNumber(envArg));
            SetDirtyFlag();
            return true;
        }
        break;

    case M_shadowAngle:
        if (envArg->CheckExtensions())
        {
            pDocument->EnableSoftShadow();
            pDocument->SetShadowAngle((Float)valArg.ToNumber(envArg));
            SetDirtyFlag();
            return true;
        }
        break;

    case M_shadowBlurX:
        if (envArg->CheckExtensions())
        {
            pDocument->EnableSoftShadow();
            pDocument->SetShadowBlurX((Float)valArg.ToNumber(envArg));
            SetDirtyFlag();
            return true;
        }
        break;

    case M_shadowBlurY:
        if (envArg->CheckExtensions())
        {
            pDocument->EnableSoftShadow();
            pDocument->SetShadowBlurY((Float)valArg.ToNumber(envArg));
            SetDirtyFlag();
            return true;
        }
        break;

    case M_shadowDistance:
        if (envArg->CheckExtensions())
        {
            pDocument->EnableSoftShadow();
            pDocument->SetShadowDistance((Float)valArg.ToNumber(envArg));
            SetDirtyFlag();
            return true;
        }
        break;

    case M_shadowHideObject:
        if (envArg->CheckExtensions())
        {
            pDocument->EnableSoftShadow();
            pDocument->SetHideObject(valArg.ToBool(envArg));
            SetDirtyFlag();
            return true;
        }
        break;

    case M_shadowKnockOut:
        if (envArg->CheckExtensions())
        {
            pDocument->EnableSoftShadow();
            pDocument->SetKnockOut(valArg.ToBool(envArg));
            SetDirtyFlag();
            return true;
        }
        break;

    case M_shadowQuality:
        if (envArg->CheckExtensions())
        {
            pDocument->EnableSoftShadow();
            pDocument->SetShadowQuality((UInt)valArg.ToNumber(envArg));
            SetDirtyFlag();
            return true;
        }
        break;

    case M_shadowStrength:
        if (envArg->CheckExtensions())
        {
            pDocument->EnableSoftShadow();
            pDocument->SetShadowStrength((Float)valArg.ToNumber(envArg));
            SetDirtyFlag();
            return true;
        }
        break;

    case M_shadowOutline:

        break;

    case M_verticalAutoSize:
        if (envArg->CheckExtensions())
        {
            GASString asStrVar(valArg.ToString(envArg));
            GFxString strVar = asStrVar.ToCStr();

            if (strVar == "none")
            {
                pDocument->ClearAutoSizeY();
                pDocument->SetVAlignment(GFxTextDocView::VAlign_None);
            }
            else
            {
                pDocument->SetAutoSizeY();
                if (strVar == "top")
                    pDocument->SetVAlignment(GFxTextDocView::VAlign_Top);
                else if (strVar == "bottom")
                    pDocument->SetVAlignment(GFxTextDocView::VAlign_Bottom);
                else if (strVar == "center")
                    pDocument->SetVAlignment(GFxTextDocView::VAlign_Center);
            }
            SetNeedUpdateGeomData();
            SetDirtyFlag();
            return true;
        }
        break;

    case M_fontScaleFactor:
        if (envArg->CheckExtensions())
        {
            GASNumber factorVar = valArg.ToNumber(envArg);
            if (factorVar > 0 && factorVar < 1000)
                pDocument->SetFontScaleFactor((Float)factorVar);
            SetDirtyFlag();
        }
        break;

    case M_verticalAlign:
        if (envArg->CheckExtensions())
        {
            GASString asStrVar(valArg.ToString(envArg));
            GFxString strVar = asStrVar.ToCStr();

            if (strVar == "none")
                pDocument->SetVAlignment(GFxTextDocView::VAlign_None);
            else
            {
                if (strVar == "top")
                    pDocument->SetVAlignment(GFxTextDocView::VAlign_Top);
                else if (strVar == "bottom")
                    pDocument->SetVAlignment(GFxTextDocView::VAlign_Bottom);
                else if (strVar == "center")
                    pDocument->SetVAlignment(GFxTextDocView::VAlign_Center);
            }
            SetDirtyFlag();
            return true;
        }
        break;

    case M_textAutoSize:
        if (envArg->CheckExtensions())
        {
            GASString asStrVar(valArg.ToString(envArg));
            GFxString strVar = asStrVar.ToCStr();

            if (strVar == "none")
                pDocument->SetTextAutoSize(GFxTextDocView::TAS_None);
            else
            {
                if (strVar == "shrink")
                    pDocument->SetTextAutoSize(GFxTextDocView::TAS_Shrink);
                else if (strVar == "fit")
                    pDocument->SetTextAutoSize(GFxTextDocView::TAS_Fit);
            }
            SetDirtyFlag();
            return true;
        }
        break;

    case M_useRichTextClipboard:
        if (envArg->CheckExtensions())
        {
            SetUseRichClipboard(valArg.ToBool(GetASEnvironment()));
            if (pDocument->HasEditorKit())
            {
                if (DoesUseRichClipboard())
                    pDocument->GetEditorKit()->SetUseRichClipboard();
                else
                    pDocument->GetEditorKit()->ClearUseRichClipboard();
            }
            return 1;
        }
        break;

    case M_alwaysShowSelection:
        if (envArg->CheckExtensions())
        {
            SetAlwaysShowSelection(valArg.ToBool(GetASEnvironment()));
            return 1;
        }
        break;

    case M_selectionTextColor:
        if (envArg->CheckExtensions() && pDocument->HasEditorKit())
        {
            pDocument->GetEditorKit()->SetActiveSelectionTextColor((UInt32)valArg.ToNumber(envArg));
            return true;
        }
        break;
    case M_selectionBkgColor:
        if (envArg->CheckExtensions() && pDocument->HasEditorKit())
        {
            pDocument->GetEditorKit()->SetActiveSelectionBackgroundColor((UInt32)valArg.ToNumber(envArg));
            return true;
        }
        break;
    case M_inactiveSelectionTextColor:
        if (envArg->CheckExtensions() && pDocument->HasEditorKit())
        {
            pDocument->GetEditorKit()->SetInactiveSelectionTextColor((UInt32)valArg.ToNumber(envArg));
            return true;
        }
        break;
    case M_inactiveSelectionBkgColor:
        if (envArg->CheckExtensions() && pDocument->HasEditorKit())
        {
            pDocument->GetEditorKit()->SetInactiveSelectionBackgroundColor((UInt32)valArg.ToNumber(envArg));
            return true;
        }
        break;
    case M_noAutoSelection:
        if (envArg->CheckExtensions())
        {
            SetNoAutoSelection(valArg.ToBool(envArg));
            return true;
        }
        break;
    case M_disableIME:
        if (envArg->CheckExtensions())
        {
            SetIMEDisabledFlag(valArg.ToBool(envArg));
            return true;
        }
        break;
    default:
        break;
    }
    return GFxASCharacter::SetMember(envArg, nameArg, valArg, flagsArg);
}

// FUNCTION: 0x0092F870
GFxCharacter *GFxEditTextCharacterDef::CreateCharacterInstance(GFxASCharacter *parent, GFxResourceId id,
                                                               GFxMovieDefImpl *pbindingImpl)
{
    return new GFxEditTextCharacter(this, pbindingImpl, parent, id);
}

// FUNCTION: 0x0096F340 std::garray<GPoint<float> >::resize_impl

// Shared ICF stub (0x005BDCF0).
void GASTextFieldProto::GlobalCtor(const GASFnCall &)
{
}

// FUNCTION: 0x009200A0 GASPrototype<GASTextFieldObject,GASEnvironment>::SetConstructor

// FUNCTION: 0x00929A10 GASPrototype<GASTextFieldObject,GASEnvironment>::GASPrototype

// FUNCTION: 0x00927B10 std::ghash_set::add

// FUNCTION: 0x00928730 std::ghash_set::set

// FUNCTION: 0x00926290 GASPagedStack<GASValue>::PopPage

// FUNCTION: 0x00926310 std::ghash_set::clear

// FUNCTION: 0x00926390 std::ghash_set::clear

// FUNCTION: 0x00926410 std::ghash_set::set_raw_capacity
