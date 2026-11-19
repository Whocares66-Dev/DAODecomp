class CCPlaceable {
public:
    char pad0[0x590];
    int unk590;
    int* GetLocString_0x590();
};
// FUNCTION: 0x00750EF0
int* CCPlaceable::GetLocString_0x590()
{
    return &unk590;
}
