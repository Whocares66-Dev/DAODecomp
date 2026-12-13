// The original translation unit of the object 0x00A49C70..0x00A4BAA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AIPCH.h"
#include "Pathfinding/MapAbstraction.h"
#include "Pathfinding/AbstractSearch.h"
#include "Gff4/FieldIds.h"
#include "Gff4/ListReader.h"
#include <deque>
#include <new>
#include <string.h>

using namespace Pathfinding;

// From src/AI/0x00A49C70_Pathfinding_MapAbstraction_BlockOfCell.cpp
// FUNCTION: 0x00A49C70
int Pathfinding::MapAbstraction::BlockOfCell(int column, int row)
{
    if (column >= 0 && row >= 0 && column < grid->columns && row < grid->rows)
    {
        return column / blockSize + (row / blockSize) * blockColumns;
    }
    return -1;
}

// From src/AI/0x00A49CB0_Pathfinding_MapAbstraction_SuperBlockCells.cpp
// FUNCTION: 0x00A49CB0
int Pathfinding::MapAbstraction::SuperBlockCells()
{
    return blockSize + blockSize;
}

// From src/AI/0x00A49CC0_Pathfinding_MapAbstraction_EntranceCount.cpp
// FUNCTION: 0x00A49CC0
int Pathfinding::MapAbstraction::EntranceCount(int block)
{
    if (block >= 0 && block < blockRows * blockColumns)
    {
        return blocks[block].entranceCount;
    }
    return -1;
}

// From src/AI/0x00A49D10_Pathfinding_MapAbstraction_ParentBlock.cpp
// FUNCTION: 0x00A49D10
int MapAbstraction::ParentBlock(int block)
{
    if (IsRoot())
    {
        return -1;
    }
    int col = block % blockColumns;
    int row = block / blockColumns;
    return col / 2 + ((blockColumns + 1) / 2) * (row / 2);
}

// From src/AI/0x00A49D70_Pathfinding_MapAbstraction_GetMaskWordCount.cpp
// FUNCTION: 0x00A49D70
unsigned int Pathfinding::MapAbstraction::GetMaskWordCount()
{
    if (IsRoot())
    {
        return 0;
    }
    return ((blockColumns + 1) / 2) * ((blockRows - 1) / 2) + 1 + (blockColumns - 1) / 2;
}

// From src/AI/0x00A49DC0_Pathfinding_MapAbstraction_BlockOffset.cpp
// FUNCTION: 0x00A49DC0
unsigned int Pathfinding::MapAbstraction::BlockOffset(unsigned int index)
{
    unsigned int result = blocks[index].offset;
    if (index >= wrapIndex)
    {
        result += 0x10000;
    }
    return result;
}

// From src/AI/0x00A49E30_Pathfinding_MapAbstraction_EntranceCell.cpp
// FUNCTION: 0x00A49E30
void Pathfinding::MapAbstraction::EntranceCell(int block, int entrance, int *outColumn, int *outRow)
{
    if (block >= 0 && block < blockRows * blockColumns)
    {
        if (entrance < blocks[block].entranceCount)
        {
            unsigned int off = BlockOffset(block) + entrance * 2;
            int cell = memory[off];
            *outColumn = (block % blockColumns) * blockSize + cell % blockSize;
            *outRow = (block / blockColumns) * blockSize + cell / blockSize;
            return;
        }
    }
    *outColumn = -1;
    *outRow = -1;
}

// From src/AI/0x00A49F00_Pathfinding_MapAbstraction_ParentEntrance.cpp
// FUNCTION: 0x00A49F00
int Pathfinding::MapAbstraction::ParentEntrance(int block, int k)
{
    if (block != -1)
    {
        if (!IsRoot())
        {
            unsigned int idx = BlockOffset(block) - k - 1;
            return memory[idx];
        }
    }
    return -1;
}

