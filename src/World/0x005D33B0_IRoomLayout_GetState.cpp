class IRoomLayout {
public:
    char pad0[0x268];
    int unk268;
    int GetState();
};
// FUNCTION: 0x005D33B0
int IRoomLayout::GetState()
{
    return unk268;
}
