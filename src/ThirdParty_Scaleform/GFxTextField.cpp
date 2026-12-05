// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GUTF8Util.h"

#include "gfx/GRenderer.h"

#include "gfx/GFxCharacter.h"
#include "gfx/GFxShape.h"
#include "gfx/GFxShapeCharacterDef.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxFontResource.h"
#include "gfx/GFxEditTextCharacter.h"
#include "gfx/Text/GFxTextDocView.h"
#include "gfx/GFxTextFormat.h"
#include "gfx/GFxAsBroadcaster.h"

#include "gfx/GFxNumber.h"
#include "gfx/GFxRectangle.h"
#include "gfx/GFxMouse.h"

#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"

#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxLoadProcess.h"

#include "gfx/GFxBitmapData.h"
#include "gfx/GFxArray.h"
#include "gfx/GFxIMEManager.h"
#include "gfx/GASStyleSheetProto.h"
#include "gfx/Text/GFxStyledText.h"
#include "gfx/Text/GFxStyleSheet.h"
#include <string.h>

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

void GASTextFieldObject::SetIMECompositionStringStyles(const GFxTextIMEStyle &imeStylesArg)
{
    if (!pIMECompositionStringStyles)
        pIMECompositionStringStyles = new GFxTextIMEStyle(imeStylesArg);
    else
        *pIMECompositionStringStyles = imeStylesArg;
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

class GFxStyledText *GFxTextClipboard::GetStyledText() const
{
    return pStyledText;
}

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

GFxTextKeyMap *GFxTextKeyMap::InitMacKeyMap()
{
    return InitWindowsKeyMap();
}

// Keep the shared inline virtual functions available as out-of-line COMDATs.
#pragma inline_depth(0)
void EmitCharacterPropagateEvents(GFxCharacter &character, const GFxEventId &event, int *keyMask)
{
    character.GFxCharacter::PropagateMouseEvent(event);
    character.GFxCharacter::PropagateKeyEvent(event, keyMask);
}

UInt EmitTextDocumentListenerOnKey(GFxTextDocView::DocumentListener &listener, GFxTextEditorKit &editor, UInt keyCode)
{
    return listener.GFxTextDocView::DocumentListener::Editor_OnKey(editor, keyCode);
}
UInt EmitGFxEditTextCharacterDef_GetResourceTypeCode(const GFxEditTextCharacterDef &def)
{
    return def.GFxEditTextCharacterDef::GetResourceTypeCode();
}
#pragma inline_depth()

// FUNCTION: 0x0091FC60 GFxCharacter::PropagateMouseEvent
// FUNCTION: 0x0091FC70 GFxCharacter::PropagateKeyEvent
// FUNCTION: 0x00920640 GFxTextDocView::DocumentListener::Editor_OnKey
// FUNCTION: 0x00920720 GFxEditTextCharacterDef::GetResourceTypeCode

// FUNCTION: 0x00920150 std::find_lower_bound<KeyMapEntryComparator>
// FUNCTION: 0x009201A0 std::find_lower_bound<KeyCodeComparator>
// FUNCTION: 0x00922390 GASTextFieldObject::GetIMECompositionStringStyles
// FUNCTION: 0x009243E0 std::garray<GFxTextKeyMap::KeyMapEntry>::resize_impl
// FUNCTION: 0x00924DD0 GASTextFieldObject::SetIMECompositionStringStyles

// FUNCTION: 0x009223C0 GFxTextHighlightInfo::operator=

// FUNCTION: 0x0091FB70 GFxTextIMEStyle::SetElement
// FUNCTION: 0x0091FE90 GFxTextIMEStyle::operator=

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
#pragma intrinsic(_ReadWriteBarrier)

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
#pragma inline_depth()
} // namespace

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

template __declspec(noinline) void GTL::garray_base<
    GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone>,
    GTL::garray<GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> > >::
    insert(UPInt, const GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> &);

// From src/ThirdParty_Scaleform/0x00927110_FUN_00927110.cpp
// FUNCTION: 0x00927110 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::Iterator::InsertAfter
template void GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::Iterator::InsertAfter(
    const GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> &);

template <>
void GTL::garray_base<GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone>,
                      GTL::garray<GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> > >::
    insert(UPInt, const GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> &);

// FUNCTION: 0x009270F0 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::Iterator::InsertBefore
template void GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::Iterator::InsertBefore(
    const GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> &);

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
