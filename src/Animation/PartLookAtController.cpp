#include "PartLookAtController.h"
#include "LookAt.h"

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

// FUNCTION: 0x007F5BC0
PartLookAtController::PartLookAtController(void* partSettings, void* owner)
    : settings(partSettings), minSpeed(0.0f), maxSpeed(0.0f), speed(-1.0f),
      host(static_cast<AnimBase*>(owner)), hasClips(false), sweepLength(0.0f),
      rotation(0.0f, 0.0f, 0.0f, 1.0f)
{
    speedMultiplier = 1.0f;
    lastCentre = 0.0f;
    lastUp = 0.0f;
    lastDown = 0.0f;
    lastTime = 0.0f;
    const LookAt::PartConfig* config = static_cast<const LookAt::PartConfig*>(settings);
    minSpeed = config->minSpeed;
    maxSpeed = config->maxSpeed;
    speed = -1.0f;
    if (host) {
        StartClips();
    }
}
