#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};
}

namespace Pathfinding {
struct Grid {
    float baseX, baseY, baseZ;  // +0x00 base point
    char pad0[0x20 - 0x0C];
    int columns;                // +0x20
    int rows;                   // +0x24
    char pad1[0x30 - 0x28];
    float cellSize;             // +0x30
    char pad2[0x38 - 0x34];
    float cellPadding;          // +0x38
    float* CellCentreXY(float* out, int row, int column);
};
}

// FUNCTION: 0x00A493B0
float* Pathfinding::Grid::CellCentreXY(float* out, int row, int column)
{
    __declspec(align(16)) float tmp[3];
    out[0] = baseX;
    out[1] = baseY;
    out[2] = baseZ;
    tmp[0] = 0.0f;
    if (row < rows && column < columns && row >= 0 && column >= 0) {
        out[0] = (float)column * cellSize + cellPadding + out[0];
        out[1] = (float)row * cellSize + cellPadding + out[1];
        out[2] = 0.0f;
    }
    return out;
}
