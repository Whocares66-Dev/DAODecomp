// The original translation unit of the object 0x005C81D0..0x005C8210 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "IAreaLayout.h"
#include "IRoomLayout.h"

// From src/World/0x005C81D0_IAreaLayout_UnloadRooms.cpp
// FUNCTION: 0x005C81D0
void IAreaLayout::UnloadRooms()
{
    int index = 0;
    int count = (int)GetRoomCount();
    if (count > 0)
    {
        do
        {
            IRoomLayout *room = GetRoomAtIndex(index);
            if (room != 0)
                room->Unload(this, 1);
            index = index + 1;
            count = (int)GetRoomCount();
        } while (index < count);
    }
}
