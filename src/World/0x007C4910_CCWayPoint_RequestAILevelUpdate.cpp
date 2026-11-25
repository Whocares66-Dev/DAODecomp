#include "CCWayPoint.h"

// FUNCTION: 0x007C4910
void CCWayPoint::RequestAILevelUpdate(bool current)
{
    CCObject::RequestAILevelUpdate(current);
    UpdateMapNoteList();
}
