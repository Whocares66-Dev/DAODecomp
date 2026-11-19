namespace Pathfinding {
struct Grid {
    char pad0[0x20];
    int columns;
    int rows;
    char pad1[0x14];
    unsigned char* cells;
    int CellCounter(int row, int column);
};
}

// FUNCTION: 0x00A49160
int Pathfinding::Grid::CellCounter(int row, int column)
{
    int result = 0;
    if (this->cells != 0 && row < this->rows && column < this->columns && row >= 0 && column >= 0) {
        result = (this->cells[this->columns * row + column] >> 4) & 3;
    }
    return result;
}
