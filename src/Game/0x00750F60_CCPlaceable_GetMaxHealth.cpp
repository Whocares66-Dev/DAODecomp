class CCPlaceable {
public:
    char pad0[0x670];
    int unk670;
    int GetMaxHealth();
};
// FUNCTION: 0x00750F60
int CCPlaceable::GetMaxHealth()
{
    return unk670;
}
