// Candidate for 0x00696F50 CCObject::ResetVisualState.

#include "AnimBase.h"


#include "CCObject.h"

// FUNCTION: 0x00696F50
void CCObject::ResetVisualState()
{
    if (field164 == 0) {
        RemoveVisualEffects();
        if (animBase != 0) {
            animBase->RemoveFromScene();
        }
        UpdateRoom();
    }
}
