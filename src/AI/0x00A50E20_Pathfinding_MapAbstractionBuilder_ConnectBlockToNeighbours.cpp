namespace Pathfinding {
class MapAbstractionBuilder {
public:
    char pad0[0x30];
    int blocksX;
    int blocksY;
    int blockSide;
    int blockArea;
    unsigned int ConnectBlockSide(unsigned int cellA, int offA, int sideA, unsigned int cellB, int offB, int sideB);
    void ConnectBlockCorner(unsigned int blockA, unsigned int blockB, int direction);
    void ConnectBlockToNeighbours(int col, int row);
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A50E20
void MapAbstractionBuilder::ConnectBlockToNeighbours(int col, int row)
{
    bool up = false;
    bool down = false;
    bool left = false;
    bool right = false;
    if (col + 1 < blocksX) {
        if (ConnectBlockSide(blocksX * row + col, blockSide - 1, blockSide, blocksX * row + col + 1, 0, blockSide) > 0)
            right = true;
    }
    if (col > 0) {
        if (ConnectBlockSide(blocksX * row + col, 0, blockSide, blocksX * row + col - 1, blockSide - 1, blockSide) > 0)
            left = true;
    }
    if (row + 1 < blocksY) {
        if (ConnectBlockSide(blocksX * row + col, blockArea - blockSide, 1, blocksX * (row + 1) + col, 0, 1) > 0)
            down = true;
    }
    if (row > 0) {
        if (ConnectBlockSide(blocksX * row + col, 0, 1, blocksX * (row - 1) + col, blockArea - blockSide, 1) > 0)
            up = true;
    }
    if (left && up)
        ConnectBlockCorner(blocksX * row + col, blocksX * (row - 1) + col - 1, 7);
    if (right && up)
        ConnectBlockCorner(blocksX * row + col, blocksX * (row - 1) + col + 1, 4);
    if (left && down)
        ConnectBlockCorner(blocksX * row + col, blocksX * (row + 1) + col - 1, 6);
    if (right && down)
        ConnectBlockCorner(blocksX * row + col, blocksX * (row + 1) + col + 1, 5);
}
