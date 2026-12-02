#include "PortraitSettings.h"

// From src/GUI/0x007B2730_PortraitSettings_CopyFrom.cpp
// FUNCTION: 0x007B2730
void PortraitSettings::CopyFrom(void *source)
{
    PortraitSettings *src = (PortraitSettings *)source;
    lookUpDown = src->lookUpDown;
    turnLeftRight = src->turnLeftRight;
    cameraDistance = src->cameraDistance;
    moveLeftRight = src->moveLeftRight;
    moveUpDown = src->moveUpDown;
    portraitTint.Set(src->portraitTint.Get());
    expressionTime = src->expressionTime;
}
