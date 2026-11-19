namespace EC {
class ChunkManager {
public:
    char pad0[0x530];
    int unk530;
    int GetLayoutChunk();
};
}
// FUNCTION: 0x005CA100
int EC::ChunkManager::GetLayoutChunk()
{
    return unk530;
}
