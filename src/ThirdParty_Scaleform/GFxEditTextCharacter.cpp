// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include <wchar.h>
#include <ctype.h>
#include <wctype.h>
#include <math.h>
#include <string.h>
#include <float.h>
#include "gfx/GStd.h"
#include "gfx/GFunctions.h"
#include "GFxString.h"
#include "GStd.h"
#include "gfx/GFxValue.h"
#include "gfx/GFxFilterDesc.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxASString.h"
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
#include "gfx/GRenderer.h"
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
#include "gfx/GFxText.h"
#include "gfx/GFxShapeWithStyles.h"

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

static const unsigned short g_gfxTextAlignTable[6] = {0, 1, 2, 2, 1, 3};

static __forceinline void SetTextFieldDirty(GFxEditTextCharacter *ch)
{
    GFxMovieRoot *root = ch->GetMovieRoot();
    if (root)
        root->SetDirtyFlag();
}

// FUNCTION: 0x0092A5A0 GASValue::SetInt

// FUNCTION: 0x0092A5D0 GFxTextFilter::UpdateShadowOffset

// FUNCTION: 0x0092A650 GFxASCharacter::GeomDataType::GeomDataType

// FUNCTION: 0x0092A680 GFxASCharacter::SetHitTestDisableFlag

// FUNCTION: 0x0092A6A0 GASEnvironment::CreateString

// FUNCTION: 0x0092A6D0 GASStringContext::CompareConstString_CaseCheck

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

// FUNCTION: 0x0092AAB0
const char *GFxEditTextCharacter::GetTextValue(GASEnvironment *) const
{
    return "";
}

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

// FUNCTION: 0x0092ABE0 GFxEditTextCharacter::IsSelectable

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

// FUNCTION: 0x0092AC80
void GFxEditTextCharacter::UpdateAutosizeSettings()
{
    const bool autoSizeByX = (IsAutoSize() && !(pDocument->IsWordWrap() && pDocument->IsMultiline()));
    const bool autoSizeByY = IsAutoSize();
    if (autoSizeByX)
        pDocument->SetAutoSizeX();
    else
        pDocument->ClearAutoSizeX();
    if (autoSizeByY)
        pDocument->SetAutoSizeY();
    else
        pDocument->ClearAutoSizeY();
    SetNeedUpdateGeomData();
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

// FUNCTION: 0x0092B0B0
inline void GFxEditTextCharacter::ResetBlink(bool state, bool blocked)
{
    if (pDocument->HasEditorKit())
    {
        pDocument->GetEditorKit()->ResetBlink(state, blocked);
        SetDirtyFlag();
    }
}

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

// FUNCTION: 0x0092B8C0
void GFxEditTextCharacter::SetSelectable(bool v)
{
    GFxTextEditorKit *peditor = pDocument->GetEditorKit();
    if (v)
    {
        peditor = CreateEditorKit();
        peditor->SetSelectable();
    }
    else if (peditor)
        peditor->ClearSelectable();
}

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

// FUNCTION: 0x0092AAD0 TwipsToPixels<unsigned int>
