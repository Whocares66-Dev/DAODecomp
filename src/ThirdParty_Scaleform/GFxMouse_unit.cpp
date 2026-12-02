// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GRefCount.h"

class GFxASCharacter;
template <> GWeakPtr<GFxASCharacter>::operator GPtr<GFxASCharacter>();

#include "gfx/GFxMouse.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxPoint.h"
#include "GFxUserEventHandler.h"

// The exe calls the twips conversion of a Double out of line (x * 20.0).
// FUNCTION: 0x00920140
template <> inline __declspec(noinline) Double PixelsToTwips<Double>(Double x)
{
    return Double((x)*Double(20.));
}

// FUNCTION: 0x0092B7C0
template <> GWeakPtr<GFxASCharacter>::operator GPtr<GFxASCharacter>()
{
    CheckProxy();
    GPtr<GFxASCharacter> retained(pObject);
    return GPtr<GFxASCharacter>(retained);
}

GPtr<GFxASCharacter> GFxMouseState::GetActiveEntity()
{
    return ActiveEntity;
}

// FUNCTION: 0x0096EF90
void GFx_GenerateMouseEvents(UInt mouseIndexArg, GFxMouseState *msArg)
{
    GPtr<GFxASCharacter> activeEntityVar = msArg->GetActiveEntity();
    GPtr<GFxASCharacter> topmostEntityVar = msArg->TopmostEntity.operator GPtr<GFxASCharacter>();

    if (msArg->PrevButtonsState & 1)
    {
        if (!msArg->MouseInsideEntityLast)
        {
            if (topmostEntityVar == activeEntityVar)
            {
                if (activeEntityVar)
                {
                    activeEntityVar->OnButtonEvent(GFxEventId(GFxEventId::Event_DragOver, GFxKey::VoidSymbol, 0, 0,
                                                              (UInt8)mouseIndexArg,
                                                              activeEntityVar->IncrementRollOverCnt()));
                }
                msArg->MouseInsideEntityLast = true;
            }
        }
        else if (topmostEntityVar != activeEntityVar)
        {
            if (activeEntityVar)
            {
                activeEntityVar->OnButtonEvent(GFxEventId(GFxEventId::Event_DragOut, GFxKey::VoidSymbol, 0, 0,
                                                          (UInt8)mouseIndexArg,
                                                          activeEntityVar->DecrementRollOverCnt()));
            }
            msArg->MouseInsideEntityLast = false;
        }

        if ((!activeEntityVar || activeEntityVar->GetTrackAsMenu()) && topmostEntityVar &&
            topmostEntityVar != activeEntityVar && topmostEntityVar->GetTrackAsMenu())
        {
            activeEntityVar = topmostEntityVar;
            activeEntityVar->OnButtonEvent(GFxEventId(GFxEventId::Event_DragOver, GFxKey::VoidSymbol, 0, 0,
                                                      (UInt8)mouseIndexArg, activeEntityVar->IncrementRollOverCnt()));
            msArg->MouseInsideEntityLast = true;
        }

        if (!(msArg->CurButtonsState & 1) && activeEntityVar)
        {
            if (msArg->MouseInsideEntityLast)
            {
                activeEntityVar->OnButtonEvent(
                    GFxEventId(GFxEventId::Event_Release, GFxKey::VoidSymbol, 0, 0, (UInt8)mouseIndexArg));
            }
            else
            {
                if (!activeEntityVar->GetTrackAsMenu())
                {
                    activeEntityVar->OnButtonEvent(
                        GFxEventId(GFxEventId::Event_ReleaseOutside, GFxKey::VoidSymbol, 0, 0, (UInt8)mouseIndexArg));
                }
                activeEntityVar = NULL;
            }
        }
    }

    if (!(msArg->PrevButtonsState & 1))
    {
        if (topmostEntityVar != activeEntityVar)
        {
            if (activeEntityVar)
            {
                activeEntityVar->OnButtonEvent(GFxEventId(GFxEventId::Event_RollOut, GFxKey::VoidSymbol, 0, 0,
                                                          (UInt8)mouseIndexArg,
                                                          activeEntityVar->DecrementRollOverCnt()));
            }
            activeEntityVar = topmostEntityVar;
            if (activeEntityVar)
            {
                activeEntityVar->OnButtonEvent(GFxEventId(GFxEventId::Event_RollOver, GFxKey::VoidSymbol, 0, 0,
                                                          (UInt8)mouseIndexArg,
                                                          activeEntityVar->IncrementRollOverCnt()));
            }
            msArg->MouseInsideEntityLast = true;
        }

        if (msArg->CurButtonsState & 1)
        {
            if (activeEntityVar)
            {
                activeEntityVar->OnButtonEvent(
                    GFxEventId(GFxEventId::Event_Press, GFxKey::VoidSymbol, 0, 0, (UInt8)mouseIndexArg));
            }
            msArg->MouseInsideEntityLast = true;
        }
    }

    msArg->ActiveEntity = activeEntityVar.GetPtr();
}

