#include <windows.h>

namespace ECBase {
template<class T>
class ECStaticArray {
public:
    static T s_default;
};
}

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

    char pad0[0x424 - 0x4];
    IRoomLayout** rooms;
    unsigned int roomCount;
};

// FUNCTION: 0x005CFAF0
void* IAreaLayout::GetRoomById(int id)
{
    unsigned int count = roomCount;
    unsigned int i = 0;
    if (count > 0) {
        do {
            IRoomLayout** p;
            if (i >= count)
                p = &ECBase::ECStaticArray<IRoomLayout*>::s_default;
            else
                p = rooms + i;
            if (*p != 0) {
                IRoomLayout** q;
                if (i >= count)
                    q = &ECBase::ECStaticArray<IRoomLayout*>::s_default;
                else
                    q = rooms + i;
                if ((*q)->roomId == id)
                    goto found;
            }
            i = i + 1;
        } while (i < count);
    }
    return 0;
found:
    IRoomLayout** r;
    if (i >= count)
        r = &ECBase::ECStaticArray<IRoomLayout*>::s_default;
    else
        r = rooms + i;
    return *r;
}
