namespace Pathfinding {
struct Grid {
    char pad0[0x20];
    int columns;
    int rows;
    char pad1[0x14];
    unsigned char* cells;
    void AddPlaceableCounter(int row, int column);
};
}

// FUNCTION: 0x00A490B0
void Pathfinding::Grid::AddPlaceableCounter(int row, int column)
{
    if (this->cells != 0) {
        if (row < this->rows && column < this->columns && row >= 0 && column >= 0) {
            int idx = this->columns * row + column;
            int bVar2 = (this->cells[idx] >> 4) & 3;
            if (bVar2 < 3) {
                bVar2 = bVar2 + 1;
            }
            this->cells[idx] = this->cells[idx] ^ ((unsigned char)(bVar2 << 4) ^ this->cells[idx]) & 0x30;
        }
    }
}
