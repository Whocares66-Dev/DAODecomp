#include <windows.h>

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    void* unk0;
    T* first;
    T* last;
    void* unk12;
    vector(unsigned int n);
    ~vector() { _Tidy(); }
    void _Tidy() throw();
    bool empty();
    unsigned int size();
    void push_back(const T& value);
    __forceinline unsigned count() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& operator[](unsigned i) { if (!(i < count())) _invalid_parameter_noinfo(); return first[i]; }
};
}

template<class T> struct StackReference { const T& value; };
namespace Core {
template<class T> bool __fastcall VectorContains(const std::vector<T>& values, StackReference<T> key);
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    __forceinline ECDynArray(unsigned n) : std::vector<T>(n) {}
    static T s_default;
    __forceinline T& operator[](unsigned i) { if (i < this->count()) return std::vector<T>::operator[](i); return s_default; }
};
}

class Room {
public:
    virtual void vf00();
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
    virtual bool vf54(unsigned int id);
    unsigned int pad4[4];
    unsigned int id;          // +0x14
    char pad18[0xd0 - 0x18];
    ECBase::ECDynArray<unsigned int> doors;  // +0xd0
};

class CCPlaceable {
public:
    bool DoorBlocks();
};

class CCArea {
public:
    char pad0[0x470];
    ECBase::ECDynArray<unsigned int> visitedRoomIds;  // +0x470
    void* GetRoomById(int id);
    void GetDoorsBetweenRooms(unsigned int roomA, unsigned int roomB, void* outDoors);
    bool WalkRoomsForSight(Room* room, Room* originRoom, unsigned int targetRoomId);
};

// FUNCTION: 0x00686A70
bool CCArea::WalkRoomsForSight(Room* roomp, Room* originRoom, unsigned int targetRoomId)
{
    Room* room = (Room*)roomp;
    { unsigned int local = room->id; visitedRoomIds.push_back(local); }
    if (originRoom != room) {
        unsigned int id = room->id;
        if (!((Room*)originRoom)->vf54(id)) {
            return false;
        }
    }
    ECBase::ECDynArray<unsigned int>* rooms = &room->doors;
    for (unsigned k = 0; k < rooms->size(); ++k) {
            unsigned int doorRoom = (*rooms)[k];
            unsigned int probe = doorRoom;
            StackReference<unsigned int> key = { probe };
            if (!Core::VectorContains<unsigned int>(visitedRoomIds, key)) {
                ECBase::ECDynArray<CCPlaceable*> doors(0);
                unsigned roomId = roomp->id;
                GetDoorsBetweenRooms(roomId, doorRoom, &doors);
                bool empty = doors.empty();
                bool open = false;
                for (unsigned int j = 0; j < (doors.first == 0 ? 0 : (unsigned int)(doors.last - doors.first)); ++j) {
                    if (!doors[j]->DoorBlocks()) {
                        open = true;
                        break;
                    }
                }
                if (open || empty) {
                    if (doorRoom == targetRoomId) {
                        return true;
                    }
                    Room* next = (Room*)GetRoomById(doorRoom);
                    if (next != 0) {
                        if (WalkRoomsForSight(next, originRoom, targetRoomId)) {
                            return true;
                        }
                    }
                }

            }
    }
    return false;
}
