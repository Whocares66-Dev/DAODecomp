#include "RoomMask.h"  // verified class header (tools/adopt.py)
class CRoom {
public:
    virtual ~CRoom() {}
    bool SeesRoom(CRoom* otherRoom);
    int pad0[0x278 / 4 - 1];   // +0x04 .. +0x277 (vftable pointer at +0 is implicit)
    RoomMask mask;             // +0x278
};

// FUNCTION: 0x00A285D0
bool CRoom::SeesRoom(CRoom* otherRoom)
{
    if (otherRoom != 0)
        return mask.IntersectsRoomMask(&otherRoom->mask);
    return false;
}
