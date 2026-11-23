#include "Pathfinding/MapAbstraction.h"
namespace Pathfinding {
class MapAbstractionBuilder {
public:
    struct EdgeRecord { int a, b, c, d; };
    char pad0[0x10];
    std::vector<std::vector<int> > cellsA;
    std::vector<std::vector<EdgeRecord> > cellsB;
    int blocksX;
    int blocksY;
    int blockSide;
    int blockArea;
    int unk40;
    Grid* gridPtr;
    void EncodeFirstLevel(void* blockTable, void* bytes);
    void CountEntrancesPerBlock();
    void ConnectAllBlocks();
    void BuildSuperLevelFromComponents(void* a, void* b);
    void* Build();
};
}

namespace ECMemory { void operator_delete(void*) throw(); }

void __cdecl _invalid_parameter_noinfo();
void* __cdecl operator_new(unsigned int size);
void __cdecl operator_delete(void* p);
int __cdecl memmove_s(void* dst, size_t dstSize, const void* src, size_t count);

using namespace Pathfinding;

// FUNCTION: 0x00A52110
void* MapAbstractionBuilder::Build()
{
    Grid* g = gridPtr;
    int h24 = g->height;
    int h20 = g->width;
    int bs = blockSide;
    int y = (bs + h24 - 1) / bs;
    int x = (bs + h20 - 1) / bs;
    blocksY = y;
    blocksX = x;
    int n = blocksX * blocksY;
    cellsA.resize(n, std::vector<int>());
    n = blocksX * blocksY;
    cellsB.resize(n, std::vector<EdgeRecord>());
    unsigned int i = 0;
    unsigned int off = 0;
    for (; i < cellsA.size(); ) {
        std::vector<int>* e = &cellsA[i];
        int* src = Storage(*e).last;
        if (Storage(*e).first > src)
            _invalid_parameter_noinfo();
        int* dst = Storage(*e).first;
        if (Storage(*e).first > Storage(*e).last)
            _invalid_parameter_noinfo();
        if (dst != src) {
            int n = Storage(*e).last - src;
            int* finish = dst + n;
            if (n > 0)
                memmove_s(dst, n * sizeof(int), src, n * sizeof(int));
            Storage(*e).last = finish;
        }
        cellsA[i].resize(blockArea, 0);
        ++i;
        off += 0x10;
    }
    CountEntrancesPerBlock();
    ConnectAllBlocks();
    std::vector<void*> v38;
    std::vector<unsigned char> v24;
    EncodeFirstLevel(&v38, &v24);
    BuildSuperLevelFromComponents(&v38, &v24);
    return new MapAbstraction(gridPtr, blockSide, v38, v24);
}

