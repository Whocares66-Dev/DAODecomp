// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMouse.h"
#include "gfx/GFxSprite.h"
#include "GFxUserEventHandler.h"

// The exe calls the twips conversion of a Double out of line (x * 20.0).
// FUNCTION: 0x00920140
template<> inline __declspec(noinline) Double PixelsToTwips<Double>(Double x) { return Double((x) * Double(20.)); }

// Sends the cursor shape for one mouse to the movie's user event handler.
// FUNCTION: 0x009BF6E0
bool GASMouseCtorFunction::SetCursorType(GFxMovieRoot* proot, UInt mouseIndex, UInt cursorType)
{
    if (proot->pUserEventHandler)
    {
        proot->pUserEventHandler->HandleEvent(proot, GFxMouseCursorEvent(GFxMouseCursorEvent::CursorShapeType(cursorType), mouseIndex));
        return true;
    }
    return false;
}

// Mouse.getTopMostEntity([testAll [, mouseIndex]]) or ([mouseIndex]) or (x, y [, testAll]).
// FUNCTION: 0x009BF800
void GASMouseCtorFunction::GetTopMostEntity(const GASFnCall& fn)
{
    fn.Result->SetUndefined();
    GFxMovieRoot* proot = fn.Env->GetMovieRoot();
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
        const GFxMouseState* pms = proot->GetMouseState(mouseIndex);
        mousePos = pms->GetLastPosition();
    }
    else
    {
        Float x = (Float)PixelsToTwips(fn.Arg(0).ToNumber(fn.Env));
        Float y = (Float)PixelsToTwips(fn.Arg(1).ToNumber(fn.Env));
        GFxSprite* pmainMovie = proot->pLevel0Movie;
        if (!pmainMovie)
            return;
        GRenderer::Matrix m = pmainMovie->GetWorldMatrix();
        m.Transform(&mousePos, GPointF(x, y));
    }
    GFxASCharacter* ptopCh = proot->GetTopMostEntity(mousePos, testAll);
    if (ptopCh)
        fn.Result->SetAsCharacter(ptopCh);
}
