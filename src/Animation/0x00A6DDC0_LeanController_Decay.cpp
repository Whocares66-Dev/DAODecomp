#include "LeanController.h"

// FUNCTION: 0x00A6DDC0
float LeanController::Decay(unsigned int dtMs)
{
    if (lean == 0.0f) {
        goto done;
    }
    if (decayStep == 0.0f) {
        decayStep = (float)dtMs / 1000.0;
    }
    else {
        decayStep = ((float)dtMs * 0.05000000074505806 < decayStep * 1.5) ? (float)dtMs * 0.05000000074505806 : decayStep * 1.5;
    }
    if (lean < 0.0f) {
        lean = (0.0f < decayStep + lean) ? 0.0f : decayStep + lean;
    } else if (lean > 0.0f) {
        lean = (lean - decayStep < 0.0f) ? 0.0f : lean - decayStep;
    }
done:
    return lean;
}
