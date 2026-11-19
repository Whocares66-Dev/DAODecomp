class CRoom {
public:
    char pad0[0x358];
    int unk358;
    int* GetModelPlacements();
};
// FUNCTION: 0x005D33F0
int* CRoom::GetModelPlacements()
{
    return &unk358;
}
