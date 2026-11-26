#include "PartLookAtController.h"

extern double g_secondsPerAnimationFrame;


// From src/Animation/0x0069FC90_PartLookAtController_PartLookAtController.cpp
// FUNCTION: 0x0069FC90
PartLookAtController::~PartLookAtController() {}

// From src/Animation/0x007F53C0_PartLookAtController_NormalizedToClipTime.cpp
// FUNCTION: 0x007F53C0
float PartLookAtController::NormalizedToClipTime(float u)
{
    return sweepLength * u + g_secondsPerAnimationFrame;
}
