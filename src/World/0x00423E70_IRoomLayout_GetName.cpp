class IRoomLayout {
public:
    char pad0[0x50];
    int f;
    int* GetName();
};
// FUNCTION: 0x00423E70
int* IRoomLayout::GetName()
{
    return &f;
}
