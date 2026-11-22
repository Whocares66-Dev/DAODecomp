namespace std {
template<class T> class vector {
public:
    int proxy;
    T* first;
    T* last;
    T* end;
    T& operator[](unsigned int i);
};
}

namespace Pathfinding {
class Grid {
public:
    int CanStep(unsigned int fromRow, unsigned int fromColumn, unsigned int toRow, unsigned int toColumn);
};

class MapAbstractionBuilder {
public:
    char pad0[0x10];
    std::vector<std::vector<int> > cellsA;
    char pad20[0x10];
    int blocksX;
    int blocksY;
    int blockSide;
    int blockArea;
    int unk40;
    Grid* gridPtr;
    void AddEdgeRecord(unsigned int fromBlock, unsigned int toBlock, int fromRegion, int toRegion);
    void ConnectBlockCorner(unsigned blockA, unsigned blockB, int direction);
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A506C0
void MapAbstractionBuilder::ConnectBlockCorner(unsigned blockA, unsigned blockB, int direction)
{
    unsigned int fromColumn = blockSide * ((int)blockA % blocksX);
    unsigned int fromRow = blockSide * ((int)blockA / blocksX);
    unsigned int toColumn = blockSide * ((int)blockB % blocksX);
    unsigned int toRow = blockSide * ((int)blockB / blocksX);


    switch (direction) {
    case 4:
        if (cellsA[blockA][blockSide - 1] != -1 &&
            cellsA[blockA - blocksX][blockArea - 1] != -1 &&
            cellsA[blockA + 1][0] != -1 &&
            cellsA[blockA - blocksX + 1][blockArea - blockSide] != -1 &&
            (unsigned char)gridPtr->CanStep(fromRow, blockSide - 1 + fromColumn, blockSide - 1 + toRow, toColumn)) {
            AddEdgeRecord(blockA, blockB,
                          cellsA[blockA][blockSide - 1],
                          cellsA[blockA - blocksX + 1][blockArea - blockSide]);
        }
        break;
    case 5:
        if (cellsA[blockA][blockArea - 1] != -1 &&
            cellsA[blockA + blocksX][blockSide - 1] != -1 &&
            cellsA[blockA + 1][blockArea - blockSide] != -1 &&
            cellsA[blockA + blocksX + 1][0] != -1 &&
            (unsigned char)gridPtr->CanStep(fromRow + blockSide - 1, fromColumn + blockSide - 1, toRow, toColumn)) {
            AddEdgeRecord(blockA, blockB,
                          cellsA[blockA][blockArea - 1],
                          cellsA[blockA + blocksX + 1][0]);
        }
        break;
    case 6:
        if (cellsA[blockA][blockArea - blockSide] != -1 &&
            cellsA[blocksX + blockA][0] != -1 &&
            cellsA[blockA - 1][blockArea - 1] != -1 &&
            cellsA[blockA - 1 + blocksX][blockSide - 1] != -1 &&
            (unsigned char)gridPtr->CanStep(fromRow + blockSide - 1, fromColumn, toRow, toColumn + blockSide - 1)) {
            AddEdgeRecord(blockA, blockB,
                          cellsA[blockA][blockArea - blockSide],
                          cellsA[blockA - 1 + blocksX][blockSide - 1]);
        }
        break;
    case 7:
        if (cellsA[blockA][0] != -1 &&
            cellsA[blockA - blocksX][blockArea - blockSide] != -1 &&
            cellsA[blockA - 1][blockSide - 1] != -1 &&
            cellsA[blockA - blocksX - 1][blockArea - 1] != -1 &&
            (unsigned char)gridPtr->CanStep(fromRow, fromColumn, blockSide - 1 + toRow, blockSide - 1 + toColumn)) {
            AddEdgeRecord(blockA, blockB,
                          cellsA[blockA][0],
                          cellsA[blockA - blocksX - 1][blockArea - 1]);
        }
        break;
    }
}
