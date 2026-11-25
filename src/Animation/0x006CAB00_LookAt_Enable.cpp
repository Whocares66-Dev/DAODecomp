// Candidate for 0x006CAB00 LookAt::Enable.

#include "LookAt.h"

// FUNCTION: 0x006CAB00
void LookAt::Enable()
{
    if (state != 1) {
        state = 1;
        dirty = 1;
        Apply(0.0f, false);
        eyesController.speed = -1.0f;
        headController.speed = -1.0f;
        bodyController.speed = -1.0f;
    }
}
