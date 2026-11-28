#include <xmmintrin.h>

class ExploredAreaMap
{
  public:
    float left, bottom, right, top;
    unsigned char *bits;
    int bitsSize, width, height;
    static float s_noExploredCellRadius;

    int IsCellInGrid(const int *cell);
    void CellToBit(const int *cell, int *outByte, int *outBit);
    bool IsCellExplored(const int *cell);
    void WorldToCell(const float *worldXY, int *cell);
    void CellToWorld(const int *cell, float *worldXY);
    bool NoExploredCellNear(const float *position);
};

inline __declspec(noinline) int ExploredAreaMap::IsCellInGrid(const int *cell)
{
    return cell[0] >= 0 && cell[1] >= 0 && cell[0] < width && cell[1] < height;
}

inline __declspec(noinline) void ExploredAreaMap::CellToBit(const int *cell, int *outByte, int *outBit)
{
    int index = cell[1] * width + cell[0];
    *outByte = index / 8;
    *outBit = index % 8;
}

inline __declspec(noinline) bool ExploredAreaMap::IsCellExplored(const int *cell)
{
    bool explored = false;
    int byteIndex, bitIndex;
    if (IsCellInGrid(cell))
    {
        CellToBit(cell, &byteIndex, &bitIndex);
        explored = (bits[byteIndex] & (unsigned char)(1 << bitIndex)) != 0;
    }
    return explored;
}

__declspec(noinline) void ExploredAreaMap::CellToWorld(const int *cell, float *worldXY)
{
    float y = (float)cell[1] / (float)height;
    float x = (float)cell[0] / (float)width;
    worldXY[0] = (right - left) * x + left;
    worldXY[1] = (top - bottom) * y + bottom;
}

__declspec(noinline) void ExploredAreaMap::WorldToCell(const float *worldXY, int *cell)
{
    float x = (worldXY[0] - left) / (right - left);
    float y = (worldXY[1] - bottom) / (top - bottom);

    int cx = (int)(x * width + 0.5);
    if (cx < 0)
        cx = 0;
    cell[0] = cx < width ? cx : width;

    int cy = (int)(y * height + 0.5);
    if (cy < 0)
        cy = 0;
    cell[1] = cy < height ? cy : height;
}

// FUNCTION: 0x007C9A50
bool ExploredAreaMap::NoExploredCellNear(const float *position)
{
    __declspec(align(16)) float low[4], high[4];
    low[2] = 0.0f;
    high[2] = 0.0f;
    low[0] = position[0] - s_noExploredCellRadius;
    low[1] = position[1] - s_noExploredCellRadius;
    bool noneExplored = true;
    int maxCell[2], minCell[2], cell[2];
    minCell[0] = 0;
    minCell[1] = 0;
    maxCell[0] = 0;
    maxCell[1] = 0;
    cell[1] = 0;
    high[0] = position[0] + s_noExploredCellRadius;
    high[1] = s_noExploredCellRadius + position[1];

    WorldToCell(low, minCell);
    WorldToCell(high, maxCell);
    if (minCell[0] < 0)
        minCell[0] = 0;
    if (minCell[1] < 0)
        minCell[1] = 0;
    if (maxCell[0] >= width)
        maxCell[0] = width - 1;
    if (maxCell[1] >= height)
        maxCell[1] = height - 1;

    // Reuse the bound vectors for the cell center and its offset from position.
    low[0] = 0.0f;
    low[1] = 0.0f;
    low[2] = 0.0f;
    for (cell[0] = minCell[0]; cell[0] <= maxCell[0]; ++cell[0])
    {
        for (cell[1] = minCell[1]; cell[1] <= maxCell[1]; ++cell[1])
        {
            if (IsCellExplored(cell))
            {
                CellToWorld(cell, low);
                _mm_store_ps(high, _mm_sub_ps(_mm_load_ps(low), _mm_load_ps(position)));
                float z = 0.0f;
                float distanceSquared = high[1] * high[1] + high[0] * high[0] + z * z;
                float radiusSquared = s_noExploredCellRadius * s_noExploredCellRadius;
                if (distanceSquared < radiusSquared)
                    noneExplored = false;
            }
        }
    }
    return noneExplored;
}
