#pragma once
#include "Gff4/StructReader.h"
#include "Pathfinding/Grid.h"
#include <vector>

namespace Pathfinding
{
struct EdgeRef
{
    unsigned short block;    // +0x00
    unsigned short entrance; // +0x02
};

// Map one local coordinate to the four bits used by a super-block entrance.
inline int SuperCellCoordinate(float coordinate, float side)
{
    return static_cast<int>(coordinate * 16.0 / side);
}

struct SavedPlace
{
    unsigned int index;
    int entrance;
    unsigned char place;
};

struct Block
{
    unsigned short offset;
    unsigned char entranceCount;
    unsigned char unk3;
};
struct FloodBits
{
    int bitCount;
    std::vector<unsigned int> words;
    FloodBits() : bitCount(0)
    {
    }
};
class MapAbstraction
{
  public:
    ~MapAbstraction() throw();
    int HasSecondLevel();
    inline bool IsRoot()
    {
        const int count = blocks.size();
        return count == blockRows * blockColumns;
    }
    int BlockOfCell(int column, int row);
    int SuperBlockCells();
    int EntranceCount(int block);
    int ParentBlock(int block);
    unsigned int GetMaskWordCount();
    unsigned int BlockOffset(unsigned int index);
    void EntranceCell(int block, int entrance, int *outColumn, int *outRow);
    int ParentEntrance(int block, int k);
    void SuperEntranceCell(int block, int entrance, int *outColumn, int *outRow);
    void FindChildEntrance(int superBlock, int superEntrance, int *outBlock, int *outEntrance);
    int EdgesEnd(int block, int offset);
    int EdgesBegin(unsigned int index, unsigned int count);
    void RestoreEntrancePlaces();
    void RestoreSuperEntrancePlaces();
    MapAbstraction(Grid *grid, int sectorSize, const std::vector<Block> &sectors,
                   const std::vector<unsigned char> &memory);
    MapAbstraction(Grid *g, int sectorSize, const Block *sectors, unsigned int sectorCount, const unsigned char *bytes,
                   unsigned int byteCount);
    void OverrideEntrancePlace(int block, int entrance, int column, int row);
    void OverrideSuperEntrancePlace(int superBlock, int superEntrance, int column, int row);
    static MapAbstraction *Load(Gff4::StructReader *sr, Grid *grid);
    void Neighbours(int block, int k, std::vector<EdgeRef> *out);
    void SuperNeighbours(int block, int entrance, std::vector<EdgeRef> *out);
    int FloodFindRegion(int column, int row, int block);
    int RegionOfCell(int column, int row);
    int blockSize;
    int blockColumns;
    int blockRows;
    unsigned int wrapIndex; // First block after the 16-bit offset wraps.
    std::vector<Block> blocks;
    std::vector<unsigned char> memory;
    Grid *grid;
    std::vector<bool> floodVisited;
    std::vector<Pathfinding::SavedPlace> savedPlaces;
    std::vector<Pathfinding::SavedPlace> savedSuperPlaces;
};
} // namespace Pathfinding
