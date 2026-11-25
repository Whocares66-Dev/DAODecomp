namespace Pathfinding {
struct Grid {
    char pad0[0x20];
    int columns;        // +0x20
    int rows;           // +0x24
    char pad1[0x14];
    unsigned char* cells;  // +0x3C
    void SetCellKind(int row, int column, unsigned char kind);
};
}

// FUNCTION: 0x00A49550
void Pathfinding::Grid::SetCellKind(int row, int column, unsigned char kind)
{
    if (row < this->rows) {
        if (column < this->columns && row >= 0 && column >= 0) {
            int index = this->columns * row + column;
            unsigned char* cell = this->cells + index;
            *cell = *cell ^ ((unsigned char)(this->cells[index] ^ kind) & 0xf);
        }
    }
}
