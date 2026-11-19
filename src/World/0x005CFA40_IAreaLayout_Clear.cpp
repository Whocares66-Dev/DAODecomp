namespace Core {
class PointerArray {
public:
    void* items;
    void DeleteAll();
};
}

namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

class IAreaLayout {
public:
    virtual ~IAreaLayout();
    virtual unsigned int GetRoomCount();
    virtual void RoomAt();
    virtual void* GetRoomAtIndex(int index);
    virtual void* GetRoomById(int id);
    virtual void* GetLayoutChunk();
    virtual bool Load(void* name, int arg2);
    virtual void Clear();
    void UnloadRooms();
    int CountPendingRooms();

    char pad0[0x7c];
    std::wstring* arr80;
    char pad1[0x424 - 0x84];
    Core::PointerArray rooms;
    unsigned int roomCount;
    char pad2[0x4a0 - 0x42c];
    void* p4a0;
    int p4a4;
};

// FUNCTION: 0x005CFA40
void IAreaLayout::Clear()
{
    if (this->roomCount > 0) {
        this->rooms.DeleteAll();
    }
    if (this->arr80 != 0) {
        delete[] this->arr80;
        this->arr80 = 0;
    }
    if (this->p4a0 != 0) {
        operator delete(this->p4a0);
        this->p4a0 = 0;
        this->p4a4 = 0;
    }
}