// Sends the cursor shape for one mouse to the movie's user event handler.
// FUNCTION: 0x009BF6E0
bool GASMouseCtorFunction::SetCursorType(GFxMovieRoot *proot, UInt mouseIndex, UInt cursorType)
{
    if (proot->pUserEventHandler)
    {
        proot->pUserEventHandler->HandleEvent(
            proot, GFxMouseCursorEvent(GFxMouseCursorEvent::CursorShapeType(cursorType), mouseIndex));
        return true;
    }
    return false;
}

// FUNCTION: 0x009BF730 GASMouseCtorFunction::SetCursorType
void GASMouseCtorFunction::SetCursorType(const GASFnCall &fn)
{
    fn.Result->SetUndefined();
    GFxMovieRoot *root = fn.Env->GetMovieRoot();
    unsigned cursorType = 0;
    if (fn.NArgs > 0)
        cursorType = static_cast<unsigned>(fn.Arg(0).ToNumber(fn.Env));
    unsigned mouseIndex = 0;
    if (fn.NArgs >= 2)
        mouseIndex = static_cast<unsigned>(fn.Arg(1).ToNumber(fn.Env));
    if (!SetCursorType(root, mouseIndex, cursorType))
        fn.Env->LogScriptWarning("Warning: no user event handler interface is "
                                 "installed; Mouse.setCursorType failed.\n");
}

// Mouse.getTopMostEntity([testAll [, mouseIndex]]) or ([mouseIndex]) or (x, y
// [, testAll]).
// FUNCTION: 0x009BF800
void GASMouseCtorFunction::GetTopMostEntity(const GASFnCall &fn)
{
    fn.Result->SetUndefined();
    GFxMovieRoot *proot = fn.Env->GetMovieRoot();
    UInt mouseIndex = 0;
    bool testAll = true;
    bool useMouse = true;
    if (fn.NArgs >= 1)
    {
        if (fn.Arg(0).GetType() == GASValue::BOOLEAN)
        {
            testAll = fn.Arg(0).ToBool(fn.Env);
            if (fn.NArgs >= 2)
                mouseIndex = (UInt)fn.Arg(1).ToNumber(fn.Env);
        }
        else if (fn.NArgs == 1)
        {
            mouseIndex = (UInt)fn.Arg(0).ToNumber(fn.Env);
        }
        else if (fn.NArgs >= 2)
        {
            if (fn.NArgs >= 3)
                testAll = fn.Arg(2).ToBool(fn.Env);
            useMouse = false;
        }
    }
    GPointF mousePos;
    if (useMouse)
    {
        if (mouseIndex >= proot->GetMouseCursorCount())
            return;
        const GFxMouseState *pms = proot->GetMouseState(mouseIndex);
        mousePos = pms->GetLastPosition();
    }
    else
    {
        Float x = (Float)PixelsToTwips(fn.Arg(0).ToNumber(fn.Env));
        Float y = (Float)PixelsToTwips(fn.Arg(1).ToNumber(fn.Env));
        GFxSprite *pmainMovie = proot->pLevel0Movie;
        if (!pmainMovie)
            return;
        GRenderer::Matrix m = pmainMovie->GetWorldMatrix();
        m.Transform(&mousePos, GPointF(x, y));
    }
    GFxASCharacter *ptopCh = proot->GetTopMostEntity(mousePos, testAll);
    if (ptopCh)
        fn.Result->SetAsCharacter(ptopCh);
}

// FUNCTION: 0x009BFA00 GASMouseCtorFunction::GetPosition
void GASMouseCtorFunction::GetPosition(const GASFnCall &fn)
{
    fn.Result->SetUndefined();
    GFxMovieRoot *proot = fn.Env->GetMovieRoot();
    UInt mouseIndex = 0;
    if (fn.NArgs > 0)
        mouseIndex = (UInt)fn.Arg(0).ToNumber(fn.Env);
    if (mouseIndex < proot->GetMouseCursorCount())
    {
        const GFxMouseState *pms = proot->GetMouseState(mouseIndex);
        GPointF mousePos = pms->GetLastPosition();
        GPtr<GASPointObject> pptObj = *new GASPointObject(fn.Env);
        GASPoint pt(TwipsToPixels(floor(mousePos.x + 0.5)), TwipsToPixels(floor(mousePos.y + 0.5)));
        pptObj->SetProperties(fn.Env, pt);
        fn.Result->SetAsObject(pptObj.GetPtr());
    }
}

// FUNCTION: 0x009BFD20
bool GASMouseCtorFunction::HasOverriddenSetCursorType() const
{
    return SetCursorTypeFunc != GASValue(SetCursorType).ToFunction(0);
}

// FUNCTION: 0x009BFD70
bool GASMouseCtorFunction::SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val,
                                     const GASPropFlags &flags)
{
    if (name == penv->GetBuiltin(GASBuiltin_setCursorType) && penv->CheckExtensions())
    {
        SetCursorTypeFunc = val.ToFunction(penv);
        penv->GetMovieRoot()->unk9CC = HasOverriddenSetCursorType();
    }
    return GASObject::SetMember(penv, name, val, flags);
}
