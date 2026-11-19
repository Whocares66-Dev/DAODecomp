// Candidate for 0x005C84D0 IAreaLayout::CountPendingRooms. Check: python tools/daocheck.py <this file>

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
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual bool vf74();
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
    int CountPendingRooms();
};

// FUNCTION: 0x005C84D0
int IAreaLayout::CountPendingRooms()
{
    int count = 0;
    int index = 0;
    int n = (int)GetRoomCount();
    if (n > 0) {
        do {
            IRoomLayout* room = (IRoomLayout*)GetRoomAtIndex(index);
            if (room != 0) {
                if (room->vf74())
                    count = count + 1;
            }
            index = index + 1;
            n = (int)GetRoomCount();
        } while (index < n);
    }
    return count;
}
