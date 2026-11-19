namespace std {
template<class T>
struct vector {
    bool empty();
};
}

struct Visitor {
    virtual ~Visitor() {}
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual bool vf54(unsigned int roomId);
};

struct Room {
    char pad0[0xD0];
    std::vector<void*> roomList;
};

struct VisitedIds {
    void FUN_005198D0(int clear);
};

class CCArea {
public:
    bool RoomsConnectedForSight(Visitor* visitor, unsigned int roomId);
    Room* GetRoomById(unsigned int id);
    bool WalkRoomsForSight(void* room, void* originRoom, unsigned int targetRoomId);

    char pad0[0x470];
    VisitedIds visitedRoomIds;
};

// FUNCTION: 0x00687EC0
bool CCArea::RoomsConnectedForSight(Visitor* visitor, unsigned int roomId)
{
    Room* room = GetRoomById(roomId);
    if (room != 0) {
        if (room->roomList.empty()) {
            if (visitor->vf54(roomId)) {
                return true;
            }
        }
    }
    visitedRoomIds.FUN_005198D0(0);
    return WalkRoomsForSight(visitor, visitor, roomId);
}
