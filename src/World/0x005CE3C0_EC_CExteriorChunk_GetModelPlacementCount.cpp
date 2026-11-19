namespace EC {
class CExteriorChunk {
public:
    char pad0[0x354];
    int unk354;
    int GetModelPlacementCount();
};
}
// FUNCTION: 0x005CE3C0
int EC::CExteriorChunk::GetModelPlacementCount()
{
    return unk354;
}