// From src/AI/0x00A49F70_Pathfinding_MapAbstraction_SuperEntranceCell.cpp
// FUNCTION: 0x00A49F70
void Pathfinding::MapAbstraction::SuperEntranceCell(int block, int entrance, int *outColumn, int *outRow)
{
    int index = blockRows * blockColumns + block;
    int count = static_cast<int>(blocks.size());
    if (index >= count)
    {
        *outRow = 0;
        *outColumn = 0;
        return;
    }
    int superColumns = (blockColumns + 1) / 2;
    int twice = entrance * 2;
    unsigned int idx1 = BlockOffset(index) + twice;
    *outColumn = memory[idx1] >> 4;
    unsigned int idx2 = BlockOffset(index) + twice;
    *outRow = memory[idx2] & 0xf;
    int blockColumn = block % superColumns;
    int blockRow = block / superColumns;
    int localColumn = (SuperBlockCells() * *outColumn) / 16;
    *outColumn = localColumn + SuperBlockCells() * blockColumn;
    int localRow = (SuperBlockCells() * *outRow) / 16;
    *outRow = localRow + SuperBlockCells() * blockRow;
}

// From src/AI/0x00A4A080_Pathfinding_MapAbstraction_FindChildEntrance.cpp
// FUNCTION: 0x00A4A080
void Pathfinding::MapAbstraction::FindChildEntrance(int superBlock, int superEntrance, int *outBlock, int *outEntrance)
{
    int base = (blockColumns * (superBlock / ((blockColumns + 1) / 2)) + superBlock % ((blockColumns + 1) / 2)) * 2;
    int offsets[4] = {0, blockColumns, 1, blockColumns + 1};
    int count = 4;
    if (blockColumns % 2 == 1 && *outBlock % blockColumns == blockColumns - 1)
    {
        count = 2;
    }
    for (int i = 0; i < count; ++i)
    {
        for (int k = 0; k < EntranceCount(offsets[i] + base); ++k)
        {
            if (ParentEntrance(offsets[i] + base, k) == superEntrance)
            {
                *outBlock = offsets[i] + base;
                *outEntrance = k;
                return;
            }
        }
    }
    *outBlock = -1;
    *outEntrance = -1;
}

// From src/AI/0x00A4A190_Pathfinding_MapAbstraction_EdgesEnd.cpp
// FUNCTION: 0x00A4A190
int MapAbstraction::EdgesEnd(int block, int offset)
{
    return memory[BlockOffset(block) + 1 + offset * 2];
}

// From src/AI/0x00A4A1D0_Pathfinding_MapAbstraction_EdgesBegin.cpp
// FUNCTION: 0x00A4A1D0
int MapAbstraction::EdgesBegin(unsigned int index, unsigned int count)
{
    if (count == 0)
    {
        return 0;
    }
    unsigned int pos = BlockOffset(index) + count * 2 - 1;
    return memory[pos];
}

// From src/AI/0x00A4A260_Pathfinding_MapAbstraction_RestoreEntrancePlaces.cpp
// FUNCTION: 0x00A4A260
void Pathfinding::MapAbstraction::RestoreEntrancePlaces()
{
    while (!savedPlaces.empty())
    {
        unsigned int idx = savedPlaces.size() - 1;
        memory[BlockOffset(savedPlaces[idx].index) + savedPlaces[idx].entrance * 2] = savedPlaces[idx].place;
        savedPlaces.pop_back();
    }
}

// From
// src/AI/0x00A4A3B0_Pathfinding_MapAbstraction_RestoreSuperEntrancePlaces.cpp
// FUNCTION: 0x00A4A3B0
void Pathfinding::MapAbstraction::RestoreSuperEntrancePlaces()
{
    while (!savedSuperPlaces.empty())
    {
        unsigned int idx = savedSuperPlaces.size() - 1;
        memory[BlockOffset(savedSuperPlaces[idx].index) + savedSuperPlaces[idx].entrance * 2] =
            savedSuperPlaces[idx].place;
        savedSuperPlaces.pop_back();
    }
}

// From src/AI/0x00A4A540_Pathfinding_MapAbstraction_MapAbstraction.cpp
// FUNCTION: 0x00A4A540
Pathfinding::MapAbstraction::MapAbstraction(Grid *g, int sectorSize, const std::vector<Block> &sectors,
                                            const std::vector<unsigned char> &mem)
    : blockSize(sectorSize), grid(g)
{
    blockColumns = (g->columns - 1 + sectorSize) / sectorSize;
    blockRows = (g->rows - 1 + sectorSize) / sectorSize;
    blocks = sectors;
    memory = mem;
    wrapIndex = 0x7fffffff;
    for (unsigned i = 1; i < blocks.size(); ++i)
    {
        if (blocks[i].offset < blocks[i - 1].offset)
        {
            wrapIndex = i;
            break;
        }
    }
}

