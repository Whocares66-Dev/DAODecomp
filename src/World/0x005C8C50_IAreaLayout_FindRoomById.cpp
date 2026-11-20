class IAreaLayout;

class Stub {
public:
    int GetDword_0x0();
};

class IRoomLayout {
public:
    char pad0[0x14];
    int roomId;
};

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
    void* FindRoomById(int id);
    char pad0[0x424];
    unsigned int roomCount;
};

// FUNCTION: 0x005C8C50
void* IAreaLayout::FindRoomById(int id)
{
    unsigned int count = roomCount;
    IRoomLayout** table = (IRoomLayout**)((Stub*)((char*)this + 0x424))->GetDword_0x0();
    unsigned int i;
    for (i = 0; i < count; ++i) {
        if (table[i] != 0 && table[i]->roomId == id)
            return table[i];
    }
    return 0;
}
