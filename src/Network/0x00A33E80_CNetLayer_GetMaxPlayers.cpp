class CNetLayer {
public:
    char pad0[0x4316c];
    int unk4316C;
    int GetMaxPlayers();
};
// FUNCTION: 0x00A33E80
int CNetLayer::GetMaxPlayers()
{
    return unk4316C;
}
