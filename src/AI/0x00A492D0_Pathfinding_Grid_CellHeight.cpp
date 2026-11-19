namespace Pathfinding {
class Grid {
public:
    char pad0[0x20];
    int columns;
    int rows;
    char pad1[0x18];
    short* heights;
    float CellHeight(int row, int column);
};
}

// FUNCTION: 0x00A492D0
float Pathfinding::Grid::CellHeight(int row, int column)
{
    float result = 0.0f;
    if (heights != 0 && row < rows) {
        if (column < columns && row >= 0 && column >= 0) {
            result = (float)(int)heights[columns * row + column] * 0.0625;
        }
    }
    return result;
}
