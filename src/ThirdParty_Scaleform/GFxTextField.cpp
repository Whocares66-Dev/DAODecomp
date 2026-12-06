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

// FUNCTION: 0x0091F970 GASString::AssignNode

// FUNCTION: 0x0091F990 GASValue::~GASValue

// FUNCTION: 0x0091F9A0 GASValue::SetString

// FUNCTION: 0x0091F9D0 GASValue::SetNumber

// FUNCTION: 0x0091F9F0 GASValue::SetBool

// FUNCTION: 0x0091FA10 GASEnvironment::CreateConstString

// FUNCTION: 0x0091FA50 GASEnvironment::CreateString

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

// 0x00920030 in the exe: folded with Graphics::MaterialArtVector4f::GetValuePointer (annotated there).
const GFxWStringBuffer &GFxTextClipboard::GetText() const
{
    return PlainText;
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

// FUNCTION: 0x009200A0 GASPrototype<GASTextFieldObject,GASEnvironment>::SetConstructor

// FUNCTION: 0x00920110 PixelsToTwips<float>

// FUNCTION: 0x00920150 std::find_lower_bound<KeyMapEntryComparator>

class GFxStyledText *GFxTextClipboard::GetStyledText() const
{
    return pStyledText;
}

// FUNCTION: 0x009201A0 std::find_lower_bound<KeyCodeComparator>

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

// FUNCTION: 0x00920600 GFxStyledText::HTMLImageTagInfo::HTMLImageTagInfo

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
inline void GFxEditTextCharacter::TextDocumentListener::View_OnChanged(GFxTextDocView &)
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
    if (!field->HasStyleSheet())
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
        if (!field->HasStyleSheet() && fn.NArgs >= 3)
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
        if (!field->HasStyleSheet() && fn.NArgs >= 1 && field->pDocument->HasEditorKit())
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
        if (!field->HasStyleSheet() && fn.NArgs >= 1)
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
        if (!field->HasStyleSheet() && fn.NArgs >= 1)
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

static __forceinline void ScaleImageRow(Float (&row)[3], Float factor)
{
    for (unsigned i = 0; i < 3; ++i)
        row[i] *= factor;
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

// FUNCTION: 0x00922FC0 GFxTextHighlightInfo::GetTextColor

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
        static const char *const g_gfxTagLoaderNames[3] = {"None", "Pixel", "LCD"};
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

// FUNCTION: 0x00924690 std::ghash_set<std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>::node_hashf> >::find_index_core<std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>::node_ref>

// FUNCTION: 0x00924770 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::GetIteratorByNearestIndex

// FUNCTION: 0x009247B0 std::ghash_set<std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>::node_hashf> >::find_index_core<GFxString>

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

// FUNCTION: 0x00924F90 std::ghash_set::clear

// FUNCTION: 0x00924FF0 std::garray_base<GASValue>::operator=

// FUNCTION: 0x00925040 std::garray<GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> >::resize_impl

// FUNCTION: 0x00925120 std::ghashset_entry<GFxString,GPtr<GFxTextImageDesc> >::clear

// FUNCTION: 0x00925160 std::garray<GFxStyledText::HTMLImageTagInfo>::resize_impl

// FUNCTION: 0x009252B0 std::ghashset_entry<std::ghash_node<GASString,GASObject::Watchpoint,GASStringHashFunctor> >::clear

// FUNCTION: 0x009252F0 std::ghash_set<std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>::node_hashf> >::remove_alt<GFxString>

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
        if (!field->HasStyleSheet() && fn.NArgs >= 1)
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

// The non-const overload shares the const one's body (0x0092AC70).
GASObject *GFxEditTextCharacter::GetASObject()
{
    return ASTextFieldObj;
}

// GFxTextKeyMap::AddKeyEntry (GFxTextField_unit.cpp) calls this out of line.
// FUNCTION: 0x009261F0 std::garray_base<GFxTextKeyMap::KeyMapEntry>::insert
template void GTL::garray_base<GFxTextKeyMap::KeyMapEntry, GTL::garray<GFxTextKeyMap::KeyMapEntry> >::insert(
    UPInt, const GFxTextKeyMap::KeyMapEntry &);

// FUNCTION: 0x00926260 std::garray_base<GASValue,std::garray<GASValue> >::push_back

// FUNCTION: 0x00926290 GASPagedStack<GASValue>::PopPage

// FUNCTION: 0x00926310 std::ghash_set::clear

// FUNCTION: 0x00926390 std::ghash_set::clear

// FUNCTION: 0x00926410 std::ghash_set::set_raw_capacity

// FUNCTION: 0x00926580 std::garray_base<GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> >::remove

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

// FUNCTION: 0x00926EC0 std::ghash<GFxString,GPtr<GFxTextImageDesc> >::get

// FUNCTION: 0x00926F20 GASEnvironment::Push<GASValue>

// FUNCTION: 0x00926F50 std::ghash_set<std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>::node_hashf> >::set_raw_capacity

// FUNCTION: 0x009270F0 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::Iterator::InsertBefore

// FUNCTION: 0x00927110 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::Iterator::InsertAfter

// FUNCTION: 0x00927130 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::Iterator::Remove

// From src/ThirdParty_Scaleform/0x009272E0_FUN_009272E0.cpp
// FUNCTION: 0x009272E0 std::ghash_set<std::ghash_node<GASString,GASLazyClassFactory,GASStringHashFunctor>,std::ghash_node<GASString,GASLazyClassFactory,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GASLazyClassFactory,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GASLazyClassFactory,GASStringHashFunctor>,std::ghash_node<GASString,GASLazyClassFactory,GASStringHashFunctor>::node_hashf> >::add<std::ghash_node<GASString,GASLazyClassFactory,GASStringHashFunctor> >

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

// FUNCTION: 0x00927B10 std::ghash_set::add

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

// FUNCTION: 0x00924650 std::ghashset_entry<std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>>::ghashset_entry
// FUNCTION: 0x00928310 std::ghash_set<std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>>::add<std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>::node_ref>
// FUNCTION: 0x009284E0 GFxTextDocView::CreateImageSubstitutor

template void GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::InsertRange(
    SPInt, UPInt, const GFxEditTextCharacter::CSSHolder::UrlZone &);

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

// FUNCTION: 0x00928730 std::ghash_set::set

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

// Shared ICF stub (0x005BDCF0).
void GASTextFieldProto::GlobalCtor(const GASFnCall &)
{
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

// FUNCTION: 0x00929A10 GASPrototype<GASTextFieldObject,GASEnvironment>::GASPrototype

// FUNCTION: 0x00929AF0 GASString::CompareBuiltIn_CaseCheck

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

// FUNCTION: 0x008CED90 GASTextFieldObject::GetObjectType

// FUNCTION: 0x00920130 TwipsToPixels<double>

// FUNCTION: 0x00920140 PixelsToTwips<double>

// FUNCTION: 0x00924480 std::ghashset_entry<std::ghash_node<GASString,GASMember,GASStringHashFunctor>,std::ghash_node<GASString,GASMember,GASStringHashFunctor>::node_hashf>::clear

// FUNCTION: 0x00927150 std::ghash_set<enum GASBuiltinType,GPtr<GASObject> >::add<std::ghash_node<enum GASBuiltinType,GPtr<GASObject> > >
