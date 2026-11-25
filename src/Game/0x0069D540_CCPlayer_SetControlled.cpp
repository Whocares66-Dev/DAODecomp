// Candidate for 0x0069D540 CCPlayer::SetControlled.

#include "CCArea.h"
#include "CCCreature.h"
#include "CCPlayer.h"

// FUNCTION: 0x0069D540
void CCPlayer::SetControlled(void* creature)
{
    CCObject* cur = GetControlledCreature();
    if (creature == 0 || creature == (void*)cur) {
        return;
    }
    CCArea* oldArea = 0;
    CCArea* newArea = 0;
    if (cur != 0 && cur->vf18() != 0) {
        oldArea = cur->Area();
    }
    CCObject* c = (CCObject*)creature;
    controlledId = c->CGameObject_data.Get();
    if (c->vf18() != 0) {
        newArea = c->Area();
    }
    if (cur != 0 && cur->vf18() != 0) {
        cur->UpdateAILevel();
    }
    c->UpdateAILevel();
    if (oldArea != newArea) {
        if (newArea != 0) {
            newArea->SetCurrent(true);
        }
        if (oldArea != 0) {
            oldArea->SetCurrent(false);
        }
    }
}
