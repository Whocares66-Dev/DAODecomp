#include <stdlib.h>

void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned size() const {
        return first == 0 ? 0 : last - first;
    }

    __forceinline T& operator[](unsigned i) {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
};
}
namespace Pathfinding {
class Grid {
public:
    unsigned char CellKind(int row, int column);
};

class MapAbstractionBuilder {
public:
    char pad0[0x10];
    std::vector<std::vector<int> > listB;
    char pad1[0x10];
    int blocksX;
    int blocksY;
    int blockSide;
    int blockArea;
    int unk40;
    Grid* gridPtr;
    int FindRegionCentreCell(int block, int label);
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A4E890
int MapAbstractionBuilder::FindRegionCentreCell(int block, int label)
{
    int centreColumn = 0;
    int centreRow = 0;
    int count = 0;
    int offset = 0;
    int row;

    if (blockSide > 0) {
        do {
            row = 0;
            if (blockSide > 0) {
                do {
                    if (listB[block][blockSide * row + offset] == label) {
                        centreColumn += offset;
                        centreRow += row;
                        ++count;
                    }
                    ++row;
                } while (row < blockSide);
            }
            ++offset;
        } while (offset < blockSide);
        if (count != 0) {
            centreColumn /= count;
            centreRow /= count;
        }
    }

    int bestDistance = blockArea;
    int bestCell = -1;
    int column = 0;
    if (blockSide > 0) {
        do {
            offset = 0;
            if (blockSide > 0) {
                do {
                    if (listB[block][blockSide * offset + column] == label) {
                        int dist = abs(column - centreColumn) + abs(offset - centreRow);
                        if (dist < bestDistance) {
                            int gridCol = blockSide * (block % blocksX) + column;
                            int gridRow = blockSide * (block / blocksX) + offset;
                            Grid* grid = gridPtr;
                            unsigned char kind = grid->CellKind(gridRow, gridCol);
                            if (kind < 8) {
                                bestDistance = dist;
                                bestCell = blockSide * offset + column;
                            } else if (bestCell == -1) {
                                // Keep the first fallback until a preferred cell is found.
                                bestCell = blockSide * offset + column;
                            }
                        }
                    }
                    ++offset;
                } while (offset < blockSide);
            }
            ++column;
        } while (column < blockSide);
    }
    return bestCell;
}
