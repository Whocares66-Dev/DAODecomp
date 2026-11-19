class CCParty {
public:
    char pad0[0x19c];
    int unk19C;
    int GetItemLocation();
};
// FUNCTION: 0x0062EC90
int CCParty::GetItemLocation()
{
    return unk19C;
}
