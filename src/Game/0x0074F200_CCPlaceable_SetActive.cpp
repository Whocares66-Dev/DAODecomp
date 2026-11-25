#include "CCObject.h"
#include "CCPlaceable.h"

// keeps its own CCPlaceable: C2352 'CCObject::SetActive' : illegal call of non-static member function

// FUNCTION: 0x0074F200
void CCPlaceable::SetActive(unsigned char active)
{
    CCObject::SetActive(active);
    if (active) {
        ApplyWalkPatch(state, false);
        return;
    }
    ApplyWalkPatch(state, true);
}
