class IRoomLayout {
public:
    char pad0[0x104];
    int unk104;
    int GetCollisionTreeForest();
};
// FUNCTION: 0x005CE350
int IRoomLayout::GetCollisionTreeForest()
{
    return unk104;
}
