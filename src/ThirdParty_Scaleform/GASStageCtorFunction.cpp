// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxStage.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxAsBroadcaster.h"
#include "gfx/GFxRectangle.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSoundObject.h"

// Stage resolves the weak reference inline before reading the viewport.
template <> inline GWeakPtr<GFxMovieRoot>::operator GPtr<GFxMovieRoot>()
{
    CheckProxy();
    return GPtr<GFxMovieRoot>(pObject);
}

extern const GASNameFunction g_gasStageFunctionTable[];

// Same code as GASSelectionProto::GlobalCtor; the exe keeps one copy (0x009BE430).
void GASStageProto::GlobalCtor(const GASFnCall &fn)
{
    fn.Result->SetNull();
}

// FUNCTION: 0x009A8280 GASPrototype<GASStageObject,GASEnvironment>::AddInterface

const GASNameFunction g_gasStageFunctionTable[] = {{"addListener", &GASSoundProto::GetTransform},
                                                   {"removeListener", &GASSoundProto::GetTransform},
                                                   {"broadcastMessage", &GASSoundProto::GetTransform},
                                                   {0, 0}};

// FUNCTION: 0x009BD2B0 GASStringContext::CompareConstString_CaseInsensitive

// FUNCTION: 0x009BD320
bool GASStageCtorFunction::SetMemberRaw(GASStringContext *psc, const GASString &name, const GASValue &val,
                                        const GASPropFlags &flags)
{
    if (psc->GetBuiltin(GASBuiltin_width).CompareBuiltIn_CaseCheck(name, psc->IsCaseSensitive()) ||
        psc->GetBuiltin(GASBuiltin_height).CompareBuiltIn_CaseCheck(name, psc->IsCaseSensitive()))
        return true;
    return GASObject::SetMemberRaw(psc, name, val, flags);
}

// FUNCTION: 0x009BD3C0
GASStageCtorFunction::GASStageCtorFunction(GASStringContext *psc, GFxMovieRoot *movieRoot)
    : GASCFunctionObject(GASStageProto::GlobalCtor), MovieRoot(movieRoot)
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

// Stage.align: "T", "B", "L", "R" and their two-letter corners, either order.
static GINLINE GFxMovieView::AlignType ParseAlign(const GASString &align)
{
    UInt32 c1 = 0;
    UInt len = align.GetLength();
    if (len >= 1)
    {
        UInt32 c0 = align.GetCharAt(0);
        if (len >= 2)
            c1 = align.GetCharAt(1);
        if ((c0 == 'T' && c1 == 'L') || (c0 == 'L' && c1 == 'T'))
            return GFxMovieView::Align_TopLeft;
        if ((c0 == 'T' && c1 == 'R') || (c0 == 'R' && c1 == 'T'))
            return GFxMovieView::Align_TopRight;
        if ((c0 == 'B' && c1 == 'L') || (c0 == 'L' && c1 == 'B'))
            return GFxMovieView::Align_BottomLeft;
        if ((c0 == 'B' && c1 == 'R') || (c0 == 'R' && c1 == 'B'))
            return GFxMovieView::Align_BottomRight;
        if (c0 == 'T')
            return GFxMovieView::Align_TopCenter;
        if (c0 == 'B')
            return GFxMovieView::Align_BottomCenter;
        if (c0 == 'L')
            return GFxMovieView::Align_CenterLeft;
        if (c0 == 'R')
            return GFxMovieView::Align_CenterRight;
    }
    return GFxMovieView::Align_Center;
}

// A Rectangle object holding a rectangle (Stage.visibleRect and the onResize argument).
// FUNCTION: 0x009BD810
GASValue GFxStage_CreateRectangle(GASEnvironment *penv, const GRectF &rect)
{
    GASValue result;
    GPtr<GASRectangleObject> prect = *static_cast<GASRectangleObject *>(
        penv->OperatorNew(penv->GetGC()->FlashGeomPackage, penv->GetBuiltin(GASBuiltin_Rectangle)));
    prect->SetProperties(penv, GASRect(rect.Left, rect.Top, rect.Right, rect.Bottom));
    result.SetAsObject(prect);
    return result;
}

