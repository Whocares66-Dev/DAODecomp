#include <vector>
namespace Pathfinding {
class Grid { public: unsigned char CellKind(int row, int column); };
class MapAbstractionBuilder {
public:
    int pad0[4];
    std::vector<std::vector<int> > listB;
    int pad20[4];
    int blocksX, blocksY, blockSide, blockArea, unk40;
    Grid* gridPtr;
    int LabelBlockRegions(int blockColumn, int blockRow);
    void FloodFillRegion(int block, int cell, int label);
};
}
using namespace Pathfinding;
struct CellCoordinates { int row, column; };
__forceinline CellCoordinates CellPosition(int side, int blockRow, int blockColumn, int cell) {
    CellCoordinates c;
    c.column = side * blockColumn + cell % side;
    c.row = side * blockRow + cell / side;
    return c;
}
__forceinline unsigned char CellKindAt(Grid* grid, CellCoordinates c) {
    return grid->CellKind(c.row, c.column);
}
// FUNCTION: 0x00A4EAC0
int MapAbstractionBuilder::LabelBlockRegions(int blockColumn, int blockRow)
{
    int block = blocksX * blockRow + blockColumn;
    int label = 1;
    int cell = 0;
    if (blockArea > 0) {
        do {
            int side = blockSide;
            unsigned char kind = CellKindAt(gridPtr, CellPosition(side, blockRow, blockColumn, cell));
            if (kind >= 8) {
                listB[block][cell] = -1;
            } else {
                if (listB[block][cell] == 0) {
                    FloodFillRegion(block, cell, label);
                    label = label + 1;
                }
            }
            cell = cell + 1;
        } while (cell < blockArea);
    }
    return label - 1;
}
