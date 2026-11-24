#include "CCSoundObject.h"

// FUNCTION: 0x007C2190
void CCSoundObject::SetActive(bool active)
{
    if (active != this->active) {
        this->active = active;
        if (active) {
            Play();
            return;
        }
        Stop();
    }
}
