#include "CCObject.h"

// FUNCTION: 0x00698490
int CCObject::IsEventEnabled(unsigned int key)
{
    return disabledEvents.count(*(int*)&key) == 0;
}
