class IAreaLayout {
public:
    char pad0[0x428];
    int unk428;
    int GetRoomCount();
};
// FUNCTION: 0x005C9EB0
int IAreaLayout::GetRoomCount()
{
    return unk428;
}
