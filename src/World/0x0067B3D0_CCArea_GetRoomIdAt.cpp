class CCRoom;

class CCArea {
public:
    CCRoom* RoomAt(void* point);
    int GetRoomIdAt(void* point);
};

// FUNCTION: 0x0067B3D0
int CCArea::GetRoomIdAt(void* point)
{
    CCRoom* room = RoomAt(point);
    if (room != 0) {
        return *(int*)((char*)room + 0x14);
    }
    return -1;
}
