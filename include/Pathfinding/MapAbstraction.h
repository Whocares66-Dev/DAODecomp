#pragma once
#include <string.h>
#include "Gff4/StructReader.h"
#include <vector>
#include <utility>
struct Word { unsigned int x; };
struct SuperPair { unsigned short hi; unsigned short lo; };
namespace Pathfinding { struct SavedPlace { unsigned int index; int entrance; unsigned char place; }; }
// Inspect VC8 vector storage where the matched routines operate on its pointers.
// The allocator occupies the first word; elements follow at +4.
namespace Pathfinding {
template<class T> struct VectorStorage {
    void* allocator;
    T* first;
    T* last;
    T* end;
};
template<class T> __forceinline VectorStorage<T>& Storage(std::vector<T>& v) {
    return reinterpret_cast<VectorStorage<T>&>(v);
}
template<class T> __forceinline const VectorStorage<T>& Storage(const std::vector<T>& v) {
    return reinterpret_cast<const VectorStorage<T>&>(v);
}
}
namespace Pathfinding {
class MapAbstraction;
struct Grid {
    int pad[8];
    union { int width; int columns; };
    union { int height; int rows; };
    char pad28[0x14];
    unsigned char* cells;
    short* heights;
    unsigned char* soundData;
    unsigned char* lightSubsets8;
    unsigned short* lightSubsets16;
    int lightSubsetShift;
    MapAbstraction* abstraction;  // +0x54
    bool ownsArrays;
    ~Grid();
    void SetAbstraction(void* mapAbstraction);
    unsigned char CellKind(int, int);
    int CellCounter(int, int);
    int CellRingCounter(int, int);
    bool CanStepOnto(unsigned int, unsigned int);
    int ColumnOfPoint(float*);
    int RowOfPoint(float*);
};
struct Block { unsigned short offset; unsigned char entranceCount; unsigned char unk3; };
struct FloodBits { int bitCount; std::vector<unsigned int> words; FloodBits() : bitCount(0) {} };
class MapAbstraction {
public:
    ~MapAbstraction() throw();
    int HasSecondLevel();
    __forceinline bool IsRoot() { return (Storage(blocks).first == 0 ? 0 : Storage(blocks).last - Storage(blocks).first) == blockRows * blockColumns; }
    void Neighbours(int, int, std::vector<std::pair<unsigned short, unsigned short> >*);
    void Free();
    int BlockOfCell(int column, int row);
    int SuperBlockCells();
    int EntranceCount(int block);
    int ParentBlock(int block);
    unsigned int GetMaskWordCount();
    unsigned int BlockOffset(unsigned int index);
    void EntranceCell(int block, int entrance, int* outColumn, int* outRow);
    int ParentEntrance(int block, int k);
    void SuperEntranceCell(int block, int entrance, int* outColumn, int* outRow);
    void FindChildEntrance(int superBlock, int superEntrance, int* outBlock, int* outEntrance);
    int EdgesEnd(int block, int offset);
    int EdgesBegin(unsigned int index, unsigned int count);
    void RestoreEntrancePlaces();
    void RestoreSuperEntrancePlaces();
    MapAbstraction(Grid* grid, int sectorSize, const std::vector<void*>& sectors, const std::vector<unsigned char>& memory);
    MapAbstraction(const Grid* g, int bs, const Block* b, unsigned int n, const unsigned char* m, unsigned int mn);
    void OverrideEntrancePlace(int block, int entrance, int column, int row);
    void ToSub(int column, int row, int* outColumn, int* outRow) {
        *outColumn = (int)(column * 16.0 / (float)(unk0 + unk0)),
        *outRow = (int)((float)row * 16.0 / (float)(unk0 + unk0));
    }
    void ToSub2(int* v) { *v = (int)((*v * 16.0) / (float)(this->blockSize << 1)); }
    void OverrideSuperEntrancePlace(int superBlock, int superEntrance, int column, int row);
    MapAbstraction(Grid* grid, int sectorSize, void* const* blocks, unsigned int blockCount, const unsigned char* memory, unsigned int memorySize);
    static MapAbstraction* Load(Gff4::StructReader* sr, Grid* param2);
    unsigned int EdgesEnd(unsigned int index, unsigned int count);
    void Neighbours(int block, int k, std::vector<unsigned int>* volatile out);
    void SuperNeighbours(int block, int entrance, std::vector<SuperPair>* out);
    int FloodFindRegion(int column, int row, int block);
    int RegionOfCell(int column, int row);
    union { int blockSize; int unk0; };
    int blockColumns;
    int blockRows;
    union { int wrapIndex; int unkC; };
    std::vector<Block> blocks;
    std::vector<unsigned char> memory;
    const Grid* grid;
    FloodBits floodVisited;
    std::vector<Pathfinding::SavedPlace> savedPlaces;
    std::vector<Pathfinding::SavedPlace> savedSuperPlaces;
};
}

