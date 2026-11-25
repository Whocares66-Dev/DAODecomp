#include "CCPlaceable.h"

// keeps its own CCPlaceable: C3861 'SetVisibilityImmediate': identifier not found

// FUNCTION: 0x0074BD70
void CCPlaceable::SetIsBodyBag(int flag)
{
    if (flag != 0) {
        SetVisibilityTarget(0);
        SetVisibilityImmediate(0);
    } else {
        SetVisibilityTarget(1);
        SetVisibilityImmediate(1);
    }
    isBodyBag = flag;
}