// From src/AI/0x00A4A690_Pathfinding_MapAbstraction_MapAbstraction.cpp
// FUNCTION: 0x00A4A690
Pathfinding::MapAbstraction::MapAbstraction(Grid *g, int sectorSize, const Block *sectors, unsigned int sectorCount,
                                            const unsigned char *bytes, unsigned int byteCount)
    : blockSize(sectorSize), grid(g)
{
    blockColumns = (g->columns + sectorSize - 1) / sectorSize;
    blockRows = (g->rows + sectorSize - 1) / sectorSize;
    blocks.resize(sectorCount);
    memcpy(&blocks[0], sectors, sectorCount * sizeof(Block));
    memory.resize(byteCount);
    memcpy(&memory[0], bytes, byteCount);
    wrapIndex = 0x7fffffff;
    for (unsigned int i = 1; i < blocks.size(); ++i)
    {
        if (blocks[i].offset < blocks[i - 1].offset)
        {
            wrapIndex = i;
            break;
        }
    }
}

// From src/AI/0x00A4A840_Pathfinding_MapAbstraction_OverrideEntrancePlace.cpp
// FUNCTION: 0x00A4A840
void Pathfinding::MapAbstraction::OverrideEntrancePlace(int block, int entrance, int column, int row)
{
    Pathfinding::SavedPlace place;
    place.index = block;
    place.entrance = entrance;
    place.place = memory[BlockOffset(block) + entrance * 2];
    memory[BlockOffset(block) + entrance * 2] =
        static_cast<unsigned char>(row % blockSize * blockSize + column % blockSize);
    savedPlaces.push_back(place);
}

// From
// src/AI/0x00A4A8E0_Pathfinding_MapAbstraction_OverrideSuperEntrancePlace.cpp
// FUNCTION: 0x00A4A8E0
void Pathfinding::MapAbstraction::OverrideSuperEntrancePlace(int superBlock, int superEntrance, int column, int row)
{
    unsigned int index = blockRows * blockColumns + superBlock;
    Pathfinding::SavedPlace place;
    place.index = index;
    place.entrance = superEntrance;
    const int entranceOffset = superEntrance * 2;
    place.place = memory[BlockOffset(index) + entranceOffset];
    savedSuperPlaces.push_back(place);

    const int superColumns = (blockColumns + 1) / 2;
    const int superRow = superBlock / superColumns;
    const int superColumn = superBlock % superColumns;
    column -= superColumn * (blockSize + blockSize);
    row -= superRow * (blockSize + blockSize);
    // Each coordinate occupies four bits of the packed entrance cell.
    column = static_cast<int>(column * 16.0 / static_cast<float>(blockSize + blockSize));
    row = static_cast<int>(static_cast<float>(row) * 16.0 / static_cast<float>(blockSize + blockSize));
    memory[BlockOffset(index) + entranceOffset] = static_cast<unsigned char>((row & 0xf) | (column << 4));
}

