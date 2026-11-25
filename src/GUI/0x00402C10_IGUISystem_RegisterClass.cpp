#include "IGUISystem.h"
// FUNCTION: 0x00402C10
int IGUISystem::RegisterClass()
{
    int* p = (int*)StaticClassIdPtr();
    if (*p == -1) {
        return SmartData::SmartObject::RegisterClass();
    }
    return (int)p;
}
