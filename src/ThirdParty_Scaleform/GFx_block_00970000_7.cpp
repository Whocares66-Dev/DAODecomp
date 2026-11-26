// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxButtonCharacter.h"
#include "gfx/GFxButton.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxFontCacheManager.h"

// From src/ThirdParty_Scaleform/0x00971A90_GFxButtonCharacter_OnButtonEvent.cpp
// FUNCTION: 0x00971A90
bool GFxButtonCharacter::OnButtonEvent(const GFxEventId& event)
{
    if (!GetEnabled())
        return false;

    GFxButtonRecord::MouseState prevState = MouseState;
    bool handled = false;
    if (event.RollOverCnt == 0)
    {
        switch (event.Id)
        {
        case GFxEventId::Event_RollOver:
        case GFxEventId::Event_Release:
            MouseState = GFxButtonRecord::MOUSE_OVER;
            break;
        case GFxEventId::Event_Press:
        case GFxEventId::Event_DragOver:
            MouseState = GFxButtonRecord::Event_MouseDown;
            break;
        case GFxEventId::Event_RollOut:
        case GFxEventId::Event_ReleaseOutside:
            MouseState = GFxButtonRecord::Event_MouseUp;
            break;
        case GFxEventId::Event_DragOut:
            if (GetTrackAsMenu())
                MouseState = GFxButtonRecord::Event_MouseUp;
            else
                MouseState = GFxButtonRecord::MOUSE_OVER;
            break;
        default:
            break;
        }

        int c = 0;
        int keyCode = 0;
        if (event.Id == GFxEventId::Event_RollOver)       c = GFxButtonAction::IDLE_TO_OVER_UP;
        else if (event.Id == GFxEventId::Event_RollOut)   c = GFxButtonAction::OVER_UP_TO_IDLE;
        else if (event.Id == GFxEventId::Event_Press)     c = GFxButtonAction::OVER_UP_TO_OVER_DOWN;
        else if (event.Id == GFxEventId::Event_Release)   c = GFxButtonAction::OVER_DOWN_TO_OVER_UP;
        else if (event.Id == GFxEventId::Event_DragOut)   c = GFxButtonAction::OVER_DOWN_TO_OUT_DOWN;
        else if (event.Id == GFxEventId::Event_DragOver)  c = GFxButtonAction::OUT_DOWN_TO_OVER_DOWN;
        else if (event.Id == GFxEventId::Event_ReleaseOutside) c = GFxButtonAction::OUT_DOWN_TO_IDLE;
        else if (event.Id == GFxEventId::Event_KeyPress)  keyCode = event.ConvertToButtonKeyCode();

        SwitchState(prevState);

        GFxSprite* parent = pParent ? pParent->ToSprite() : 0;
        if (parent)
        {
            for (UInt i = 0; i < pDef->ButtonActions.size(); i++)
            {
                if ((pDef->ButtonActions[i].Conditions & c & 0xFFFF01FF) ||
                    (keyCode > 0 && ((pDef->ButtonActions[i].Conditions >> 9) & 0x7F) == keyCode))
                {
                    GASStringContext* psc = parent->GetASEnvironment()->GetSC();
                    UPInt n = pDef->ButtonActions[i].Actions.size();
                    for (UPInt j = 0; j < n; j++)
                    {
                        if (!pDef->ButtonActions[i].Actions[j]->IsNull())
                        {
                            GPtr<GASActionBuffer> pbuff = *new GASActionBuffer(psc, pDef->ButtonActions[i].Actions[j]);
                            parent->AddActionBuffer(pbuff);
                        }
                    }
                    if (n > 0)
                        handled = true;
                }
            }
        }
    }

    GASEnvironment* penv = GetASEnvironment();
    if (penv)
    {
        GASStringContext* psc = penv->GetSC();
        GASString funcName = event.GetFunctionName(psc);
        if (funcName.GetSize() > 0)
        {
            GASValue method;
            if (GetMemberRaw(psc, funcName, &method))
            {
                handled = true;
                GFxMovieRoot::ActionEntry* pe = GetMovieRoot()->InsertEmptyAction();
                if (pe)
                    pe->SetAction(this, event);
            }
        }
    }
    return handled;
}

// From src/ThirdParty_Scaleform/0x00972C50_FUN_00972C50.cpp
// FUNCTION: 0x00972C50 std::ghash_set::remove_alt
template void GTL::ghash_set<GFxFontResource*, GFxFontHashOp>::remove_alt<GFxFontResource*>(GFxFontResource* const&);

// From src/ThirdParty_Scaleform/0x00972D00_FUN_00972D00.cpp
// FUNCTION: 0x00972D00 std::ghash_set::add
template void GTL::ghash_set<GFxFontResource*, GFxFontHashOp>::add<GFxFontResource*>(GFxFontResource* const&, size_t);

// From src/ThirdParty_Scaleform/0x00973510_FUN_00973510.cpp
// FUNCTION: 0x00973510 std::ghash_set::set_raw_capacity
template void GTL::ghash_set<GFxFontResource*, GFxFontHashOp>::set_raw_capacity(size_t);

// From src/ThirdParty_Scaleform/0x00973AA0_FUN_00973AA0.cpp
// FUNCTION: 0x00973AA0 std::ghash_set::add
template void GTL::ghash<GFxBatchPackageData::BatchInfoKey, GFxBatchPackageData::BatchInfo,
GFxBatchPackageData::BatchInfoKey>::container::add<GTL::ghash_node<GFxBatchPackageData::BatchInfoKey,
GFxBatchPackageData::BatchInfo, GFxBatchPackageData::BatchInfoKey> >(const
GTL::ghash_node<GFxBatchPackageData::BatchInfoKey, GFxBatchPackageData::BatchInfo, GFxBatchPackageData::BatchInfoKey>&,
size_t);
