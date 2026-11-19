// Candidate for 0x005C81D0 IAreaLayout::UnloadRooms. Check: python tools/daocheck.py <this file>

class IAreaLayout;

class IRoomLayout {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20(IAreaLayout* layout, int flag);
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
};

// FUNCTION: 0x005C81D0
void IAreaLayout::UnloadRooms()
{
    int index = 0;
    int count = (int)GetRoomCount();
    if (count > 0) {
        do {
            IRoomLayout* room = (IRoomLayout*)GetRoomAtIndex(index);
            if (room != 0)
                room->vf20(this, 1);
            index = index + 1;
            count = (int)GetRoomCount();
        } while (index < count);
    }
}
