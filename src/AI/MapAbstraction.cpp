// The original translation unit of the object 0x00A49C70..0x00A4BAA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AIPCH.h"
#include "Pathfinding/MapAbstraction.h"
#include "Pathfinding/AbstractSearch.h"
#include "Gff4/FieldIds.h"
#include "Gff4/ListReader.h"
#include <deque>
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
    int size = static_cast<int>(blocks.size());
    if (size == blockRows * blockColumns)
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
    int size = static_cast<int>(blocks.size());
    if (size == blockColumns * blockRows)
    {
        return 0;
    }
    return (unsigned int)(((blockColumns + 1) / 2) * ((blockRows - 1) / 2) + 1 + (blockColumns - 1) / 2);
}

// From src/AI/0x00A49DC0_Pathfinding_MapAbstraction_BlockOffset.cpp
// FUNCTION: 0x00A49DC0
unsigned int Pathfinding::MapAbstraction::BlockOffset(unsigned int index)
{
    unsigned int result = blocks[index].offset;
    if (index >= (unsigned int)wrapIndex)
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
            int off = (int)BlockOffset((unsigned int)block) + entrance * 2;
            int v = memory[(unsigned int)off];
            *outColumn = (block % blockColumns) * blockSize + v % blockSize;
            *outRow = (block / blockColumns) * blockSize + v / blockSize;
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
        int size = static_cast<int>(blocks.size());
        if (size != blockRows * blockColumns)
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
    int half = (blockColumns + 1) / 2;
    int twice = entrance * 2;
    unsigned int idx1 = BlockOffset(index) + twice;
    *outColumn = (int)memory[idx1] >> 4;
    unsigned int idx2 = BlockOffset(index) + twice;
    *outRow = memory[idx2] & 0xf;
    int rem = block % half;
    int quot = block / half;
    int c1 = SuperBlockCells();
    int v = (c1 * *outColumn) / 16;
    int c2 = SuperBlockCells();
    *outColumn = v + c2 * rem;
    int c3 = SuperBlockCells();
    int w = (c3 * *outRow) / 16;
    int c4 = SuperBlockCells();
    *outRow = w + c4 * quot;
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
    int idx = (int)(BlockOffset(block) + 1 + offset * 2);
    unsigned char b = memory[idx];
    return b;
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
    memory[BlockOffset(block) + entrance * 2] = (unsigned char)(row % blockSize * blockSize + column % blockSize);
    savedPlaces.push_back(place);
}

// From
// src/AI/0x00A4A8E0_Pathfinding_MapAbstraction_OverrideSuperEntrancePlace.cpp
// FUNCTION: 0x00A4A8E0
void Pathfinding::MapAbstraction::OverrideSuperEntrancePlace(int superBlock, int superEntrance, int column, int row)
{
    unsigned int index = blockRows * blockColumns + superBlock;
    Pathfinding::SavedPlace b;
    b.index = index;
    b.entrance = superEntrance;
    int twice = superEntrance * 2;
    b.place = memory[BlockOffset(index) + twice];
    savedSuperPlaces.push_back(b);

    int half = (blockColumns + 1) / 2;
    int q = superBlock / half;
    int r = superBlock % half;
    column -= r * (blockSize + blockSize);
    row -= q * (blockSize + blockSize);
    ToSub(column, row, &column, &row);
    memory[BlockOffset(index) + twice] = (unsigned char)((row & 0xf) | (column << 4));
}

// From src/AI/0x00A4A9F0_Pathfinding_MapAbstraction_Load.cpp
// FUNCTION: 0x00A4A9F0
Pathfinding::MapAbstraction *Pathfinding::MapAbstraction::Load(Gff4::StructReader *sr, Grid *grid)
{
    unsigned int sectorSize;
    // One slot serves both reads: the ListPointer from MakeListReader occupies the first 8 bytes of the ListReader that
    // ReadList then fills (ListReader has a constructor, so the two cannot share a union).
    Gff4::ListReader list;
    Gff4::StructReader::ListPointer &memoryList = *(Gff4::StructReader::ListPointer *)&list;
    sr->MakeListReader(&memoryList, FindField(*sr, Gff4::FieldId::AreaGridAbstractMemory));
    if (memoryList.data)
    {
        const unsigned offset = memoryList.offset;
        if (offset != ~0u)
        {
            char *__restrict base = memoryList.data;
            sr->ReadList(&list, FindField(*sr, Gff4::FieldId::AreaGridAbstractSectors));
            if (list.first != 0)
            {
                const char *sectors = static_cast<const char *>(list.base);
                const char *listBytes = base;
                const unsigned char *memory =
                    Gff4::StructReader::ListPointer::EntriesAt<unsigned char>(listBytes, offset);
                unsigned int memorySize = *Gff4::StructReader::ListPointer::HeaderAt(listBytes, offset);
                list.listAddress = *list.first;
                const Block *blocks = Gff4::StructReader::ListPointer::EntriesAt<Block>(sectors, 0);
                {
                    unsigned int defaultSize = 0x10;
                    Gff4::Field *field = FindField(*sr, Gff4::FieldId::AreaGridAbstractSectorSize);
                    sectorSize = sr->ReadDword(field, &defaultSize);
                }
                return new MapAbstraction(grid, sectorSize, blocks, list.listAddress, memory, memorySize);
            }
        }
    }
    return 0;
}

