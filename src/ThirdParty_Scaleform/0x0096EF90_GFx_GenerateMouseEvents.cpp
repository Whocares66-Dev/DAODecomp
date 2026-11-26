// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxButton.h"

GPtr<GFxASCharacter> GFxMouseState::GetActiveEntity()
{
    return ActiveEntity;
}

// FUNCTION: 0x0096EF90
void GFx_GenerateMouseEvents(UInt mouseIndexArg, GFxMouseState* msArg)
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
                    activeEntityVar->OnButtonEvent(GFxEventId(GFxEventId::Event_DragOver,
                        GFxKey::VoidSymbol, 0, 0, (UInt8)mouseIndexArg,
                        activeEntityVar->IncrementRollOverCnt()));
                }
                msArg->MouseInsideEntityLast = true;
            }
        }
        else if (topmostEntityVar != activeEntityVar)
        {
            if (activeEntityVar)
            {
                activeEntityVar->OnButtonEvent(GFxEventId(GFxEventId::Event_DragOut,
                    GFxKey::VoidSymbol, 0, 0, (UInt8)mouseIndexArg,
                    activeEntityVar->DecrementRollOverCnt()));
            }
            msArg->MouseInsideEntityLast = false;
        }

        if ((!activeEntityVar || activeEntityVar->GetTrackAsMenu()) &&
            topmostEntityVar && topmostEntityVar != activeEntityVar &&
            topmostEntityVar->GetTrackAsMenu())
        {
            activeEntityVar = topmostEntityVar;
            activeEntityVar->OnButtonEvent(GFxEventId(GFxEventId::Event_DragOver,
                GFxKey::VoidSymbol, 0, 0, (UInt8)mouseIndexArg,
                activeEntityVar->IncrementRollOverCnt()));
            msArg->MouseInsideEntityLast = true;
        }

        if (!(msArg->CurButtonsState & 1) && activeEntityVar)
        {
            if (msArg->MouseInsideEntityLast)
            {
                activeEntityVar->OnButtonEvent(GFxEventId(GFxEventId::Event_Release,
                    GFxKey::VoidSymbol, 0, 0, (UInt8)mouseIndexArg));
            }
            else
            {
                if (!activeEntityVar->GetTrackAsMenu())
                {
                    activeEntityVar->OnButtonEvent(GFxEventId(GFxEventId::Event_ReleaseOutside,
                        GFxKey::VoidSymbol, 0, 0, (UInt8)mouseIndexArg));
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
                activeEntityVar->OnButtonEvent(GFxEventId(GFxEventId::Event_RollOut,
                    GFxKey::VoidSymbol, 0, 0, (UInt8)mouseIndexArg,
                    activeEntityVar->DecrementRollOverCnt()));
            }
            activeEntityVar = topmostEntityVar;
            if (activeEntityVar)
            {
                activeEntityVar->OnButtonEvent(GFxEventId(GFxEventId::Event_RollOver,
                    GFxKey::VoidSymbol, 0, 0, (UInt8)mouseIndexArg,
                    activeEntityVar->IncrementRollOverCnt()));
            }
            msArg->MouseInsideEntityLast = true;
        }

        if (msArg->CurButtonsState & 1)
        {
            if (activeEntityVar)
            {
                activeEntityVar->OnButtonEvent(GFxEventId(GFxEventId::Event_Press,
                    GFxKey::VoidSymbol, 0, 0, (UInt8)mouseIndexArg));
            }
            msArg->MouseInsideEntityLast = true;
        }
    }

    msArg->SetActiveEntity(activeEntityVar);
}
