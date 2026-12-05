// The original translation unit of the object 0x00A4E420..0x00A52350 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Pathfinding/MapAbstractionBuilder.h"
#include <vector>
#include <math.h>
#include "ECBase/ECDynArray.h"
#include <stdlib.h>
#include "Pathfinding/Grid.h"
#include "Pathfinding/MapAbstraction.h"

using namespace Pathfinding;

void __cdecl _invalid_parameter_noinfo();

struct CellCoordinates
{
    int row, column;
};

static __forceinline CellCoordinates CellPosition(int side, int blockRow, int blockColumn, int cell)
{
    CellCoordinates c;
    c.column = side * blockColumn + cell % side;
    c.row = side * blockRow + cell / side;
    return c;
}

static __forceinline unsigned char CellKindAt(Grid *grid, CellCoordinates c)
{
    return grid->CellKind(c.row, c.column);
}

typedef MapAbstractionBuilder::EdgeRecord EdgeRecord;

template __declspec(noinline) void std::vector<unsigned int>::push_back(const unsigned int &);

template __declspec(noinline) std::vector<unsigned int>::vector(unsigned int, const unsigned int &);

template __declspec(noinline) void std::vector<int>::resize(unsigned);

template __declspec(noinline) void std::vector<std::vector<int> >::resize(unsigned, std::vector<int>);

template __declspec(noinline) void std::vector<std::vector<EdgeRecord> >::resize(unsigned, std::vector<EdgeRecord>);

#include "Pathfinding/AbstractSearch.h"
#include <string.h>

typedef ECBase::ECHashMap<unsigned, Pathfinding::AStarSearch::Node> AStarNodeMap;

typedef AStarNodeMap::Base::_Mybase AStarHash;

typedef AStarNodeMap::Base AStarNodeTable;

template <>
__forceinline AStarNodeMap::ECHashMap(const unsigned &key, const Pathfinding::AStarSearch::Node &value)
    : Base(Base::key_compare(), Base::allocator_type()), defaultKey(key), defaultValue(value)
{
}

static __forceinline Pathfinding::AStarSearch::Node CopyAStarNode(const Pathfinding::AStarSearch::Node &value)
{
    Pathfinding::AStarSearch::Node copy;
    memcpy(&copy, &value, sizeof(Pathfinding::Quad));
    copy.heapIndex = value.heapIndex;
    return copy;
}

// the default Node stores 0xFFFE in its word before the map's constructor (0x00A53020); the map's own
// default value (operator[] 0x00A52B20) has a zero word
static __forceinline Pathfinding::AStarSearch::Node DefaultAStarNode()
{
    Pathfinding::AStarSearch::Node node;
    node.heapIndex = 0xfffe;
    return node;
}

// FUNCTION: 0x00A4E420
unsigned char MapAbstractionBuilder::EncodeEdgeByte(int *record)
{
    int d = record[0] - record[2];
    if (d == 1)
        return (unsigned char)(record[3] | 0x60);
    if (d == -1)
        return (unsigned char)(record[3] | 0x20);
    if (d == blocksX)
        return (unsigned char)record[3];
    if (d == -blocksX)
        return (unsigned char)(record[3] | 0x40);
    if (d == blocksX + 1)
        return (unsigned char)(record[3] | 0xe0);
    if (d == blocksX - 1)
        return (unsigned char)(record[3] | 0x80);
    if (d == 1 - blocksX)
        return (unsigned char)(record[3] | 0xc0);
    if (d == -1 - blocksX)
        return (unsigned char)(record[3] | 0xa0);
    return 0;
}

// FUNCTION: 0x00A4E4B0
unsigned char MapAbstractionBuilder::EncodeEdgeByte(int blockA, int blockB, unsigned int lowBits)
{
    int half = (blocksX + 1) / 2;
    int d = blockA - blockB;
    if (d == 1)
        return (unsigned char)(lowBits | 0x60);
    if (d == -1)
        return (unsigned char)(lowBits | 0x20);
    if (d == half)
        return (unsigned char)lowBits;
    if (d == -half)
        return (unsigned char)(lowBits | 0x40);
    if (d == half + 1)
        return (unsigned char)(lowBits | 0xe0);
    if (d == half - 1)
        return (unsigned char)(lowBits | 0x80);
    if (d == 1 - half)
        return (unsigned char)(lowBits | 0xc0);
    if (d == -1 - half)
        return (unsigned char)(lowBits | 0xa0);
    return 0;
}

