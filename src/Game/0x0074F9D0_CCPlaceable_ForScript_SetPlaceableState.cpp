#include "CCPlaceable.h"
#include "CCObject.h"
#include "CGameObject.h"
#include "ItemPossessor.h"
#include "PlaceableStateTable.h"  // verified class header (tools/adopt.py)

class CCArea;
class PlaceableStateTable;



class CCArea {
public:
    void VisitCreatures_NoOp();
    char pad0[0x608];
    unsigned char unk608;
};



// FUNCTION: 0x0074F9D0
void CCPlaceable::ForScript_SetPlaceableState(int param_1, int param_2)
{
    if (stateTable != 0 && (state != (unsigned short)param_1 || param_2 != 0)) {
        if (baseType == 1)
            doorMoving = 1;
        unsigned int animId = stateTable->GetTransitionAnimation(state, param_1);
        unsigned int animId_00 = stateTable->GetTransitionAnimation(param_1, 0xffff);
        if (param_2 == 0) {
            if (animId != 0) {
                Play(animId, 1.0f, -1.0f, 1);
                if (IsAnimationLooping(animId) == 0)
                    stateAnimationPlaying = 1;
                else if (stateAnimationPlaying != 0)
                    stateAnimationPlaying = 0;
            }
            if (animId_00 != 0)
                SetNextAnimation(animId_00);
        } else {
            if (animId_00 != 0)
                Play(animId_00, 1.0f, -2.0f, 1);
            if (health <= 0 && IsRemovedWhenDead())
                ForScript_DestroyObject(0);
        }
        if (roomId1 != -1 || roomId2 != -1) {
            CCArea* area = GetArea();
            if (area != 0)
                area->unk608 = 1;
        }
        unsigned short oldState = state;
        state = (unsigned short)((int)(unsigned short)param_1 < stateTable->stateCount ? param_1 : 0);
        ApplyWalkPatch(oldState, 1);
        CCArea* a2 = Area();
        if (a2 != 0) {
            UpdateDoorCollision(false);
            ApplyWalkPatch(state, 0);
            if (param_2 == 0)
                a2->VisitCreatures_NoOp();
        }
        unsigned short act0 = stateTable->GetAction(state, 0);
        unsigned short act1 = stateTable->GetAction(state, 1);
        if (act0 == 0 && act1 == 0)
            SetObjectInteractive(0);
        RefreshActionLabels(true);
    }
}
