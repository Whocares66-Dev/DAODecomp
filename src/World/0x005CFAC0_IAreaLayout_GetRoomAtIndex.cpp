class IRoomLayout;
namespace ECBase {
template <class T> struct ECStaticArray {
    T* rooms;
    unsigned int roomCount;
    static T s_default;
    __forceinline unsigned int size() const { return roomCount; }
    __forceinline T& operator[](unsigned int i) {
        if (i >= roomCount) return s_default;
        return rooms[i];
    }
};
}
class IAreaLayout {
public:
    virtual ~IAreaLayout();
    int pad0[0x420/4];
    ECBase::ECStaticArray<IRoomLayout*> rooms;
    IRoomLayout* GetRoomAtIndex(int index);
};
// FUNCTION: 0x005CFAC0
IRoomLayout* IAreaLayout::GetRoomAtIndex(int index)
{
    IRoomLayout* result = 0;
    if (index < (int)rooms.size())
        result = rooms[index];
    return result;
}