// FUNCTION: 0x00A4E550
int MapAbstractionBuilder::FirstChildBlock(int superBlock)
{
    int col = superBlock % Half();
    int row = superBlock / Half();
    return (row * blocksX + col) * 2;
}

// FUNCTION: 0x00A4E580
int Pathfinding::MapAbstractionBuilder::SuperBlockCount()
{
    return ((blocksY - 1) / 2) * ((blocksX + 1) / 2) + 1 + (blocksX - 1) / 2;
}

// FUNCTION: 0x00A4E5B0
inline __declspec(noinline) int MapAbstractionBuilder::ParentBlock(int block)
{
    int col = block % blocksX;
    int row = block / blocksX;
    return col / 2 + ((blocksX + 1) / 2) * (row / 2);
}

int dao_emit_MapAbstractionBuilder_ParentBlock(MapAbstractionBuilder *b, int block)
{
    return b->ParentBlock(block);
}

// FUNCTION: 0x00A4E620
void MapAbstractionBuilder::FloodFillRegion(int block, int cell, int label)
{
    while (true)
    {
        int colBase = blockSide * (block % blocksX);
        int rowBase = blockSide * (block / blocksX);
        int row = cell / blockSide + rowBase;
        if (gridPtr->CellKind(row, cell % blockSide + colBase) >= 8)
            break;
        if (listB[block][cell] != 0)
            return;
        listB[block][cell] = label;
        if (cell + blockSide < blockArea)
        {
            int col = cell % blockSide + colBase;
            int row = cell / blockSide + rowBase;
            if (gridPtr->CanStep(row, col, row + 1, col))
                FloodFillRegion(block, cell + blockSide, label);
        }
        if (cell - blockSide >= 0)
        {
            int col = cell % blockSide + colBase;
            int row = cell / blockSide + rowBase;
            if (gridPtr->CanStep(row, col, row - 1, col))
                FloodFillRegion(block, cell - blockSide, label);
        }
        if ((cell + 1) % blockSide != 0)
        {
            int col = cell % blockSide + colBase;
            int row = cell / blockSide + rowBase;
            if (gridPtr->CanStep(row, col, row, col + 1))
                FloodFillRegion(block, cell + 1, label);
        }
        if (cell % blockSide == 0)
            return;
        {
            int col = cell % blockSide + colBase;
            int row = cell / blockSide + rowBase;
            if (!gridPtr->CanStep(row, col, row, col - 1))
                return;
        }
        cell--;
    }
    listB[block][cell] = -1;
}

// FUNCTION: 0x00A4E890
int MapAbstractionBuilder::FindRegionCentreCell(int block, int label)
{
    int centreColumn = 0;
    int centreRow = 0;
    int count = 0;
    int offset = 0;
    int row;

    if (blockSide > 0)
    {
        do
        {
            row = 0;
            if (blockSide > 0)
            {
                do
                {
                    if (listB[block][blockSide * row + offset] == label)
                    {
                        centreColumn += offset;
                        centreRow += row;
                        ++count;
                    }
                    ++row;
                } while (row < blockSide);
            }
            ++offset;
        } while (offset < blockSide);
        if (count != 0)
        {
            centreColumn /= count;
            centreRow /= count;
        }
    }

    int bestDistance = blockArea;
    int bestCell = -1;
    int column = 0;
    if (blockSide > 0)
    {
        do
        {
            offset = 0;
            if (blockSide > 0)
            {
                do
                {
                    if (listB[block][blockSide * offset + column] == label)
                    {
                        int dist = abs(column - centreColumn) + abs(offset - centreRow);
                        if (dist < bestDistance)
                        {
                            int gridCol = blockSide * (block % blocksX) + column;
                            int gridRow = blockSide * (block / blocksX) + offset;
                            Grid *grid = gridPtr;
                            unsigned char kind = grid->CellKind(gridRow, gridCol);
                            if (kind < 8)
                            {
                                bestDistance = dist;
                                bestCell = blockSide * offset + column;
                            }
                            else if (bestCell == -1)
                            {
                                // Keep the first fallback until a preferred cell is found.
                                bestCell = blockSide * offset + column;
                            }
                        }
                    }
                    ++offset;
                } while (offset < blockSide);
            }
            ++column;
        } while (column < blockSide);
    }
    return bestCell;
}