// FUNCTION: 0x00A4AB30
Pathfinding::AStarSearch::~AStarSearch() throw()
{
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
            entry.block = static_cast<unsigned short>(block - blockColumns);
            out->push_back(entry);
            break;
        case 1:
            entry.block = static_cast<unsigned short>(block + 1);
            out->push_back(entry);
            break;
        case 2:
            entry.block = static_cast<unsigned short>(block + blockColumns);
            out->push_back(entry);
            break;
        case 3:
            entry.block = static_cast<unsigned short>(block - 1);
            out->push_back(entry);
            break;
        case 7:
            entry.block = static_cast<unsigned short>(block - blockColumns - 1);
            out->push_back(entry);
            break;
        case 4:
            entry.block = static_cast<unsigned short>(block - blockColumns + 1);
            out->push_back(entry);
            break;
        case 5:
            entry.block = static_cast<unsigned short>(block + blockColumns + 1);
            out->push_back(entry);
            break;
        case 6:
            entry.block = static_cast<unsigned short>(block + blockColumns - 1);
            out->push_back(entry);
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
    if (index >= blockColumns * blockRows)
    {
        if (index < static_cast<int>(blocks.size()))
        {
            if (entrance < blocks[index].entranceCount)
            {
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
                        entry.block = static_cast<unsigned short>(block - superColumns);
                        out->push_back(entry);
                        break;
                    case 1:
                        entry.block = static_cast<unsigned short>(block + 1);
                        out->push_back(entry);
                        break;
                    case 2:
                        entry.block = static_cast<unsigned short>(block + superColumns);
                        out->push_back(entry);
                        break;
                    case 3:
                        entry.block = static_cast<unsigned short>(block - 1);
                        out->push_back(entry);
                        break;
                    case 7:
                        entry.block = static_cast<unsigned short>(block - (superColumns + 1));
                        out->push_back(entry);
                        break;
                    case 4:
                        entry.block = static_cast<unsigned short>(block + 1 - superColumns);
                        out->push_back(entry);
                        break;
                    case 5:
                        entry.block = static_cast<unsigned short>(block + superColumns + 1);
                        out->push_back(entry);
                        break;
                    case 6:
                        entry.block = static_cast<unsigned short>(block + superColumns - 1);
                        out->push_back(entry);
                        break;
                    default:
                        break;
                    }
                }
            }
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

    int col0 = (column / blockSize) * blockSize;
    int row0 = (row / blockSize) * blockSize;
    unsigned int start = (row % blockSize) * blockSize + (column % blockSize);

    std::deque<unsigned int> queue;
    queue.push_back(start);
    floodVisited[start] = true;

    int left;
    while (!queue.empty())
    {
        unsigned int cur = queue.front();
        queue.pop_front();

        for (int i = 0; i < EntranceCount(block); ++i)
        {
            if (cur == (unsigned int)memory[BlockOffset(block) + i * 2])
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
                    unsigned int nend = EdgesEnd(neighbours[0].block, neighbours[0].entrance);
                    unsigned int nbegin = EdgesBegin(neighbours[0].block, neighbours[0].entrance);
                    if (nend - nbegin > 1)
                    {
                        return i;
                    }
                }
            }
        }

        if ((int)cur + blockSize < blockSize * blockSize && !floodVisited[(int)cur + blockSize] &&
            (unsigned char)grid->CanStepCoarse(
                row0 + (int)cur / blockSize, col0 + (int)cur % blockSize, row0 + (int)cur / blockSize + 1,
                col0 + (int)cur % blockSize) != 0)
        {
            queue.push_back((int)cur + blockSize);
            floodVisited[(int)cur + blockSize] = true;
        }

        if ((int)cur - blockSize >= 0 && !floodVisited[(int)cur - blockSize] &&
            (unsigned char)grid->CanStepCoarse(
                row0 + (int)cur / blockSize, col0 + (int)cur % blockSize, row0 + (int)cur / blockSize - 1,
                col0 + (int)cur % blockSize) != 0)
        {
            queue.push_back((int)cur - blockSize);
            floodVisited[(int)cur - blockSize] = true;
        }

        if ((int)cur % blockSize > 0 && !floodVisited[(int)cur - 1] &&
            (unsigned char)grid->CanStepCoarse(
                row0 + (int)cur / blockSize, col0 + (int)cur % blockSize, row0 + (int)cur / blockSize,
                col0 + (int)cur % blockSize - 1) != 0)
        {
            queue.push_back(left = (int)cur - 1);
            floodVisited[(int)cur - 1] = true;
        }

        if ((int)cur % blockSize < blockSize - 1 && !floodVisited[(int)cur + 1] &&
            (unsigned char)grid->CanStepCoarse(
                row0 + (int)cur / blockSize, col0 + (int)cur % blockSize, row0 + (int)cur / blockSize,
                col0 + (int)cur % blockSize + 1) != 0)
        {
            queue.push_back((int)cur + 1);
            floodVisited[(int)cur + 1] = true;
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
    if (count >= -1)
    {
        if (count > 0)
        {
            if (count == 1)
            {
                return 0;
            }
        }
        else
        {
            return -1;
        }
    }
    return FloodFindRegion(column, row, block);
}
