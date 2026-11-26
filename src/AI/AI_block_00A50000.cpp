#include <intrin.h>

void __cdecl _invalid_parameter_noinfo();
namespace Pathfinding {
class Grid { public: int CanStep(unsigned, unsigned, unsigned, unsigned); };
class MapAbstractionBuilder {
public:
    struct Block { int unk0; int* cellsBegin; int* cellsEnd; int unk0c; };
    char pad0[0x14]; Block* blocksBegin; Block* blocksEnd; char pad1[0x14];
    int blocksX, blocksY, blockSide, blockArea, unk40; Grid* gridPtr;
    int ConnectBlockSide(unsigned blockA, unsigned cellA, int stepA, unsigned blockB, unsigned cellB, int stepB);
    void AddEdgeRecord(unsigned, unsigned, int, int);
};
}
using namespace Pathfinding;

namespace Pathfinding {
class AStarSearch {
public:
    static bool __stdcall IsWorse(float* a, float* b);
};
}

void __cdecl _invalid_parameter_noinfo();

namespace Pathfinding {
class FineSearch {
public:
    int HeapFront();
    int pad0[10];
    int* first;   // +0x28
    int* last;    // +0x2c
};
}

// From src/AI/0x00A504A0_Pathfinding_MapAbstractionBuilder_ConnectBlockSide.cpp
// FUNCTION: 0x00A504A0
int MapAbstractionBuilder::ConnectBlockSide(unsigned blockA, unsigned cellA, int stepA, unsigned blockB, unsigned cellB, int stepB)
{
    unsigned a = cellA;
    cellA = cellB;
    cellB = 0;
    int i = 0;
    while (i < blockSide) {
        if (!(blockA < (blocksBegin ? (unsigned)(blocksEnd-blocksBegin) : 0))) _invalid_parameter_noinfo();
        Block* ba = &blocksBegin[blockA];
        if (!(a < (ba->cellsBegin ? (unsigned)(ba->cellsEnd-ba->cellsBegin) : 0))) _invalid_parameter_noinfo();
        if (ba->cellsBegin[a] != -1) {
            if (!(blockB < (blocksBegin ? (unsigned)(blocksEnd-blocksBegin) : 0))) _invalid_parameter_noinfo();
            Block* bb = &blocksBegin[blockB];
            if (!(cellA < (bb->cellsBegin ? (unsigned)(bb->cellsEnd-bb->cellsBegin) : 0))) _invalid_parameter_noinfo();
            if (bb->cellsBegin[cellA] != -1) {
                if ((unsigned char)gridPtr->CanStep(
                    blockSide * ((int)blockA / blocksX) + (int)a / blockSide,
                    blockSide * ((int)blockA % blocksX) + (int)a % blockSide,
                    blockSide * ((int)blockB / blocksX) + (int)cellA / blockSide,
                    blockSide * ((int)blockB % blocksX) + (int)cellA % blockSide)) {
                    if (!(blockB < (blocksBegin ? (unsigned)(blocksEnd-blocksBegin) : 0))) _invalid_parameter_noinfo();
                    Block* bb2 = &blocksBegin[blockB];
                    if (!(cellA < (bb2->cellsBegin ? (unsigned)(bb2->cellsEnd-bb2->cellsBegin) : 0))) _invalid_parameter_noinfo();
                    int* cb = &bb2->cellsBegin[cellA];
                    if (!(blockA < (blocksBegin ? (unsigned)(blocksEnd-blocksBegin) : 0))) _invalid_parameter_noinfo();
                    Block* ba2 = &blocksBegin[blockA];
                    if (!(a < (ba2->cellsBegin ? (unsigned)(ba2->cellsEnd-ba2->cellsBegin) : 0))) _invalid_parameter_noinfo();
                    AddEdgeRecord(blockA,blockB,ba2->cellsBegin[a],*cb);
                    ++cellB;
                }
            }
        }
        a += stepA; cellA += stepB; ++i;
    }
    return cellB;
}

// From src/AI/0x00A52350_Pathfinding_AStarSearch_IsWorse.cpp
// FUNCTION: 0x00A52350
bool __stdcall Pathfinding::AStarSearch::IsWorse(float* a, float* b)
{
    double hi = *b + 0.0010000000474974513;
    if (*a > hi) {
        return true;
    }
    if (*a > *b - 0.0010000000474974513) {
        if (*a < hi) {
            return a[1] < b[1] - 0.0010000000474974513;
        }
    }
    return false;
}

// From src/AI/0x00A53850_Pathfinding_FineSearch_HeapFront.cpp
// FUNCTION: 0x00A53850
int Pathfinding::FineSearch::HeapFront()
{
    int* p = first;
    int n = p == 0 ? 0 : last - p;
    if (n == 0) {
        _invalid_parameter_noinfo();
        return *first;
    }
    return *p;
}
