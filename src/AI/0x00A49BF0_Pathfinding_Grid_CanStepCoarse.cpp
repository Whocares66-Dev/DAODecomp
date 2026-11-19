namespace Pathfinding {
struct Grid {
    char pad0[0x20];
    int columns;        // +0x20
    int rows;           // +0x24
    char pad1[0x14];
    unsigned char* cells;  // +0x3C
    unsigned char CellKind(int row, int column);
    float CellHeightDifference(int row1, int column1, int row2, int column2);
    int CanStepCoarse(int row1, int column1, int row2, int column2);
};
}

// FUNCTION: 0x00A49BF0
int Pathfinding::Grid::CanStepCoarse(int row1, int column1, int row2, int column2)
{
    if (CellKind(row1, column1) < 9) {
        if (CellKind(row2, column2) < 9) {
            if (CellHeightDifference(row1, column1, row2, column2) <= 0.5f) {
                return 1;
            }
        }
    }
    return 0;
}
