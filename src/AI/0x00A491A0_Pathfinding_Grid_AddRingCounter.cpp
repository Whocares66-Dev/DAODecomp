namespace Pathfinding {
struct Grid {
    char pad0[0x20];
    int columns;
    int rows;
    char pad1[0x14];
    unsigned char* cells;
    void AddRingCounter(int row, int column);
};
}

// FUNCTION: 0x00A491A0
void Pathfinding::Grid::AddRingCounter(int row, int column)
{
    if (this->cells != 0) {
        if (row < this->rows && column < this->columns && row >= 0 && column >= 0) {
            int idx = this->columns * row + column;
            unsigned int level = this->cells[idx] >> 6;
            if ((int)level < 3) {
                level = level + 1;
            }
            this->cells[idx] = (unsigned char)((this->cells[idx] & 0x3f) | (level << 6));
        }
    }
}
