// Candidate for 0x0069F1E0 CCObject::SetPlotDestination.

#include "CCObject.h"

// FUNCTION: 0x0069F1E0
void CCObject::SetPlotDestination(bool value)
{
    if (isPlotDestination != value) {
        isPlotDestination = value;
        UpdatePlotMarker();
    }
}