// FUNCTION: 0x00A4EAC0
int MapAbstractionBuilder::LabelBlockRegions(int blockColumn, int blockRow)
{
    int block = blocksX * blockRow + blockColumn;
    int label = 1;
    int cell = 0;
    if (blockArea > 0)
    {
        do
        {
            int side = blockSide;
            unsigned char kind = CellKindAt(gridPtr, CellPosition(side, blockRow, blockColumn, cell));
            if (kind >= 8)
            {
                listB[block][cell] = -1;
            }
            else
            {
                if (listB[block][cell] == 0)
                {
                    FloodFillRegion(block, cell, label);
                    label = label + 1;
                }
            }
            cell = cell + 1;
        } while (cell < blockArea);
    }
    return label - 1;
}

// FUNCTION: 0x00A4EBD0
int MapAbstractionBuilder::ParentEntrance(void *offsets, void *bytes, unsigned int block, int k)
{
    std::vector<Block> *o = (std::vector<Block> *)offsets;
    unsigned int idx = (unsigned int)(*o)[block].offset - k - 1;
    std::vector<unsigned char> *b = (std::vector<unsigned char> *)bytes;
    return (*b)[idx];
}

// FUNCTION: 0x00A4EC30
void MapAbstractionBuilder::WriteByte(unsigned int index, unsigned char value, void *bytes)
{
    (*(std::vector<unsigned char> *)bytes)[index] = value;
}

// FUNCTION: 0x00A4ECA0
void MapAbstractionBuilder::SetParentEntrance(const std::vector<Block> &offsets, void *bytes, unsigned int block, int k,
                                              int unused, int value)
{
    MapAbstractionBuilder *self = this;
    unsigned int idx = offsets[block].offset - k - 1;
    self->WriteByte(idx, value, bytes);
}

// FUNCTION: 0x00A4EFB0
void MapAbstractionBuilder::EncodeFirstLevel(void *blockTable, void *bytes)
{
    std::vector<Block> *table = (std::vector<Block> *)blockTable;
    std::vector<unsigned char> *data = (std::vector<unsigned char> *)bytes;
    table->erase(table->begin(), table->end());
    VectorStorage<unsigned char> &raw = Storage(*data);
    unsigned char *byteEnd = raw.last;
    if (raw.first > byteEnd)
        _invalid_parameter_noinfo();
    unsigned char *byteBegin = raw.first;
    if (byteBegin > raw.last)
        _invalid_parameter_noinfo();
    if (byteBegin != byteEnd)
    {
        int remaining = raw.last - byteEnd;
        unsigned char *newEnd = byteBegin + remaining;
        if (remaining > 0)
            memmove_s(byteBegin, remaining, byteEnd, remaining);
        raw.last = newEnd;
    }

    table->resize(listB.size());
    unsigned offset = 0;
    for (unsigned block = 0; block < listB.size(); ++block)
    {
        unsigned edgeTotal = edges[block].size();
        data->resize(((ECBase::ECDynArray<unsigned char> *)bytes)->GetCount() + counts[block] * 2 + edgeTotal +
                         counts[block],
                     0);

        unsigned edgeCount = 0;
        (*table)[block].entranceCount = (unsigned char)counts[block];
        offset += counts[block];
        (*table)[block].offset = (unsigned short)offset;

        int region = 0;
        unsigned centre = offset, back = centre - 1;
        for (; region < counts[block]; ++region)
        {
            WriteByte(back, 255, bytes);
            WriteByte(centre, (unsigned char)FindRegionCentreCell(block, region + 1), bytes);
            for (unsigned j = 0; j < edges[block].size(); ++j)
            {
                if (edges[block][j].fromRegion == region)
                {
                    EdgeRecord *edge = &edges[block][j];
                    WriteByte(offset + counts[block] * 2 + edgeCount, EncodeEdgeByte((int *)edge), bytes);
                    ++edgeCount;
                }
            }
            WriteByte(centre + 1, (unsigned char)edgeCount, bytes);
            --back;
            centre += 2;
        }
        offset += edgeCount + (*table)[block].entranceCount * 2;
    }
}

