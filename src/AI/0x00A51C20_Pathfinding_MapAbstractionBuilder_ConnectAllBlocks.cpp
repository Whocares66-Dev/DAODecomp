namespace Pathfinding {
class MapAbstractionBuilder {
public:
    char pad0[0x30];
    int blocksX;
    int blocksY;
    void ConnectBlockToNeighbours(int col, int row);
    void ConnectAllBlocks();
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A51C20
void MapAbstractionBuilder::ConnectAllBlocks()
{
    for (int col = 0; col < blocksX; ++col) {
        for (int row = 0; row < blocksY; ++row) {
            ConnectBlockToNeighbours(col, row);
        }
    }
}
