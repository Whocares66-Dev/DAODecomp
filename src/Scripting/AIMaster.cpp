#include "AIMaster.h"
#include "CCObject.h"

// FUNCTION: 0x0064B480
int AIMaster::ForScript_SetAILevel(CCObject* object, unsigned int level)
{
    if (object->aiLevelLock == 0) {
        if (object->aiLevel == level) return 1;
        if (level == 0xffffffff) return ClearAILevel(object);
        if (level <= 4) return SetAILevel(object, level);
    }
    return 0;
}
