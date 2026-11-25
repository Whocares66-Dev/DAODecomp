#include "CCArea.h"

// FUNCTION: 0x0067B3D0
int CCArea::GetRoomIdAt(void* point)
{
    // RoomAt returns the room (0x0067B3DE reads its id at +0x14); CCArea.h declares it as int
    int room = RoomAt(point);
    if (room != 0) {
        return *(int*)(room + 0x14);
    }
    return -1;
}
