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
