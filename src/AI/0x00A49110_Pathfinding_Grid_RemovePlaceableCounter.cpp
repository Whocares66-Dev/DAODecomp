namespace Pathfinding {
struct Grid {
    char pad0[0x20];
    int columns;
    int rows;
    char pad1[0x14];
    unsigned char* cells;
    void RemovePlaceableCounter(int row, int column);
};
}
// FUNCTION: 0x00A49110
void Pathfinding::Grid::RemovePlaceableCounter(int row, int column)
{
    if (this->cells != 0) {
        if (row < this->rows && column < this->columns && row >= 0 && column >= 0) {
            int idx = this->columns * row + column;
            int count = (this->cells[idx] >> 4) & 3;
            if (count > 0) count = count - 1;
            this->cells[idx] = this->cells[idx] ^ ((unsigned char)(count << 4) ^ this->cells[idx]) & 0x30;
        }
    }
}
