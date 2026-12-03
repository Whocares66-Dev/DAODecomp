// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxMouse.h"
#include "gfx/GFxAction.h"

// Updates the mouse cursor through the movie's script or platform fallback.
// From src/ThirdParty_Scaleform/0x00956C00_FUN_00956C00.cpp
// FUNCTION: 0x00956C00
void GFxMovieRoot::ChangeMouseCursorType(UInt mouseIndex, UInt newCursorType)
{
    GASEnvironment *penv = pLevel0Movie->GetASEnvironment();
    if (MouseCursorTypeOverridden && penv->CheckExtensions())
    {
        GASValue mouseObjVal;
        if (penv->GetGC()->pGlobal->GetMemberRaw(penv->GetSC(), penv->GetBuiltin(GASBuiltin_Mouse), &mouseObjVal))
        {
            GASObject *pmouseObj = mouseObjVal.ToObject(penv);
            if (pmouseObj)
            {
                GASValue methodVal;
                if (pmouseObj->GetMember(penv, penv->GetBuiltin(GASBuiltin_setCursorType), &methodVal))
                {
                    GASFunctionRef method = methodVal.ToFunction(penv);
                    if (!method.IsNull())
                    {
                        GASValue result;
                        penv->Push(Double(mouseIndex));
                        penv->Push(Double(newCursorType));
                        method.Invoke(GASFnCall(&result, mouseObjVal, penv, 2, penv->GetTopIndex()));
                        penv->Drop2();
                    }
                }
            }
        }
    }
    else if (newCursorType != MouseState[mouseIndex].CursorType)
    {
        GASMouseCtorFunction::SetCursorType(this, mouseIndex, newCursorType);
    }
    MouseState[mouseIndex].CursorType = newCursorType;
}

// Removes one or all entries and stops their associated objects.
// From src/ThirdParty_Scaleform/0x00957E90_FUN_00957E90.cpp
// FUNCTION: 0x00957E90
bool GFxMovieRoot::ReleaseLevelMovie(SInt level)
{
    if (level == 0)
    {
        CurrentDragState.pCharacter = 0;
        ShutdownTimers();
        while (MovieLevels.size() != 0)
        {
            GFxSprite *psprite = MovieLevels[MovieLevels.size() - 1].pSprite;
            psprite->OnEventUnload();
            DoActions();
            psprite->ClearDisplayList();
            MovieLevels.remove(MovieLevels.size() - 1);
        }
        pLevel0Movie = 0;
        FrameTime = 0.0833333358168602f;
        LevelClipsChanged = true;
        return true;
    }

    for (UPInt i = 0; i < MovieLevels.size(); ++i)
    {
        if (MovieLevels[i].Level == level)
        {
            GPtr<GFxSprite> psprite = MovieLevels[i].pSprite;
            psprite->OnEventUnload();
            DoActions();
            psprite->ClearDisplayList();
            MovieLevels.remove(i);
            LevelClipsChanged = true;
            return true;
        }
    }
    return false;
}
