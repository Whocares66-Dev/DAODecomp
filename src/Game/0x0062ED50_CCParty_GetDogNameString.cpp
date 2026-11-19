class CCParty {
public:
    char pad0[0x48c];
    int unk48C;
    int* GetDogNameString();
};
// FUNCTION: 0x0062ED50
int* CCParty::GetDogNameString()
{
    return &unk48C;
}
