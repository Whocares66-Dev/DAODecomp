namespace Pathfinding {
struct Grid {
    float originX;      // +0x00
    int pad4[11];       // +0x04..+0x2F
    float cellSize;     // +0x30
    int pad34;          // +0x34
    float cellPadding;  // +0x38
    int ColumnOfPoint(float* point);
};
}

// FUNCTION: 0x00A49440
int Pathfinding::Grid::ColumnOfPoint(float* point)
{
    int col = (int)(((*point - cellPadding) - originX) / cellSize + 0.5);
    return col < 0 ? 0 : col;
}
