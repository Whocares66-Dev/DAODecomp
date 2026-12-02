// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxStage.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxAsBroadcaster.h"

void FUN_009BE430(const GASFnCall &fn);

// Stage resolves the weak reference inline before reading the viewport.
template <> inline GWeakPtr<GFxMovieRoot>::operator GPtr<GFxMovieRoot>()
{
    CheckProxy();
    return GPtr<GFxMovieRoot>(pObject);
}

// FUNCTION: 0x009BD3C0
GASStageCtorFunction::GASStageCtorFunction(GASStringContext *psc, GFxMovieRoot *movieRoot)
    : GASCFunctionObject(FUN_009BE430), MovieRoot(movieRoot)
{
    GASAsBroadcaster::Initialize(psc, this);
    GASObject::SetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_width), GASValue(GASValue::UNSET));
    GASObject::SetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_height), GASValue(GASValue::UNSET));
    SetConstMemberRaw(psc, "scaleMode", GASValue(GASValue::UNSET));
    SetConstMemberRaw(psc, "align", GASValue(GASValue::UNSET));
    SetConstMemberRaw(psc, "showMenu", GASValue(true));
}

// FUNCTION: 0x009BD560
bool GASStageCtorFunction::GetMemberRaw(GASStringContext *psc, const GASString &name, GASValue *val)
{
    GPtr<GFxMovieRoot> proot = MovieRoot;
    if (psc->GetBuiltin(GASBuiltin_width).CompareBuiltIn_CaseCheck(name, psc->IsCaseSensitive()))
    {
        val->SetInt(int(TwipsToPixels(proot->VisibleFrameRect.Width())));
        return true;
    }
    else if (psc->GetBuiltin(GASBuiltin_height).CompareBuiltIn_CaseCheck(name, psc->IsCaseSensitive()))
    {
        val->SetInt(int(TwipsToPixels(proot->VisibleFrameRect.Height())));
        return true;
    }
    else if (psc->CompareConstString_CaseCheck(name, "scaleMode"))
    {
        const char *pmode;
        switch (proot->GetViewScaleMode())
        {
        case GFxMovieView::SM_NoScale:
            pmode = "noScale";
            break;
        case GFxMovieView::SM_ExactFit:
            pmode = "exactFit";
            break;
        case GFxMovieView::SM_NoBorder:
            pmode = "noBorder";
            break;
        default:
            pmode = "showAll";
            break;
        }
        val->SetString(psc->CreateConstString(pmode));
        return true;
    }
    else if (psc->CompareConstString_CaseCheck(name, "align"))
    {
        const char *palign;
        switch (proot->GetViewAlignment())
        {
        case GFxMovieView::Align_TopCenter:
            palign = "T";
            break;
        case GFxMovieView::Align_BottomCenter:
            palign = "B";
            break;
        case GFxMovieView::Align_CenterLeft:
            palign = "L";
            break;
        case GFxMovieView::Align_CenterRight:
            palign = "R";
            break;
        case GFxMovieView::Align_TopLeft:
            palign = "LT";
            break;
        case GFxMovieView::Align_TopRight:
            palign = "TR";
            break;
        case GFxMovieView::Align_BottomLeft:
            palign = "LB";
            break;
        case GFxMovieView::Align_BottomRight:
            palign = "RB";
            break;
        default:
            palign = "";
            break;
        }
        val->SetString(psc->CreateConstString(palign));
        return true;
    }
    return GASObject::GetMemberRaw(psc, name, val);
}
