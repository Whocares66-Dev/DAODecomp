#include "CCWayPoint.h"

// FUNCTION: 0x007C3A30
CCWayPoint::CCWayPoint(unsigned int objectId)
    : CCObject(0xd, objectId), mapNote(LocString()), icon(ECBase::ECString())
{
    visible = 0;
    hasMapNote = 0;
    mapNoteEnabled = 0;
    mapNoteType = 0;
    AddNamedMember(L"MapNote", &mapNote);
    AddNamedMember(L"Icon", &icon);
}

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
