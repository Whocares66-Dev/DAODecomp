namespace Pathfinding {
struct Grid {
    float originX;      // +0x00
    float originY;      // +0x04
    int pad8[10];       // +0x08..+0x2F
    float cellSize;     // +0x30
    int pad34;          // +0x34
    float cellPadding;  // +0x38
    int RowOfPoint(float* point);
};
}

// FUNCTION: 0x00A49410
int Pathfinding::Grid::RowOfPoint(float* point)
{
    int row = (int)(((point[1] - cellPadding) - originY) / cellSize + 0.5);
    return row < 0 ? 0 : row;
}
