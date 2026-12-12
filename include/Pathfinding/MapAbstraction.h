#pragma once
#include <string.h>
#include "Gff4/StructReader.h"
#include "Pathfinding/Grid.h"
#include <vector>
#include <utility>
struct SuperPair
{
    unsigned short hi;
    unsigned short lo;
};
namespace Pathfinding
{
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
    MapAbstraction(const Grid *g, int bs, const Block *b, unsigned int n, const unsigned char *m, unsigned int mn);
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
    static MapAbstraction *Load(Gff4::StructReader *sr, Grid *param2);
    unsigned int EdgesEnd(unsigned int index, unsigned int count);
    void Neighbours(int block, int k, std::vector<std::pair<unsigned short, unsigned short> > *out);
    void SuperNeighbours(int block, int entrance, std::vector<SuperPair> *out);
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
