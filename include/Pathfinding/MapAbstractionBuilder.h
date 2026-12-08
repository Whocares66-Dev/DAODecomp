#pragma once
// Drafted by tools/gen_headers.py for Pathfinding::MapAbstractionBuilder:
// verify and fix; every line is from what matched files prove. sizeof 0x48
// (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <vector>
#include <stddef.h>
namespace ECBase
{
template <class T> class ECDynArray;
}
namespace Pathfinding
{
class Grid;
class MapAbstraction;
struct Block;
} // namespace Pathfinding

namespace Pathfinding
{
class MapAbstractionBuilder
{
  public:
    int AddEdgeByte(std::vector<unsigned char> *bytes, int start, int count, int a4, int a5, int a6,
                    int a7);                                                                        // 0x00A4F500
    void AddEdgeRecord(unsigned int fromBlock, unsigned int toBlock, int fromRegion, int toRegion); // 0x00A4FE30
    MapAbstraction *Build();                                                                        // 0x00A52110
    void BuildSuperLevel(MapAbstraction *abstraction, std::vector<Block> *table, std::vector<unsigned char> *bytes,
                         std::vector<std::pair<unsigned short, unsigned short> > *entrances); // 0x00A50FC0
    void BuildSuperLevelFromComponents(std::vector<Block> *table,
                                       std::vector<unsigned char> *bytes); // 0x00A51C60
    void ConnectAllBlocks();                                               // 0x00A51C20
    void ConnectBlockCorner(unsigned blockA, unsigned blockB,
                            int direction); // 0x00A506C0
    int ConnectBlockSide(unsigned blockA, unsigned cellA, int stepA, unsigned blockB, unsigned cellB,
                         int stepB);                 // 0x00A504A0
    void ConnectBlockToNeighbours(int col, int row); // 0x00A50E20
    int CountConnectedEntrances(MapAbstraction *abstraction, unsigned int block, unsigned int entrance,
                                std::vector<unsigned int> *visited); // 0x00A4F3C0
    void CountEntrancesPerBlock();                                            // 0x00A50400
    unsigned char EncodeEdgeByte(int *record);                                // 0x00A4E420
    unsigned char EncodeEdgeByte(int blockA, int blockB,
                                 unsigned int lowBits);   // 0x00A4E4B0
    void EncodeFirstLevel(void *blockTable, std::vector<unsigned char> *bytes); // 0x00A4EFB0
    int EncodeSuperEntrance(MapAbstraction *map, std::vector<Block> *offsets, std::vector<unsigned char> *bytes,
                            int offset, int start, int superBlock, int index); // 0x00A4FF50
    void EncodeSuperLevel(MapAbstraction *map, std::vector<int> *counts, ECBase::ECDynArray<Block> *table,
                          std::vector<unsigned char> *bytes); // 0x00A50AC0
    int FindRegionCentreCell(int block, int label);           // 0x00A4E890
    int Half() const
    {
        return (blocksX + 1) / 2;
    }
    int FirstChildBlock(int superBlock);                  // 0x00A4E550
    void FloodFillRegion(int block, int cell, int label); // 0x00A4E620
    int LabelBlockRegions(int blockColumn, int blockRow); // 0x00A4EAC0
    MapAbstractionBuilder(Grid *grid, int blockSize);     // 0x00A51B40
    int ParentBlock(int block);                           // 0x00A4E5B0
    int ParentEntrance(void *offsets, std::vector<unsigned char> *bytes, unsigned int block,
                       int k);                            // 0x00A4EBD0: __thiscall (EncodeSuperEntrance 0x00A4FF50+0xEF
                                                          // loads ecx = this before the call; ret 0x10)
    int RemoveInteriorRegions(unsigned int col, int row); // 0x00A4F9A0
    void SetParentEntrance(const std::vector<Block> &offsets, std::vector<unsigned char> *bytes, unsigned int block, int k, int unused,
                           int value); // 0x00A4ECA0
    int SuperBlockCount();             // 0x00A4E580
    void WriteByte(unsigned int index, unsigned char value,
                   std::vector<unsigned char> *bytes); // 0x00A4EC30: __thiscall (SetParentEntrance 0x00A4ECA0
                                 // loads ecx = this before the call; ret 0xC)
    ~MapAbstractionBuilder();    // 0x00A48870

    struct EdgeRecord
    {
        unsigned int fromBlock;
        int fromRegion;
        unsigned int toBlock;
        int toRegion;
    };

    std::vector<int> counts;                     // +0x0
    std::vector<std::vector<int> > listB;        // +0x10
    std::vector<std::vector<EdgeRecord> > edges; // +0x20
    int blocksX;                                 // +0x30
    int blocksY;                                 // +0x34
    int blockSide;                               // +0x38
    int blockArea;                               // +0x3C
    int superBlockSide;                                   // +0x40
    Grid *gridPtr;                               // +0x44
};
} // namespace Pathfinding
typedef char
    Pathfinding__MapAbstractionBuilder_off_counts[offsetof(Pathfinding::MapAbstractionBuilder, counts) == 0x0 ? 1 : -1];
typedef char
    Pathfinding__MapAbstractionBuilder_off_listB[offsetof(Pathfinding::MapAbstractionBuilder, listB) == 0x10 ? 1 : -1];
typedef char
    Pathfinding__MapAbstractionBuilder_off_edges[offsetof(Pathfinding::MapAbstractionBuilder, edges) == 0x20 ? 1 : -1];
typedef char
    Pathfinding__MapAbstractionBuilder_off_blocksX[offsetof(Pathfinding::MapAbstractionBuilder, blocksX) == 0x30 ? 1
                                                                                                                 : -1];
typedef char
    Pathfinding__MapAbstractionBuilder_off_blocksY[offsetof(Pathfinding::MapAbstractionBuilder, blocksY) == 0x34 ? 1
                                                                                                                 : -1];
typedef char Pathfinding__MapAbstractionBuilder_off_blockSide
    [offsetof(Pathfinding::MapAbstractionBuilder, blockSide) == 0x38 ? 1 : -1];
typedef char Pathfinding__MapAbstractionBuilder_off_blockArea
    [offsetof(Pathfinding::MapAbstractionBuilder, blockArea) == 0x3C ? 1 : -1];
typedef char
    Pathfinding__MapAbstractionBuilder_off_superBlockSide[offsetof(Pathfinding::MapAbstractionBuilder, superBlockSide) == 0x40 ? 1 : -1];
typedef char
    Pathfinding__MapAbstractionBuilder_off_gridPtr[offsetof(Pathfinding::MapAbstractionBuilder, gridPtr) == 0x44 ? 1
                                                                                                                 : -1];
typedef char Pathfinding__MapAbstractionBuilder_size[sizeof(Pathfinding::MapAbstractionBuilder) == 0x48 ? 1 : -1];