// From src/AI/0x00A4A9F0_Pathfinding_MapAbstraction_Load.cpp
// FUNCTION: 0x00A4A9F0
Pathfinding::MapAbstraction *Pathfinding::MapAbstraction::Load(Gff4::StructReader *sr, Grid *grid)
{
    typedef Gff4::StructReader::ListPointer ListPointer;
    // GOG reuses one slot for the memory list, the sector reader and finally the sector count.
    Gff4::ListReader storage;
    ListPointer *memoryList = new (&storage) ListPointer;
    sr->MakeListReader(memoryList, FindField(*sr, Gff4::FieldId::AreaGridAbstractMemory));
    if (!memoryList->data)
        return 0;
    const unsigned int offset = memoryList->offset;
    if (offset == ~0u)
        return 0;
    const char *__restrict base = memoryList->data;

    Gff4::ListReader *list = new (&storage) Gff4::ListReader;
    sr->ReadList(list, FindField(*sr, Gff4::FieldId::AreaGridAbstractSectors));
    const char *sectors = static_cast<const char *>(list->base);
    if (!sectors)
        return 0;
    const unsigned char *memory = ListPointer::EntriesAt<unsigned char>(base, offset);
    const unsigned int memorySize = *ListPointer::HeaderAt(base, offset);
    const unsigned int &sectorCount = *new (&storage) unsigned int(*ListPointer::HeaderAt(sectors, 0));
    const Block *blocks = ListPointer::EntriesAt<Block>(sectors, 0);

    unsigned int defaultSize = 0x10;
    Gff4::Field *field = FindField(*sr, Gff4::FieldId::AreaGridAbstractSectorSize);
    const unsigned int sectorSize = sr->ReadDword(field, &defaultSize);
    return new MapAbstraction(grid, sectorSize, blocks, sectorCount, memory, memorySize);
}

// FUNCTION: 0x00A4AB30
Pathfinding::AStarSearch::~AStarSearch() throw()
{
}

static inline void AppendNeighbour(std::vector<EdgeRef> *out, EdgeRef &entry, int block)
{
    entry.block = static_cast<unsigned short>(block);
    out->push_back(entry);
}

// From src/AI/0x00A4AB80_Pathfinding_MapAbstraction_Neighbours.cpp
// FUNCTION: 0x00A4AB80
void Pathfinding::MapAbstraction::Neighbours(int block, int k, std::vector<EdgeRef> *out)
{
    out->resize(0, EdgeRef());
    if (block < 0 || block >= blockRows * blockColumns)
    {
        return;
    }
    if (k >= blocks[block].entranceCount)
    {
        return;
    }
    unsigned int end = EdgesEnd(block, k);
    unsigned int i = EdgesBegin(block, k);
    for (; i < end; ++i)
    {
        unsigned int off = BlockOffset(block) + i + blocks[block].entranceCount * 2;
        const unsigned char edge = memory[off];
        EdgeRef entry;
        entry.entrance = static_cast<signed char>(edge & 0x1f);
        switch (edge >> 5)
        {
        case 0:
            AppendNeighbour(out, entry, block - blockColumns);
            break;
        case 1:
            AppendNeighbour(out, entry, block + 1);
            break;
        case 2:
            AppendNeighbour(out, entry, block + blockColumns);
            break;
        case 3:
            AppendNeighbour(out, entry, block - 1);
            break;
        case 7:
            AppendNeighbour(out, entry, block - blockColumns - 1);
            break;
        case 4:
            AppendNeighbour(out, entry, block - blockColumns + 1);
            break;
        case 5:
            AppendNeighbour(out, entry, block + blockColumns + 1);
            break;
        case 6:
            AppendNeighbour(out, entry, block + blockColumns - 1);
            break;
        default:
            continue;
        }
    }
}

// From src/AI/0x00A4AD70_Pathfinding_MapAbstraction_SuperNeighbours.cpp
// FUNCTION: 0x00A4AD70
void Pathfinding::MapAbstraction::SuperNeighbours(int block, int entrance, std::vector<EdgeRef> *out)
{
    int index = blockColumns * blockRows + block;
    out->resize(0, EdgeRef());
    if (index < blockColumns * blockRows || index >= static_cast<int>(blocks.size()) ||
        entrance >= blocks[index].entranceCount)
        return;
    unsigned int end = EdgesEnd(index, entrance);
    unsigned int begin = EdgesBegin(index, entrance);
    int superColumns = (blockColumns + 1) / 2;
    for (; begin < end; ++begin)
    {
        const Block &blockData = blocks[index];
        unsigned int off = BlockOffset(index) + begin + blockData.entranceCount * 2;
        const unsigned char edge = memory[off];
        EdgeRef entry;
        entry.entrance = static_cast<signed char>(edge & 0x1f);
        switch (edge >> 5)
        {
        case 0:
            AppendNeighbour(out, entry, block - superColumns);
            break;
        case 1:
            AppendNeighbour(out, entry, block + 1);
            break;
        case 2:
            AppendNeighbour(out, entry, block + superColumns);
            break;
        case 3:
            AppendNeighbour(out, entry, block - 1);
            break;
        case 7:
            AppendNeighbour(out, entry, block - (superColumns + 1));
            break;
        case 4:
            AppendNeighbour(out, entry, block + 1 - superColumns);
            break;
        case 5:
            AppendNeighbour(out, entry, block + superColumns + 1);
            break;
        case 6:
            AppendNeighbour(out, entry, block + superColumns - 1);
            break;
        default:
            break;
        }
    }
}

