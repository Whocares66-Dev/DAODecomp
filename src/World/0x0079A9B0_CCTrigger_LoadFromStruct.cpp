#include "CCTriggerTrap.h"
// 0x0079A9B0: the trap's slot 34 (the area transition's is the same body, folded): the base load when there is a struct.

// FUNCTION: 0x0079A9B0
int CCTriggerTrap::LoadFromStruct(void* saveStruct)
{
    if (*(int*)saveStruct != 0) {
        CCTrigger::LoadFromStruct(saveStruct);
        return 1;
    }
    return 0;
}
