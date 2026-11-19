class CCPlaceable {
public:
    char pad0[0x66c];
    int unk66C;
    int GetHealth();
};
// FUNCTION: 0x00750F50
int CCPlaceable::GetHealth()
{
    return unk66C;
}
