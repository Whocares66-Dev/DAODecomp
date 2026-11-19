namespace EC {
class ChunkManager {
public:
    char pad0[0xa8];
    float unkA8;
    float unkAC;
    float unkB0;
    void SetChunkSize(float width, float height);
};
}

// FUNCTION: 0x005CF950
void __thiscall EC::ChunkManager::SetChunkSize(float width, float height)
{
    static float s_minChunkExtent;
    static double s_chunkDiagonalFactor;
    unkA8 = width;
    unkAC = height;
    float r = (height < width) ? width : height;
    width = r;
    float m = (width > s_minChunkExtent) ? width : s_minChunkExtent;
    width = m;
    unkB0 = width * s_chunkDiagonalFactor;
}
