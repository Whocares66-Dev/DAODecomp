class CRoom {
public:
    char pad0[0x35c];
    int unk35C;
    int GetModelPlacementCount();
};
// FUNCTION: 0x005D3400
int CRoom::GetModelPlacementCount()
{
    return unk35C;
}