// FUNCTION: 0x00A4B190
int Pathfinding::MapAbstraction::FloodFindRegion(int column, int row, int block)
{
    if (!grid->IsWalkableCell(row, column))
    {
        return -1;
    }

    floodVisited.clear();
    floodVisited.resize(blockSize * blockSize);

    int colBase = (column / blockSize) * blockSize;
    int rowBase = (row / blockSize) * blockSize;
    unsigned int start = (row % blockSize) * blockSize + (column % blockSize);

    std::deque<unsigned int> queue;
    queue.push_back(start);
    floodVisited[start] = true;

    // CanStepCoarse returns an int, but the four step tests use only AL.
    while (!queue.empty())
    {
        const int cur = static_cast<int>(queue.front());
        queue.pop_front();

        for (int i = 0; i < EntranceCount(block); ++i)
        {
            if (cur == memory[BlockOffset(block) + i * 2])
            {
                unsigned int end = EdgesEnd(block, i);
                unsigned int begin = EdgesBegin(block, i);
                if (end - begin > 1)
                {
                    return i;
                }
                if (end - begin == 1)
                {
                    std::vector<EdgeRef> neighbours;
                    Neighbours(block, i, &neighbours);
                    unsigned int neighbourEnd = EdgesEnd(neighbours[0].block, neighbours[0].entrance);
                    unsigned int neighbourBegin = EdgesBegin(neighbours[0].block, neighbours[0].entrance);
                    if (neighbourEnd - neighbourBegin > 1)
                    {
                        return i;
                    }
                }
            }
        }

        if (cur + blockSize < blockSize * blockSize && !floodVisited[cur + blockSize] &&
            static_cast<unsigned char>(grid->CanStepCoarse(rowBase + cur / blockSize, colBase + cur % blockSize,
                                                           rowBase + cur / blockSize + 1, colBase + cur % blockSize)) !=
                0)
        {
            queue.push_back(cur + blockSize);
            floodVisited[cur + blockSize] = true;
        }

        if (cur - blockSize >= 0 && !floodVisited[cur - blockSize] &&
            static_cast<unsigned char>(grid->CanStepCoarse(rowBase + cur / blockSize, colBase + cur % blockSize,
                                                           rowBase + cur / blockSize - 1, colBase + cur % blockSize)) !=
                0)
        {
            queue.push_back(cur - blockSize);
            floodVisited[cur - blockSize] = true;
        }

        if (cur % blockSize > 0 && !floodVisited[cur - 1] &&
            static_cast<unsigned char>(grid->CanStepCoarse(rowBase + cur / blockSize, colBase + cur % blockSize,
                                                           rowBase + cur / blockSize, colBase + cur % blockSize - 1)) !=
                0)
        {
            int left = cur - 1;
            queue.push_back(left);
            floodVisited[cur - 1] = true;
        }

        if (cur % blockSize < blockSize - 1 && !floodVisited[cur + 1] &&
            static_cast<unsigned char>(grid->CanStepCoarse(rowBase + cur / blockSize, colBase + cur % blockSize,
                                                           rowBase + cur / blockSize, colBase + cur % blockSize + 1)) !=
                0)
        {
            queue.push_back(cur + 1);
            floodVisited[cur + 1] = true;
        }
    }

    return -1;
}

// From src/AI/0x00A4BA20_Pathfinding_MapAbstraction_RegionOfCell.cpp
// FUNCTION: 0x00A4BA20
int MapAbstraction::RegionOfCell(int column, int row)
{
    int block = BlockOfCell(column, row);
    int count = EntranceCount(block);
    switch (count)
    {
    case -1:
    case 0:
        return -1;
    case 1:
        return 0;
    }
    return FloodFindRegion(column, row, block);
}