// FUNCTION: 0x00A4F3C0
int MapAbstractionBuilder::CountConnectedEntrances(MapAbstraction *abstraction, unsigned int block,
                                                   unsigned int entrance, std::vector<unsigned int> *volatile visited)
{
    std::vector<unsigned int> *set = visited;
    if (((*set)[block] >> entrance) & 1)
        return 0;

    (*set)[block] |= 1u << entrance;
    int count = 1;
    typedef std::pair<unsigned short, unsigned short> Entrance;
    std::vector<Entrance> neighbours;
    abstraction->Neighbours(block, entrance, &neighbours);
    for (unsigned int i = 0; i < neighbours.size(); ++i)
    {
        const Entrance &next = neighbours[i];
        count += CountConnectedEntrances(abstraction, neighbours[i].first, next.second, set);
    }
    return count;
}

// FUNCTION: 0x00A4F500
int MapAbstractionBuilder::AddEdgeByte(void *bytes, int start, int count, int a4, int a5, int a6, int a7)
{
    std::vector<unsigned char> *vec = (std::vector<unsigned char> *)bytes;
    unsigned char enc = EncodeEdgeByte(a4, a6, a7);
    int index = start + count;
    if (start < index)
    {
        do
        {
            if ((int)(*vec)[start] == (int)(signed char)enc)
            {
                return 0;
            }
            start = start + 1;
        } while (start < index);
    }
    vec->resize(index + 1, 0);
    WriteByte(index, enc, bytes);
    return 1;
}

// FUNCTION: 0x00A4F9A0
int MapAbstractionBuilder::RemoveInteriorRegions(unsigned int col, int row)
{
    unsigned int block = blocksX * row + col;
    ECBase::ECDynArray<int> used;
    int i;
    for (i = 0; i < blockArea; ++i)
        if ((int)used.InlineSize() <= listB[block][i])
            used.resize(listB[block][i] + 1);
    for (i = 0; i < blockArea; ++i)
        if (listB[block][i] > 0 &&
            (i < blockSide || i >= blockArea - blockSide || i % blockSide == 0 || i % blockSide == blockSide - 1))
            used[listB[block][i]] = 1;
    int removed = 0;
    for (i = 0; i < blockArea; ++i)
    {
        if (listB[block][i] > 0 && used[listB[block][i]] == 0)
        {
            ++removed;
            unsigned int label = listB[block][i];
            used.RemoveAt(label);
            for (int j = 0; j < blockArea; ++j)
            {
                if (listB[block][j] == label)
                    listB[block][j] = -1;
                else if (listB[block][j] > (int)label)
                    --listB[block][j];
            }
        }
    }
    return removed;
}

// FUNCTION: 0x00A4FE30
void MapAbstractionBuilder::AddEdgeRecord(unsigned int fromBlock, unsigned int toBlock, int fromRegion, int toRegion)
{
    EdgeRecord rec;
    rec.fromBlock = fromBlock;
    rec.fromRegion = fromRegion - 1;
    rec.toBlock = toBlock;
    rec.toRegion = toRegion - 1;
    for (unsigned int i = 0; i < edges[fromBlock].size(); ++i)
    {
        EdgeRecord &e = edges[fromBlock][i];
        if (e.fromBlock == fromBlock && e.fromRegion == rec.fromRegion && e.toRegion == rec.toRegion &&
            e.toBlock == toBlock)
            return;
    }
    edges[fromBlock].push_back(rec);
}

