namespace Pathfinding {
struct Grid {
    char pad0[0x20];
    int columns;
    int rows;
    char pad1[0x1c];
    unsigned char* soundData;  // +0x44
    unsigned char CellSoundData(int row, int column);
};
}

// FUNCTION: 0x00A49290
unsigned char Pathfinding::Grid::CellSoundData(int row, int column)
{
    unsigned char result = 0;
    if (this->soundData != 0) {
        if (row < this->rows && column < this->columns && row >= 0 && column >= 0) {
            result = this->soundData[column + this->columns * row];
        }
    }
    return result;
}