// FUNCTION: 0x009BD890
bool GASStageCtorFunction::GetMember(GASEnvironment *penv, const GASString &name, GASValue *val)
{
    if (penv->CheckExtensions())
    {
        if (penv->GetSC()->CompareConstString_CaseCheck(name, "visibleRect"))
        {
            GRectF rect = penv->GetMovieRoot()->GetVisibleFrameRect();
            *val = GFxStage_CreateRectangle(penv, rect);
            return true;
        }
        if (penv->GetSC()->CompareConstString_CaseCheck(name, "safeRect"))
        {
            GRectF safeRect = penv->GetMovieRoot()->GetSafeRect();
            if (safeRect.IsEmpty())
                safeRect = penv->GetMovieRoot()->GetVisibleFrameRect();
            *val = GFxStage_CreateRectangle(penv, safeRect);
            return true;
        }
        if (penv->GetSC()->CompareConstString_CaseCheck(name, "originalRect"))
        {
            GRectF rect = penv->GetMovieRoot()->GetMovieDef()->GetFrameRect();
            *val = GFxStage_CreateRectangle(penv, rect);
            return true;
        }
    }
    return GASCFunctionObject::GetMember(penv, name, val);
}

// FUNCTION: 0x009BDA30
void GASStageCtorFunction::NotifyOnResize(GASEnvironment *penv)
{
    if (penv->CheckExtensions())
    {
        GRectF rect = penv->GetMovieRoot()->GetVisibleFrameRect();
        GASValue visibleRect = GFxStage_CreateRectangle(penv, rect);
        penv->Push(visibleRect);
        GASAsBroadcaster::BroadcastMessage(penv, this, penv->CreateConstString("onResize"), 1, penv->GetTopIndex());
        penv->Drop1();
    }
    else
        GASAsBroadcaster::BroadcastMessage(penv, this, penv->CreateConstString("onResize"), 0, 0);
}

// FUNCTION: 0x009BDBA0
void GASStageCtorFunction::NotifyOnResize(const GASFnCall &fn)
{
    GASValue stageCtorVal;
    if (fn.Env->GetGC()->pGlobal->GetMemberRaw(fn.Env->GetSC(), fn.Env->GetBuiltin(GASBuiltin_Stage), &stageCtorVal) &&
        !stageCtorVal.IsFunctionName())
    {
        GASObjectInterface *pstageObj = stageCtorVal.ToObject(fn.Env);
        if (pstageObj)
            static_cast<GASStageCtorFunction *>(pstageObj)->NotifyOnResize(fn.Env);
    }
}

// FUNCTION: 0x009BDC20
bool GASStageCtorFunction::SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val,
                                     const GASPropFlags &flags)
{
    GPtr<GFxMovieRoot> proot = MovieRoot;
    GASStringContext *psc = penv->GetSC();
    if (psc->CompareConstString_CaseCheck(name, "scaleMode"))
    {
        GASString scaleMode = val.ToString(penv);
        GFxMovieView::ScaleModeType oldScaleMode = proot->GetViewScaleMode();
        GFxMovieView::ScaleModeType scaleModeValue;
        if (psc->CompareConstString_CaseInsensitive(scaleMode, "noScale"))
            scaleModeValue = GFxMovieView::SM_NoScale;
        else if (psc->CompareConstString_CaseInsensitive(scaleMode, "exactFit"))
            scaleModeValue = GFxMovieView::SM_ExactFit;
        else if (psc->CompareConstString_CaseInsensitive(scaleMode, "noBorder"))
            scaleModeValue = GFxMovieView::SM_NoBorder;
        else
            scaleModeValue = GFxMovieView::SM_ShowAll;
        proot->SetViewScaleMode(scaleModeValue);
        if (oldScaleMode != scaleModeValue && scaleModeValue == GFxMovieView::SM_NoScale)
            NotifyOnResize(penv);
        return true;
    }
    else if (psc->CompareConstString_CaseCheck(name, "align"))
    {
        GASString align = val.ToString(penv).ToUpper();
        proot->SetViewAlignment(ParseAlign(align));
        return true;
    }
    return GASObject::SetMember(penv, name, val, flags);
}

// FUNCTION: 0x009BDFE0 GASPrototype<GASStageObject,GASEnvironment>::~GASPrototype
template GASPrototype<GASStageObject, GASEnvironment>::~GASPrototype();

// FUNCTION: 0x009BE070
GASStageProto::GASStageProto(GASStringContext *sc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASStageObject>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, g_gasStageFunctionTable, prototype);
}

// FUNCTION: 0x009BE0C0
GASFunctionRef GASStageCtorFunction::Register(GASGlobalContext *pgc)
{
    GASStringContext sc(pgc, 8);
    GASFunctionRef ctor(*new GASStageCtorFunction(&sc, pgc->GetMovieRoot()));
    GPtr<GASObject> proto = *new GASStageProto(&sc, pgc->GetPrototype(GASBuiltin_Object), ctor);
    pgc->SetPrototype(GASBuiltin_Stage, proto);
    pgc->pGlobal->SetMemberRaw(&sc, pgc->GetBuiltin(GASBuiltin_Stage), GASValue(ctor));
    return ctor;
}

// FUNCTION: 0x009BDEF0 GASPrototype<GASStageObject,GASEnvironment>::GASPrototype
