#include <vector>

namespace Pathfinding {

class Grid {
public:
    unsigned char CellKind(int row, int column);
    bool CanStep(unsigned int fromRow, unsigned int fromColumn, unsigned int toRow, unsigned int toColumn);
};

class MapAbstractionBuilder {
public:
    char pad0[0x10];
    std::vector<std::vector<int> > listB;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int blocksX;
    int blocksY;
    int blockSide;
    int blockArea;
    int unk40;
    Grid* gridPtr;
    void FloodFillRegion(int block, int cell, int label);
};

}

using namespace Pathfinding;

// FUNCTION: 0x00A4E620
void MapAbstractionBuilder::FloodFillRegion(int block, int cell, int label)
{
    while (true) {
        int colBase = blockSide * (block % blocksX);
        int rowBase = blockSide * (block / blocksX);
        int row = cell / blockSide + rowBase;
        if (gridPtr->CellKind(row, cell % blockSide + colBase) >= 8)
            break;
        if (listB[block][cell] != 0)
            return;
        listB[block][cell] = label;
        if (cell + blockSide < blockArea) {
            int col = cell % blockSide + colBase;
            int row = cell / blockSide + rowBase;
            if (gridPtr->CanStep(row, col, row + 1, col))
                FloodFillRegion(block, cell + blockSide, label);
        }
        if (cell - blockSide >= 0) {
            int col = cell % blockSide + colBase;
            int row = cell / blockSide + rowBase;
            if (gridPtr->CanStep(row, col, row - 1, col))
                FloodFillRegion(block, cell - blockSide, label);
        }
        if ((cell + 1) % blockSide != 0) {
            int col = cell % blockSide + colBase;
            int row = cell / blockSide + rowBase;
            if (gridPtr->CanStep(row, col, row, col + 1))
                FloodFillRegion(block, cell + 1, label);
        }
        if (cell % blockSide == 0)
            return;
        {
            int col = cell % blockSide + colBase;
            int row = cell / blockSide + rowBase;
            if (!gridPtr->CanStep(row, col, row, col - 1))
                return;
        }
        cell--;
    }
    listB[block][cell] = -1;
}
