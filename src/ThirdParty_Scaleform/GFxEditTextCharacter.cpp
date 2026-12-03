// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
// GFxEditTextCharacter: the dynamic/input text field character (Scaleform
// GFx), exe 0x00920760..0x0092E340.
#define GFXTEXTIMAGEDESC_OUT_OF_LINE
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

void (GFxEditTextCharacter::*EmitTextFieldSetHtml)(bool) = &GFxEditTextCharacter::SetHtml;
void (GFxEditTextCharacter::*EmitTextFieldSetPassword)(bool) = &GFxEditTextCharacter::SetPassword;
void (GFxEditTextCharacter::*EmitTextFieldSetMouseWheelEnabled)(bool) = &GFxEditTextCharacter::SetMouseWheelEnabled;
void (GFxEditTextCharacter::*EmitTextFieldSetCondenseWhite)(bool) = &GFxEditTextCharacter::SetCondenseWhite;
void (GFxEditTextCharacter::*EmitTextFieldSetHandCursor)(bool) = &GFxEditTextCharacter::SetHandCursor;
void (GFxEditTextCharacter::*EmitTextFieldSetUseRichClipboard)(bool) = &GFxEditTextCharacter::SetUseRichClipboard;
void (GFxEditTextCharacter::*EmitTextFieldSetAlwaysShowSelection)(bool) = &GFxEditTextCharacter::SetAlwaysShowSelection;
void (GFxEditTextCharacter::*EmitTextFieldSetNoAutoSelection)(bool) = &GFxEditTextCharacter::SetNoAutoSelection;
void (GFxEditTextCharacter::*EmitTextFieldSetIMEDisabledFlag)(bool) = &GFxEditTextCharacter::SetIMEDisabledFlag;

void (GFxEditTextCharacter::*EmitTextFieldDirtyFlag)() = &GFxEditTextCharacter::SetDirtyFlag;
void (GFxEditTextCharacter::*EmitTextFieldResetBlink)(bool, bool) = &GFxEditTextCharacter::ResetBlink;

void (GFxEditTextCharacter::*EmitTextFieldSetSelectable)(bool) = &GFxEditTextCharacter::SetSelectable;
Float (GFxTextDocView::*EmitDocViewGetFontScaleFactor)() const = &GFxTextDocView::GetFontScaleFactor;

extern const unsigned short g_gfxTextAlignTable[6];

static __forceinline void SetTextFieldDirty(GFxEditTextCharacter *ch)
{
    GFxMovieRoot *root = ch->GetMovieRoot();
    if (root)
        root->SetDirtyFlag();
}

// FUNCTION: 0x0091FE10 GFxEditTextCharacter::SetDirtyFlag

// FUNCTION: 0x0091FE30 GFxEditTextCharacter::SetHtml

// FUNCTION: 0x0091FE50 GFxEditTextCharacter::SetPassword

// FUNCTION: 0x0091FE70 GFxEditTextCharacter::SetMouseWheelEnabled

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

static __forceinline void ScaleImageRow(Float (&row)[3], Float factor)
{
    for (unsigned i = 0; i < 3; ++i)
        row[i] *= factor;
}

// FUNCTION: 0x00922CB0 std::ghash_node<GFxString,GPtr<GFxTextImageDesc> >::operator=

