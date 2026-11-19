namespace Pathfinding {
struct Grid {
    char pad0[0x20];
    int columns;
    int rows;
    char pad1[0x14];
    unsigned char* cells;  // +0x3c
    unsigned char CellKind(int row, int column);
};
}

// FUNCTION: 0x00A49070
unsigned char Pathfinding::Grid::CellKind(int row, int column)
{
    unsigned char result = 9;
    if (this->cells != 0) {
        if (row < this->rows && column < this->columns && row >= 0 && column >= 0) {
            result = this->cells[column + this->columns * row] & 0xf;
        }
    }
    return result;
}
