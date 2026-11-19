class CCParty {
public:
    char pad0[0x470];
    int unk470;
    int* GetLastNameString();
};
// FUNCTION: 0x0062ECB0
int* CCParty::GetLastNameString()
{
    return &unk470;
}
