#include "CCWayPoint.h"

// From src/World/0x007C4910_CCWayPoint_RequestAILevelUpdate.cpp
// FUNCTION: 0x007C4910
void CCWayPoint::RequestAILevelUpdate(bool current)
{
    CCObject::RequestAILevelUpdate(current);
    UpdateMapNoteList();
}

// From src/World/0x007C4930_CCWayPoint_ForScript_SetMapPinState.cpp
// FUNCTION: 0x007C4930
void CCWayPoint::ForScript_SetMapPinState(int enabled)
{
    mapNoteEnabled = enabled;
    UpdateMapNoteList();
}
