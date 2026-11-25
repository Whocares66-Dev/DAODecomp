// Candidate for 0x0069BA70 CCObject::SetObjectInteractive.

#include "CCObject.h"

// FUNCTION: 0x0069BA70
void CCObject::SetObjectInteractive(unsigned char value)
{
    interactive = value;
    if (ShouldShowInteractiveEffect()) {
        AddInteractiveEffect();
        return;
    }
    RemoveInteractiveEffect();
}