// FUNCTION: 0x00A4FF50
int MapAbstractionBuilder::EncodeSuperEntrance(MapAbstraction *map, std::vector<Block> *offsets,
                                               std::vector<unsigned char> *bytes, int offset, int start, int superBlock,
                                               int index)
{
    int edgeCount = 0;
    int childOffsets[4] = {0, blocksX, 1, blocksX + 1};
    int firstChild = FirstChildBlock(superBlock);
    int totalColumn;
    int totalRow = totalColumn = 0;
    int entranceCount = 0;
    int childCount = 4;
    if (blocksX % 2 == 1 && firstChild % blocksX == blocksX - 1)
        childCount = 2;

    for (int i = 0; i < childCount; ++i)
    {
        for (int entrance = 0; entrance < map->EntranceCount(childOffsets[i] + firstChild); ++entrance)
        {
            int block = childOffsets[i] + firstChild;
            if (ParentEntrance(offsets, bytes, block, entrance) != index)
                continue;
            int column, row;
            map->EntranceCell(block, entrance, &column, &row);
            totalColumn += column;
            totalRow += row;
            ++entranceCount;

            std::vector<unsigned> neighbours;
            map->Neighbours(block, entrance,
                            reinterpret_cast<std::vector<std::pair<unsigned short, unsigned short> > *>(&neighbours));
            for (unsigned j = 0; j < neighbours.size(); ++j)
            {
                if (ParentBlock((unsigned short)neighbours[j]) == superBlock)
                    continue;
                const unsigned &destEntrance = neighbours[j];
                const unsigned &destBlock = neighbours[j];
                const unsigned &dest = neighbours[j];
                edgeCount += AddEdgeByte(bytes, start, edgeCount, superBlock, index, ParentBlock((unsigned short)dest),
                                         ParentEntrance(offsets, bytes, (unsigned short)destBlock, destEntrance >> 16));
            }
        }
    }

    if ((int)bytes->size() < offset + 2)
        bytes->resize(offset + 2, 0);
    if (index > 0)
        WriteByte(offset + 1, (*bytes)[offset - 1] + edgeCount, bytes);
    else
        WriteByte(offset + 1, edgeCount, bytes);

    int width = (blocksX + 1) / 2;
    int column = totalColumn / entranceCount - unk40 * (superBlock % width);
    int row = totalRow / entranceCount - unk40 * (superBlock / width);
    column = (int)(16.0 * (float)column / (float)unk40);
    row = (int)((float)row * 16.0 / (float)unk40);
    WriteByte(offset, (row & 15) | (column << 4), bytes);
    return edgeCount;
}

// FUNCTION: 0x00A50400
void MapAbstractionBuilder::CountEntrancesPerBlock()
{
    counts.resize(blocksX * blocksY, 0);
    for (int col = 0; col < blocksX; ++col)
    {
        for (int row = 0; row < blocksY; ++row)
        {
            int idx = blocksX * row + col;
            int *slot = &counts[idx];
            *slot = LabelBlockRegions(col, row);
            idx = blocksX * row + col;
            int *count = &counts[idx];
            *count -= RemoveInteriorRegions(col, row);
        }
    }
}

// FUNCTION: 0x00A504A0
int MapAbstractionBuilder::ConnectBlockSide(unsigned blockA, unsigned cellA, int stepA, unsigned blockB, unsigned cellB,
                                            int stepB)
{
    unsigned a = cellA;
    cellA = cellB;
    cellB = 0;
    int i = 0;
    while (i < blockSide)
    {
        if (listB[blockA][a] != -1 && listB[blockB][cellA] != -1)
        {
            if ((unsigned char)gridPtr->CanStep(blockSide * ((int)blockA / blocksX) + (int)a / blockSide,
                                                blockSide * ((int)blockA % blocksX) + (int)a % blockSide,
                                                blockSide * ((int)blockB / blocksX) + (int)cellA / blockSide,
                                                blockSide * ((int)blockB % blocksX) + (int)cellA % blockSide))
            {
                int *cb = &listB[blockB][cellA];
                AddEdgeRecord(blockA, blockB, listB[blockA][a], *cb);
                ++cellB;
            }
        }
        a += stepA;
        cellA += stepB;
        ++i;
    }
    return cellB;
}

