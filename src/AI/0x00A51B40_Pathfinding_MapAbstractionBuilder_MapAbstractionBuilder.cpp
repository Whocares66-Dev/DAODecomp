#include <math.h>

namespace std {
template<class T> class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector() { if (first) operator delete(first); }
};
}

namespace Pathfinding {
class MapAbstractionBuilder {
public:
    char pad0[4];
    std::vector<int> listA;
    int unk10;
    std::vector<int> listB;
    int unk20;
    std::vector<int> listC;
    int blocksX;
    int blocksY;
    int blockSide;
    int blockArea;
    int unk40;
    void* gridPtr;
    MapAbstractionBuilder(void* grid, int blockSize);
};

struct AbstractionGrid {
    char pad0[0x20];
    int width;
    int height;
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A51B40
MapAbstractionBuilder::MapAbstractionBuilder(void* grid, int blockSize)
{
    std::vector<int> tmp;
    blockSide = blockSize;
    blockArea = blockSize * blockSize;
    gridPtr = grid;
    if (blockSize == -1) {
        AbstractionGrid* g = (AbstractionGrid*)grid;
        int area = g->height * g->width;
        int side = (int)(pow((double)area, 0.25) * 0.5 + 1.0);
        blockSide = side;
        blockArea = side * side;
    }
    if (blockSide > 0x10) {
        blockSide = 0x10;
        blockArea = 0x100;
    }
    if (blockSide < 8) {
        blockSide = 8;
        blockArea = 0x40;
    }
    unk40 = blockSide * 2;
}
