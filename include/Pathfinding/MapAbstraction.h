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
        return static_cast<int>(blocks.size()) == blockRows * blockColumns;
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
    void ToSub(int column, int row, int *outColumn, int *outRow)
    {
        *outColumn = (int)(column * 16.0 / (float)(blockSize + blockSize)),
        *outRow = (int)((float)row * 16.0 / (float)(blockSize + blockSize));
    }
    void ToSub2(int *v)
    {
        *v = (int)((*v * 16.0) / (float)(this->blockSize << 1));
    }
    void OverrideSuperEntrancePlace(int superBlock, int superEntrance, int column, int row);
    static MapAbstraction *Load(Gff4::StructReader *sr, Grid *grid);
    void Neighbours(int block, int k, std::vector<EdgeRef> *out);
    void SuperNeighbours(int block, int entrance, std::vector<EdgeRef> *out);
    int FloodFindRegion(int column, int row, int block);
    int RegionOfCell(int column, int row);
    int blockSize;
    int blockColumns;
    int blockRows;
    int wrapIndex;
    std::vector<Block> blocks;
    std::vector<unsigned char> memory;
    Grid *grid;
    std::vector<bool> floodVisited;
    std::vector<Pathfinding::SavedPlace> savedPlaces;
    std::vector<Pathfinding::SavedPlace> savedSuperPlaces;
};
} // namespace Pathfinding