// Broadcasts a queued text-field event using the remaining arguments.
// FUNCTION: 0x00923640
void FUN_00923640(const GASFnCall &fn)
{
    GASString eventName = fn.Arg(0).ToString(fn.Env);
    GASEnvironment *env = fn.Env;
    GASAsBroadcaster::BroadcastMessage(env, fn.ThisPtr, eventName, fn.NArgs - 1, env->GetTopIndex() - 1);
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

// FUNCTION: 0x00925120 std::ghashset_entry<GFxString,GPtr<GFxTextImageDesc> >::clear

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

inline void GFxEditTextCharacter::TextDocumentListener::View_OnVScroll(GFxTextDocView &view, UInt)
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

// FUNCTION: 0x0092A9D0 GFxEditTextCharacter::SetCondenseWhite

// FUNCTION: 0x0092A9F0 GFxEditTextCharacter::SetHandCursor

// FUNCTION: 0x0092AA10 GFxEditTextCharacter::SetNoTranslate
extern void (GFxEditTextCharacter::*const EmitTextFieldSetNoTranslate)(bool) = &GFxEditTextCharacter::SetNoTranslate;

// FUNCTION: 0x0092AA30 GFxEditTextCharacter::SetUseRichClipboard

// FUNCTION: 0x0092AA50 GFxEditTextCharacter::SetAlwaysShowSelection

// FUNCTION: 0x0092AA70 GFxEditTextCharacter::SetNoAutoSelection

// FUNCTION: 0x0092AA90 GFxEditTextCharacter::SetIMEDisabledFlag

// FUNCTION: 0x0092AAC0
UInt32 GFxEditTextCharacter::GetStandardMemberBitMask() const
{
    return M_BitMask_PhysicalMembers | M_BitMask_CommonMembers | (1 << M_target) | (1 << M_url) | (1 << M_filters) |
           (1 << M_tabEnabled) | (1 << M_tabIndex) | (1 << M_quality) | (1 << M_highquality) | (1 << M_soundbuftime) |
           (1 << M_xmouse) | (1 << M_ymouse);
}

// Returns ASTextFieldObj at offset 0xEC (GFxEditTextCharacter::GetASObject,
// slots 53/54).
// FUNCTION: 0x0092AC70
GASObject *GFxEditTextCharacter::GetASObject() const
{
    return ASTextFieldObj;
}

// The non-const overload shares the const one's body (0x0092AC70).
GASObject *GFxEditTextCharacter::GetASObject()
{
    return ASTextFieldObj;
}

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

// FUNCTION: 0x0092B8C0 GFxEditTextCharacter::SetSelectable

// FUNCTION: 0x0092B8F0
void GFxEditTextCharacter::SetFilters(const GFxTextFilter &filters)
{
    if (pDocument)
        pDocument->SetFilters(filters);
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

struct FUN_00925E10_Object
{
    void FUN_00925E10(unsigned, unsigned, struct Pair *);
};

// 0x0092B7C0 is GWeakPtr<GFxASCharacter>::operator GPtr<GFxASCharacter>();
// kept as FUN_0092B7C0 because daodb.demangle strips the conversion target type.
struct GWeakPtrTopmostHelper
{
    __declspec(noalias) GPtr<GFxASCharacter> FUN_0092B7C0();
};

// From src/ThirdParty_Scaleform/0x0092D8C0_FUN_0092D8C0.cpp
// FUNCTION: 0x0092D8C0
void GFxEditTextCharacter::PropagateMouseEvent(const GFxEventId &id)
{
    GFxMovieRoot *movie = GetMovieRoot();
    if (!movie)
        return;

    const GFxMouseState *ms = movie->GetMouseState(static_cast<SInt8>(id.MouseIndex));
    GPtr<GFxASCharacter> topMost =
        reinterpret_cast<GWeakPtrTopmostHelper *>(const_cast<GWeakPtr<GFxASCharacter> *>(&ms->TopmostEntity))
            ->FUN_0092B7C0();
    if (topMost.GetPtr() != this)
    {
        if (pCSS && pCSS->pASStyleSheet && IsHtml() && pDocument->MayHaveUrl())
        {
            reinterpret_cast<FUN_00925E10_Object *>(this)->FUN_00925E10(1, static_cast<SInt8>(id.MouseIndex), 0);
            reinterpret_cast<FUN_00925E10_Object *>(this)->FUN_00925E10(3, static_cast<SInt8>(id.MouseIndex), 0);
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
                reinterpret_cast<FUN_00925E10_Object *>(this)->FUN_00925E10(1, static_cast<SInt8>(id.MouseIndex),
                                                                            reinterpret_cast<Pair *>(&range));
            reinterpret_cast<FUN_00925E10_Object *>(this)->FUN_00925E10(1, static_cast<SInt8>(id.MouseIndex), 0);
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
                reinterpret_cast<FUN_00925E10_Object *>(this)->FUN_00925E10(0, static_cast<SInt8>(id.MouseIndex),
                                                                            reinterpret_cast<Pair *>(&range));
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
                reinterpret_cast<FUN_00925E10_Object *>(this)->FUN_00925E10((s->GetButtonsState() & 1) ? 0 : 2,
                                                                            static_cast<SInt8>(id.MouseIndex),
                                                                            reinterpret_cast<Pair *>(&range));
            else
            {
                reinterpret_cast<FUN_00925E10_Object *>(this)->FUN_00925E10(1, static_cast<SInt8>(id.MouseIndex), 0);
                reinterpret_cast<FUN_00925E10_Object *>(this)->FUN_00925E10(3, static_cast<SInt8>(id.MouseIndex), 0);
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
            reinterpret_cast<FUN_00925E10_Object *>(this)->FUN_00925E10(3, static_cast<SInt8>(id.MouseIndex), 0);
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

// FUNCTION: 0x00920110 PixelsToTwips<float>
// FUNCTION: 0x009201F0 std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>::operator=
// FUNCTION: 0x00920240 GASString::operator=
// FUNCTION: 0x00920370 GASObjectInterface::GetConstMemberRaw
// FUNCTION: 0x00920650 GFxTextDocView::DocumentListener::Editor_OnCharacter
// FUNCTION: 0x00920730 GFxEditTextCharacter::IsReadOnly
// FUNCTION: 0x00920A40 GFxEditTextCharacter::HasStyleSheet
// FUNCTION: 0x009229C0 std::garray_base<GASValue,std::garray<GASValue> >::reserve
// FUNCTION: 0x00922A50 std::garray_base<GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> >::reserve
// FUNCTION: 0x00922B30 std::garray_base<GFxTextDocView::ImageSubstitutor::Element>::reserve
// FUNCTION: 0x00924320 std::garray<GASValue>::resize_impl
// FUNCTION: 0x009244B0 std::garray<GFxTextDocView::ImageSubstitutor::Element>::resize_impl
// FUNCTION: 0x00925040 std::garray<GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> >::resize_impl
// FUNCTION: 0x00926260 std::garray_base<GASValue,std::garray<GASValue> >::push_back
// FUNCTION: 0x00926EA0 std::garray<GASValue>::~garray
// FUNCTION: 0x0092AC80 GFxEditTextCharacter::UpdateAutosizeSettings
// FUNCTION: 0x0092D880 std::garray_base<GPoint<float>,std::garray<GPoint<float> > >::push_back
// FUNCTION: 0x0092E1E0 GFxEditTextCharacter::CSSHolderPtr::operator=
// FUNCTION: 0x00922DC0 std::ghashset_entry<std::ghash_node<GASString,GASLazyClassFactory,GASStringHashFunctor>>::ghashset_entry
// FUNCTION: 0x00924890 std::ghash_set<std::ghash_node<GASString,GASLazyClassFactory,GASStringHashFunctor>>::clear
// FUNCTION: 0x009248F0 std::ghash_node<GASString,GASLazyClassFactory,GASStringHashFunctor>::operator=
// FUNCTION: 0x00925590 std::ghash_node<GASString,GASLazyClassFactory,GASStringHashFunctor>::operator=
// FUNCTION: 0x00926670 std::ghash_set<std::ghash_node<GASString,GASLazyClassFactory,GASStringHashFunctor>>::set_raw_capacity

// FUNCTION: 0x00924650 std::ghashset_entry<std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>>::ghashset_entry
// FUNCTION: 0x00928310 std::ghash_set<std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>>::add<std::ghash_node<GFxString,GPtr<GFxTextImageDesc>,GFxString::NoCaseHashFunctor>::node_ref>
// FUNCTION: 0x009284E0 GFxTextDocView::CreateImageSubstitutor
// FUNCTION: 0x0092A680 GFxASCharacter::SetHitTestDisableFlag
// FUNCTION: 0x0092ABE0 GFxEditTextCharacter::IsSelectable

template void GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::InsertRange(
    SPInt, UPInt, const GFxEditTextCharacter::CSSHolder::UrlZone &);
// FUNCTION: 0x00922D00 GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone>::GRangeData
// FUNCTION: 0x00922D90 GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone>::IsDataEqual
// FUNCTION: 0x00922E00 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::FindNearestRangeIndex
// FUNCTION: 0x00924770 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::GetIteratorByNearestIndex
// FUNCTION: 0x00925440 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::ExpandRange
// FUNCTION: 0x009254D0 GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone>::operator=
// FUNCTION: 0x00926580 std::garray_base<GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> >::remove
// FUNCTION: 0x009265F0 std::garray_base<GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> >::insert
// FUNCTION: 0x00927130 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::Iterator::Remove
// FUNCTION: 0x00927730 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::SetRange
// FUNCTION: 0x009282A0 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::SetRange
// FUNCTION: 0x00928700 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::InsertRange
// FUNCTION: 0x00927C90 std::ghash_set<std::ghash_node<GASString,GASLazyClassFactory,GASStringHashFunctor> >::add<std::ghash_node<GASString,GASLazyClassFactory,GASStringHashFunctor>::node_ref>

// GFxTextKeyMap::AddKeyEntry (GFxTextField_unit.cpp) calls this out of line.
// FUNCTION: 0x009261F0 std::garray_base<GFxTextKeyMap::KeyMapEntry>::insert
template void GTL::garray_base<GFxTextKeyMap::KeyMapEntry, GTL::garray<GFxTextKeyMap::KeyMapEntry> >::insert(
    UPInt, const GFxTextKeyMap::KeyMapEntry &);

// FUNCTION: 0x00926F20 GASEnvironment::Push<GASValue>
// FUNCTION: 0x00927410 GASEnvironment::Drop1
// FUNCTION: 0x0092AB50 GFxTextDocView::GetFontScaleFactor
// FUNCTION: 0x0092AB70 GFxTextFilter::operator=

// FUNCTION: 0x0091FB50 GFxTextFormat::IsUrlSet

// FUNCTION: 0x0092E220
GFxEditTextCharacter::~GFxEditTextCharacter()
{
    delete pImageDescAssoc;
    pImageDescAssoc = 0;
    pDocument->Close();
    delete pShadow;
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

// FUNCTION: 0x00928B10 GASGlobalContext::AddBuiltinClassRegistry<GASStyleSheetCtorFunction>

// FUNCTION: 0x0092AAB0 GFxEditTextCharacter::GetTextValue
