// Candidate for 0x006C9E60 LookAt::Disable.

#include "LookAt.h"

// FUNCTION: 0x006C9E60
void LookAt::Disable()
{
    if (state != 0) {
        state = 2;
        dirty = 1;
    }
}
