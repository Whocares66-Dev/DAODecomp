namespace EC {
class CExteriorChunk {
public:
    char pad0[0x350];
    int unk350;
    int* GetModelPlacements();
};
}
// FUNCTION: 0x005CE390
int* EC::CExteriorChunk::GetModelPlacements()
{
    return &unk350;
}
