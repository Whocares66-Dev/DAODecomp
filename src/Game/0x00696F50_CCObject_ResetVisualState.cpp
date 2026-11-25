// Candidate for 0x00696F50 CCObject::ResetVisualState.

class AnimBase {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void RemoveFromScene();
};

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
