#include "CCObject.h"

// FUNCTION: 0x00695640
bool CCObject::CanGlow()
{
    if (shownInRoom != 0) {
        if ((unsigned char)IsActive() && interactive != 0) {
            return true;
        }
    }
    return false;
}