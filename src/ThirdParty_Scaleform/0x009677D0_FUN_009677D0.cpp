// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxSprite.h"
#include "gfx/GFxRectangle.h"

// FUNCTION: 0x009677D0
bool GFxSprite::GetStandardMember(StandardMember memberArg, GASValue* valArg, bool opcodeFlagArg) const
{
    if (GFxASCharacter::GetStandardMember(memberArg, valArg, opcodeFlagArg))
        return true;

    switch (memberArg)
    {
        case M_currentframe:
            valArg->SetInt(CurrentFrame + 1);
            return true;

        case M_totalframes:
            valArg->SetInt(pDef->GetFrameCount());
            return true;

        case M_framesloaded:
            valArg->SetInt(GetLoadingFrame());
            return true;

        case M_lockroot:
            valArg->SetBool(IsLockRoot());
            return true;

        case M_focusEnabled:
        {
            if (FocusEnabled.IsDefined())
                valArg->SetBool(FocusEnabled.IsTrue());
            else
                valArg->SetUndefined();
            return 1;
        }

        case M_tabChildren:
        {
            if (TabChildren.IsDefined())
                valArg->SetBool(TabChildren.IsTrue());
            else
                valArg->SetUndefined();
            return 1;
        }

        case M_hitArea:
            if (pHitArea)
            {
                valArg->SetAsCharacterHandle(pHitArea);
                return true;
            }
            valArg->SetUndefined();
            break;

        case M_scale9Grid:
            if (GetASEnvironment()->GetVersion() >= 8)
            {
                if (pScale9Grid)
                {
                    GASEnvironment* envVar = const_cast<GASEnvironment*>(GetASEnvironment());
                    GPtr<GASRectangleObject> rectObjVar = *new GASRectangleObject(envVar);
                    GASRect grVar(TwipsToPixels(pScale9Grid->x),
                        TwipsToPixels(pScale9Grid->y),
                        TwipsToPixels(pScale9Grid->x + pScale9Grid->w),
                        TwipsToPixels(pScale9Grid->y + pScale9Grid->h));
                    rectObjVar->SetProperties(envVar, grVar);
                    valArg->SetAsObject(rectObjVar);
                }
                else
                {
                    valArg->SetUndefined();
                }
                return true;
            }
            break;

        case M_hitTestDisable:
            if (GetASEnvironment()->CheckExtensions())
            {
                valArg->SetBool(IsHitTestDisableFlagSet());
                return 1;
            }
            break;

        default:
            break;
    }
    return false;
}