// FUNCTION: 0x00A506C0
void MapAbstractionBuilder::ConnectBlockCorner(unsigned blockA, unsigned blockB, int direction)
{
    unsigned int fromColumn = blockSide * ((int)blockA % blocksX);
    unsigned int fromRow = blockSide * ((int)blockA / blocksX);
    unsigned int toColumn = blockSide * ((int)blockB % blocksX);
    unsigned int toRow = blockSide * ((int)blockB / blocksX);

    switch (direction)
    {
    case 4:
        if (listB[blockA][blockSide - 1] != -1 && listB[blockA - blocksX][blockArea - 1] != -1 &&
            listB[blockA + 1][0] != -1 && listB[blockA - blocksX + 1][blockArea - blockSide] != -1 &&
            (unsigned char)gridPtr->CanStep(fromRow, blockSide - 1 + fromColumn, blockSide - 1 + toRow, toColumn))
        {
            AddEdgeRecord(blockA, blockB, listB[blockA][blockSide - 1],
                          listB[blockA - blocksX + 1][blockArea - blockSide]);
        }
        break;
    case 5:
        if (listB[blockA][blockArea - 1] != -1 && listB[blockA + blocksX][blockSide - 1] != -1 &&
            listB[blockA + 1][blockArea - blockSide] != -1 && listB[blockA + blocksX + 1][0] != -1 &&
            (unsigned char)gridPtr->CanStep(fromRow + blockSide - 1, fromColumn + blockSide - 1, toRow, toColumn))
        {
            AddEdgeRecord(blockA, blockB, listB[blockA][blockArea - 1], listB[blockA + blocksX + 1][0]);
        }
        break;
    case 6:
        if (listB[blockA][blockArea - blockSide] != -1 && listB[blocksX + blockA][0] != -1 &&
            listB[blockA - 1][blockArea - 1] != -1 && listB[blockA - 1 + blocksX][blockSide - 1] != -1 &&
            (unsigned char)gridPtr->CanStep(fromRow + blockSide - 1, fromColumn, toRow, toColumn + blockSide - 1))
        {
            AddEdgeRecord(blockA, blockB, listB[blockA][blockArea - blockSide],
                          listB[blockA - 1 + blocksX][blockSide - 1]);
        }
        break;
    case 7:
        if (listB[blockA][0] != -1 && listB[blockA - blocksX][blockArea - blockSide] != -1 &&
            listB[blockA - 1][blockSide - 1] != -1 && listB[blockA - blocksX - 1][blockArea - 1] != -1 &&
            (unsigned char)gridPtr->CanStep(fromRow, fromColumn, blockSide - 1 + toRow, blockSide - 1 + toColumn))
        {
            AddEdgeRecord(blockA, blockB, listB[blockA][0], listB[blockA - blocksX - 1][blockArea - 1]);
        }
        break;
    }
}

// FUNCTION: 0x00A50AC0
void MapAbstractionBuilder::EncodeSuperLevel(MapAbstraction *map, std::vector<int> *counts,
                                             ECBase::ECDynArray<Block> *table, std::vector<unsigned char> *bytes)
{
    std::vector<Block> *blocks = table;
    Block *const first = table->RawFirst();
    int tableCount = first == 0 ? 0 : table->RawLast() - first;
    int cursor;
    static_cast<volatile int &>(cursor) = bytes->size();
    MapAbstractionBuilder *self = this;

    int oldSize = first == 0 ? 0 : table->RawLast() - first;
    blocks->resize(self->SuperBlockCount() + oldSize, Block());
    counts->resize(self->SuperBlockCount(), 0);

    for (unsigned int block = 0; (int)block < self->SuperBlockCount(); ++block)
    {
        int start = cursor;
        int count = (*counts)[block];
        cursor += count * 2;
        (*blocks)[block + tableCount].offset = (unsigned short)start;
        (*blocks)[block + tableCount].entranceCount = (unsigned char)(*counts)[block];

        int pos = start;
        for (int i = 0; i < (*counts)[block]; ++i, pos += 2)
        {
            cursor += self->EncodeSuperEntrance(map, blocks, bytes, pos, cursor, block, i);
        }
    }
}

// FUNCTION: 0x00A50E20
void MapAbstractionBuilder::ConnectBlockToNeighbours(int col, int row)
{
    bool up = false;
    bool down = false;
    bool left = false;
    bool right = false;
    if (col + 1 < blocksX)
    {
        if ((unsigned)ConnectBlockSide(blocksX * row + col, blockSide - 1, blockSide, blocksX * row + col + 1, 0,
                                       blockSide) > 0)
            right = true;
    }
    if (col > 0)
    {
        if ((unsigned)ConnectBlockSide(blocksX * row + col, 0, blockSide, blocksX * row + col - 1, blockSide - 1,
                                       blockSide) > 0)
            left = true;
    }
    if (row + 1 < blocksY)
    {
        if ((unsigned)ConnectBlockSide(blocksX * row + col, blockArea - blockSide, 1, blocksX * (row + 1) + col, 0, 1) >
            0)
            down = true;
    }
    if (row > 0)
    {
        if ((unsigned)ConnectBlockSide(blocksX * row + col, 0, 1, blocksX * (row - 1) + col, blockArea - blockSide, 1) >
            0)
            up = true;
    }
    if (left && up)
        ConnectBlockCorner(blocksX * row + col, blocksX * (row - 1) + col - 1, 7);
    if (right && up)
        ConnectBlockCorner(blocksX * row + col, blocksX * (row - 1) + col + 1, 4);
    if (left && down)
        ConnectBlockCorner(blocksX * row + col, blocksX * (row + 1) + col - 1, 6);
    if (right && down)
        ConnectBlockCorner(blocksX * row + col, blocksX * (row + 1) + col + 1, 5);
}

