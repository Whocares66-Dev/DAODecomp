namespace Pathfinding {
struct Grid {
    int pad0[8];
    int columns;
    int rows;
};

class MapAbstraction {
public:
    int blockSize;
    int blockColumns;
    int blockRows;
    int unkC;
    int unk10;
    int* blocksFirst;
    int* blocksLast;
    int pad0[5];
    Grid* grid;
    int BlockOfCell(int column, int row);
};
}

// FUNCTION: 0x00A49C70
int Pathfinding::MapAbstraction::BlockOfCell(int column, int row)
{
    if (column >= 0 && row >= 0 && column < grid->columns && row < grid->rows) {
        return column / blockSize + (row / blockSize) * blockColumns;
    }
    return -1;
}
