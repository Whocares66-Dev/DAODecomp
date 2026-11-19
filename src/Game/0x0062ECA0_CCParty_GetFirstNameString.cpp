class CCParty {
public:
    char pad0[0x454];
    int unk454;
    int* GetFirstNameString();
};
// FUNCTION: 0x0062ECA0
int* CCParty::GetFirstNameString()
{
    return &unk454;
}
