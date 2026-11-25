#include "CCObject.h"
#include "CCCreature.h"
class CCParty;



// FUNCTION: 0x006A3E80
bool CCCreature::IsWithinCameraRange()
{
    if (!CCObject::IsWithinCameraRange()) {
        return false;
    }
    if (GetParty() == 0) {
        return false;
    }
    if (seenByParty != 0) {
        return true;
    }
    return false;
}