// From src/AI/0x00A50FC0_Pathfinding_MapAbstractionBuilder_BuildSuperLevel.cpp
void __cdecl operator delete(void *) throw();

namespace Pathfinding
{
struct EdgeRef
{
    unsigned short block;
    unsigned short entrance;
};

typedef std::vector<Block> EntryVec;

} // namespace Pathfinding

// Stock VC8 insert/push_back with size() expanded inline so marking size() noinline
// below does not poison these COMDATs (insert 137B == 0x0086CB80, push_back 130B == 0x0086CC10).
template <>
inline __declspec(noinline) std::vector<Pathfinding::EdgeRef>::iterator std::vector<Pathfinding::EdgeRef>::insert(
    iterator _Where, const Pathfinding::EdgeRef &_Val)
{
    size_type _Off = (_Myfirst == 0 ? (size_type)0 : (size_type)(_Mylast - _Myfirst)) == 0 ? 0 : _Where - begin();
    _Insert_n(_Where, (size_type)1, _Val);
    return (begin() + _Off);
}

template <>
inline __declspec(noinline) void std::vector<Pathfinding::EdgeRef>::push_back(const Pathfinding::EdgeRef &_Val)
{
    if ((_Myfirst == 0 ? (size_type)0 : (size_type)(_Mylast - _Myfirst)) < capacity())
        _Mylast = _Ufill(_Mylast, 1, _Val);
    else
        insert(end(), _Val);
}

template __declspec(noinline) unsigned int std::vector<Pathfinding::EdgeRef>::size() const;

namespace Pathfinding
{
template <class T> __forceinline unsigned int ArraySize(const std::vector<T> &v)
{
    return Storage(v).first == 0 ? 0 : (unsigned int)(Storage(v).last - Storage(v).first);
}

template <class T> __forceinline T &ArrayAt(std::vector<T> &v, unsigned int i)
{
    if (!(i < ArraySize(v)))
        _invalid_parameter_noinfo();
    return Storage(v).first[i];
}

template <class T> __forceinline void ArrayPop(std::vector<T> &v)
{
    if (ArraySize(v) != 0)
        --Storage(v).last;
}

} // namespace Pathfinding

// FUNCTION: 0x00A50FC0
void MapAbstractionBuilder::BuildSuperLevel(MapAbstraction *abstraction, EntryVec *table,
                                            std::vector<unsigned char> *bytes, std::vector<unsigned int> *entranceWords)
{
    std::vector<EdgeRef> *entrances = reinterpret_cast<std::vector<EdgeRef> *>(entranceWords);
    std::vector<int> counts;
    std::vector<EdgeRef> pending;
    std::vector<EdgeRef> component;
    for (unsigned i = 0; i < entrances->size(); ++i)
    {
        EdgeRef seed;
        seed.block = ArrayAt(*entrances, i).block;
        seed.entrance = ArrayAt(*entrances, i).entrance;
        pending.push_back(seed);

        while (!(ArraySize(pending) == 0))
        {
            int parent = ParentEntrance(table, bytes, pending.back().block, pending.back().entrance);
            unsigned block = ParentBlock(pending.back().block);
            if (parent != 255)
            {
                ArrayPop(pending);
                continue;
            }

            if ((int)block >= (Storage(counts).first == 0 ? 0 : Storage(counts).last - Storage(counts).first))
                counts.resize(block + 1, 0);
            ++counts[block];
            component.push_back(pending.back());
            ArrayPop(pending);

            while (!(ArraySize(component) == 0))
            {
                std::vector<EdgeRef> neighbours;
                SetParentEntrance(*table, bytes, component.back().block, component.back().entrance, block,
                                  counts[block] - 1);
                abstraction->Neighbours(
                    component.back().block, component.back().entrance,
                    reinterpret_cast<std::vector<std::pair<unsigned short, unsigned short> > *>(&neighbours));
                ArrayPop(component);
                for (unsigned j = 0; j < neighbours.size(); ++j)
                {
                    if (ParentEntrance(table, bytes, ArrayAt(neighbours, j).block, ArrayAt(neighbours, j).entrance) !=
                        255)
                        continue;
                    if ((unsigned)ParentBlock(ArrayAt(neighbours, j).block) == block)
                        component.push_back(ArrayAt(neighbours, j));
                    else
                        pending.push_back(ArrayAt(neighbours, j));
                }
            }
        }
    }
    EncodeSuperLevel(abstraction, &counts, (ECBase::ECDynArray<Block> *)table, bytes);
}

