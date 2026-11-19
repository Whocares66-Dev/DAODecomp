namespace Pathfinding {

struct __declspec(align(16)) Vec4Scratch {
    float x, y, z, w;
    Vec4Scratch() {}
};

class Grid {
public:
    float baseX;
    float baseY;
    float baseZ;
    char pad0[0x14];
    int columns;
    int rows;
    char pad1[0x8];
    float cellSize;
    char pad2[0x4];
    float cellPadding;
    float CellHeight(int row, int column);
    bool TraceGround(float* pos, void* area, int flag);
    float* CellPosition(float* out, int row, int column, bool useTrace, void* area);
};

__forceinline void TouchScratch(Vec4Scratch*) {}

// FUNCTION: 0x00A49B70
float* Grid::CellPosition(float* out, int row, int column, bool useTrace, void* area)
{
    Vec4Scratch tmp;
    TouchScratch(&tmp);
    out[0] = baseX;
    out[1] = baseY;
    out[2] = baseZ;
    if (row < rows && column < columns && row >= 0 && column >= 0) {
        out[0] = (float)column * cellSize + cellPadding + out[0];
        out[1] = (float)row * cellSize + cellPadding + out[1];
        if (!useTrace) {
            out[2] = CellHeight(row, column);
            return out;
        }
        TraceGround(out, area, 0);
    }
    return out;
}

}
