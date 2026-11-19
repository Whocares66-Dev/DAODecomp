namespace EC {
class CExteriorChunk {
public:
    char pad0[0x2e0];
    int unk2E0;
    int GetIndex();
};
}
// FUNCTION: 0x005CE370
int EC::CExteriorChunk::GetIndex()
{
    return unk2E0;
}
