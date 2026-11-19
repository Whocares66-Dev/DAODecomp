namespace Pathfinding {
struct Grid {
    char pad0[0x20];
    int columns;
    int rows;
    char pad1[0x14];
    unsigned char* cells;
    void RemoveRingCounter(int row, int column);
};
}

// FUNCTION: 0x00A491F0
void Pathfinding::Grid::RemoveRingCounter(int row, int column)
{
    if (cells != 0 && row < rows && column < columns && row >= 0 && column >= 0) {
        int idx = columns * row + column;
        int v = cells[idx] >> 6;
        if (v > 0) {
            v = v - 1;
        }
        cells[idx] = (unsigned char)((cells[idx] & 0x3f) | (v << 6));
    }
}