// FUNCTION: 0x00A51B40
MapAbstractionBuilder::MapAbstractionBuilder(Grid *grid, int blockSize)
{
    blockSide = blockSize;
    blockArea = blockSize * blockSize;
    gridPtr = grid;
    if (blockSize == -1)
    {
        int area = grid->rows * grid->columns;
        int side = (int)(pow((double)area, 0.25) * 0.5 + 1.0);
        blockSide = side;
        blockArea = side * side;
    }
    if (blockSide > 0x10)
    {
        blockSide = 0x10;
        blockArea = 0x100;
    }
    if (blockSide < 8)
    {
        blockSide = 8;
        blockArea = 0x40;
    }
    unk40 = blockSide * 2;
}

// FUNCTION: 0x00A51C20
void MapAbstractionBuilder::ConnectAllBlocks()
{
    for (int col = 0; col < blocksX; ++col)
    {
        for (int row = 0; row < blocksY; ++row)
        {
            ConnectBlockToNeighbours(col, row);
        }
    }
}

// FUNCTION: 0x00A51C60
void MapAbstractionBuilder::BuildSuperLevelFromComponents(std::vector<Block> *table, std::vector<unsigned char> *bytes)
{
    std::vector<unsigned int> entrances;
    std::vector<int> counts;
    unsigned int maxIndex = 0;
    // The constructor's shared declaration uses a pointer-sized record for the
    // encoded block table.
    MapAbstraction abstraction(gridPtr, blockSide, reinterpret_cast<const std::vector<void *> &>(*table), *bytes);
    union {
        unsigned int packed;
        struct
        {
            unsigned short block;
            unsigned short entrance;
        } parts;
    } entry;
    entry.packed = 0;
    unsigned int visitedCount = abstraction.blockColumns * abstraction.blockRows;
    std::vector<unsigned int> visited(visitedCount, entry.packed);
    for (int block = 0; block < abstraction.blockColumns * abstraction.blockRows; ++block)
    {
        for (int entrance = 0; entrance < abstraction.EntranceCount(block); ++entrance)
        {
            if (!((visited[block] >> entrance) & 1))
            {
                entry.parts.block = static_cast<unsigned short>(block);
                entry.parts.entrance = static_cast<unsigned short>(entrance);
                entrances.push_back(entry.packed);
                int count = CountConnectedEntrances(&abstraction, block, entrance, &visited);
                counts.push_back(count);
                if (counts.back() > counts[maxIndex])
                    maxIndex = counts.size() - 1;
            }
        }
    }
    BuildSuperLevel(&abstraction, table, bytes, &entrances);
}

// FUNCTION: 0x00A52110
MapAbstraction *MapAbstractionBuilder::Build()
{
    Grid *g = gridPtr;
    int h24 = g->rows;
    int h20 = g->columns;
    int bs = blockSide;
    int y = (bs + h24 - 1) / bs;
    int x = (bs + h20 - 1) / bs;
    blocksY = y;
    blocksX = x;
    int n = blocksX * blocksY;
    listB.resize(n, std::vector<int>());
    n = blocksX * blocksY;
    edges.resize(n, std::vector<EdgeRecord>());
    unsigned int i = 0;
    for (; i < listB.size();)
    {
        std::vector<int> &region = listB[i];
        std::vector<int>::iterator last = region.end();
        std::vector<int>::iterator first = region.begin();
        region.erase(first, last);
        listB[i].resize(blockArea, 0);
        ++i;
    }
    CountEntrancesPerBlock();
    ConnectAllBlocks();
    std::vector<Block> blockTable;
    std::vector<unsigned char> bytes;
    EncodeFirstLevel(&blockTable, &bytes);
    BuildSuperLevelFromComponents(&blockTable, &bytes);
    return new MapAbstraction(gridPtr, blockSide, reinterpret_cast<const std::vector<void *> &>(blockTable), bytes);
}
