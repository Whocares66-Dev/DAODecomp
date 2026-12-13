// The original translation unit of the object 0x00A4E420..0x00A52350 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AIPCH.h"
#include "Pathfinding/MapAbstractionBuilder.h"
#include <math.h>
#include <stdlib.h>
#include "Pathfinding/Grid.h"
#include "Pathfinding/MapAbstraction.h"
#include "Pathfinding/AbstractSearch.h"
#include <vector>

using namespace Pathfinding;

struct CellCoordinates
{
    int row, column;
};

static inline CellCoordinates CellPosition(int side, int blockRow, int blockColumn, int cell)
{
    CellCoordinates c;
    c.column = side * blockColumn + cell % side;
    c.row = side * blockRow + cell / side;
    return c;
}

static inline unsigned char CellKindAt(Grid *grid, CellCoordinates c)
{
    return grid->CellKind(c.row, c.column);
}

template __declspec(noinline) void std::vector<int>::resize(unsigned);

// FUNCTION: 0x00474F20 std::vector<unsigned char>::size

// The upper three bits select a neighbour. The low five identify its entrance.
// FUNCTION: 0x00A4E420
unsigned char MapAbstractionBuilder::EncodeEdgeByte(const EdgeRecord &record)
{
    int delta = record.fromBlock - record.toBlock;
    if (delta == 1)
        return record.toRegion | 0x60;
    if (delta == -1)
        return record.toRegion | 0x20;
    if (delta == blocksX)
        return record.toRegion;
    if (delta == -blocksX)
        return record.toRegion | 0x40;
    if (delta == blocksX + 1)
        return record.toRegion | 0xe0;
    if (delta == blocksX - 1)
        return record.toRegion | 0x80;
    if (delta == 1 - blocksX)
        return record.toRegion | 0xc0;
    if (delta == -1 - blocksX)
        return record.toRegion | 0xa0;
    return 0;
}

// FUNCTION: 0x00A4E4B0
unsigned char MapAbstractionBuilder::EncodeEdgeByte(int fromBlock, int toBlock, unsigned int entrance)
{
    int columns = Half();
    int delta = fromBlock - toBlock;
    if (delta == 1)
        return entrance | 0x60;
    if (delta == -1)
        return entrance | 0x20;
    if (delta == columns)
        return entrance;
    if (delta == -columns)
        return entrance | 0x40;
    if (delta == columns + 1)
        return entrance | 0xe0;
    if (delta == columns - 1)
        return entrance | 0x80;
    if (delta == 1 - columns)
        return entrance | 0xc0;
    if (delta == -1 - columns)
        return entrance | 0xa0;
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
    return ((blocksY - 1) / 2) * Half() + 1 + (blocksX - 1) / 2;
}

// FUNCTION: 0x00A4E5B0
inline __declspec(noinline) int MapAbstractionBuilder::ParentBlock(int block)
{
    int col = block % blocksX;
    int row = block / blocksX;
    return col / 2 + Half() * (row / 2);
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
        if (regionLabels[block][cell] != 0)
            return;
        regionLabels[block][cell] = label;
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
    regionLabels[block][cell] = -1;
}

// FUNCTION: 0x00A4E890
int MapAbstractionBuilder::FindRegionCentreCell(int block, int label)
{
    int centreColumn = 0;
    int centreRow = 0;
    int count = 0;
    for (int column = 0; column < blockSide; ++column)
    {
        for (int row = 0; row < blockSide; ++row)
        {
            if (regionLabels[block][blockSide * row + column] == label)
            {
                centreColumn += column;
                centreRow += row;
                ++count;
            }
        }
    }
    if (count != 0)
    {
        centreColumn /= count;
        centreRow /= count;
    }

    int bestDistance = blockArea;
    int bestCell = -1;
    for (int column = 0; column < blockSide; ++column)
    {
        for (int row = 0; row < blockSide; ++row)
        {
            if (regionLabels[block][blockSide * row + column] == label)
            {
                int distance = abs(column - centreColumn) + abs(row - centreRow);
                if (distance < bestDistance)
                {
                    int gridCol = blockSide * (block % blocksX) + column;
                    int gridRow = blockSide * (block / blocksX) + row;
                    Grid *grid = gridPtr;
                    unsigned char kind = grid->CellKind(gridRow, gridCol);
                    if (kind < 8)
                    {
                        bestDistance = distance;
                        bestCell = blockSide * row + column;
                    }
                    else if (bestCell == -1)
                    {
                        // Keep the first fallback until a preferred cell is found.
                        bestCell = blockSide * row + column;
                    }
                }
            }
        }
    }
    return bestCell;
}

// FUNCTION: 0x00A4EAC0
int MapAbstractionBuilder::LabelBlockRegions(int blockColumn, int blockRow)
{
    int block = blocksX * blockRow + blockColumn;
    int label = 1;
    for (int cell = 0; cell < blockArea; ++cell)
    {
        unsigned char kind = CellKindAt(gridPtr, CellPosition(blockSide, blockRow, blockColumn, cell));
        if (kind >= 8)
            regionLabels[block][cell] = -1;
        else if (regionLabels[block][cell] == 0)
        {
            FloodFillRegion(block, cell, label);
            ++label;
        }
    }
    return label - 1;
}

// FUNCTION: 0x00A4EBD0
int MapAbstractionBuilder::ParentEntrance(const std::vector<Block> &offsets, std::vector<unsigned char> *bytes,
                                          unsigned int block, int k)
{
    unsigned int idx = offsets[block].offset - k - 1;
    return (*bytes)[idx];
}

// FUNCTION: 0x00A4EC30
void MapAbstractionBuilder::WriteByte(unsigned int index, unsigned char value, std::vector<unsigned char> *bytes)
{
    (*bytes)[index] = value;
}

// FUNCTION: 0x00A4ECA0
void MapAbstractionBuilder::SetParentEntrance(const std::vector<Block> &offsets, std::vector<unsigned char> *bytes,
                                              unsigned int block, int k, int unused, int value)
{
    unsigned int idx = offsets[block].offset - k - 1;
    WriteByte(idx, value, bytes);
}

// FUNCTION: 0x00A4EFB0
void MapAbstractionBuilder::EncodeFirstLevel(std::vector<Block> *table, std::vector<unsigned char> *bytes)
{
    table->clear();
    bytes->clear();

    table->resize(regionLabels.size());
    unsigned offset = 0;
    for (unsigned block = 0; block < regionLabels.size(); ++block)
    {
        unsigned edgeTotal = edges[block].size();
        bytes->resize(bytes->size() + counts[block] * 2 + edgeTotal + counts[block], 0);

        unsigned edgeCount = 0;
        (*table)[block].entranceCount = static_cast<unsigned char>(counts[block]);
        offset += counts[block];
        (*table)[block].offset = static_cast<unsigned short>(offset);

        int region = 0;
        unsigned centre = offset, back = centre - 1;
        for (; region < counts[block]; ++region)
        {
            WriteByte(back, 255, bytes);
            WriteByte(centre, FindRegionCentreCell(block, region + 1), bytes);
            for (unsigned j = 0; j < edges[block].size(); ++j)
            {
                if (edges[block][j].fromRegion == region)
                {
                    WriteByte(offset + counts[block] * 2 + edgeCount, EncodeEdgeByte(edges[block][j]), bytes);
                    ++edgeCount;
                }
            }
            WriteByte(centre + 1, edgeCount, bytes);
            --back;
            centre += 2;
        }
        offset += edgeCount + (*table)[block].entranceCount * 2;
    }
}

// FUNCTION: 0x00A4F3C0
int MapAbstractionBuilder::CountConnectedEntrances(MapAbstraction *abstraction, unsigned int block,
                                                   unsigned int entrance, std::vector<unsigned int> *visited)
{
    if (((*visited)[block] >> entrance) & 1)
        return 0;

    (*visited)[block] |= 1u << entrance;
    int count = 1;
    std::vector<EdgeRef> neighbours;
    abstraction->Neighbours(block, entrance, &neighbours);
    for (unsigned int i = 0; i < neighbours.size(); ++i)
    {
        count += CountConnectedEntrances(abstraction, neighbours[i].block, neighbours[i].entrance, visited);
    }
    return count;
}

// FUNCTION: 0x00A4F500
int MapAbstractionBuilder::AddEdgeByte(std::vector<unsigned char> *bytes, int start, int count, int fromBlock,
                                       int fromEntrance, int toBlock, int toEntrance)
{
    unsigned char edge = EncodeEdgeByte(fromBlock, toBlock, toEntrance);
    int end = start + count;
    // GOG sign-extends the encoded byte for the duplicate check.
    for (; start < end; ++start)
    {
        if ((*bytes)[start] == static_cast<signed char>(edge))
            return 0;
    }
    bytes->resize(end + 1);
    WriteByte(end, edge, bytes);
    return 1;
}

// FUNCTION: 0x00A4F9A0
int MapAbstractionBuilder::RemoveInteriorRegions(unsigned int col, int row)
{
    unsigned int block = blocksX * row + col;
    ECBase::ECDynArray<int> used;
    int i;
    for (i = 0; i < blockArea; ++i)
        if (static_cast<int>(used.InlineSize()) <= regionLabels[block][i])
            used.resize(regionLabels[block][i] + 1);
    for (i = 0; i < blockArea; ++i)
        if (regionLabels[block][i] > 0 &&
            (i < blockSide || i >= blockArea - blockSide || i % blockSide == 0 || i % blockSide == blockSide - 1))
            used[regionLabels[block][i]] = 1;
    int removed = 0;
    for (i = 0; i < blockArea; ++i)
    {
        if (regionLabels[block][i] > 0 && used[regionLabels[block][i]] == 0)
        {
            ++removed;
            int label = regionLabels[block][i];
            used.RemoveAt(label);
            for (int j = 0; j < blockArea; ++j)
            {
                if (regionLabels[block][j] == label)
                    regionLabels[block][j] = -1;
                else if (regionLabels[block][j] > label)
                    --regionLabels[block][j];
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
    int totalColumn, totalRow;
    totalRow = totalColumn = 0;
    int entranceCount = 0;
    int childCount = 4;
    if (blocksX % 2 == 1 && firstChild % blocksX == blocksX - 1)
        childCount = 2;

    for (int i = 0; i < childCount; ++i)
    {
        for (int entrance = 0; entrance < map->EntranceCount(childOffsets[i] + firstChild); ++entrance)
        {
            int block = childOffsets[i] + firstChild;
            if (ParentEntrance(*offsets, bytes, block, entrance) != index)
                continue;
            int column, row;
            map->EntranceCell(block, entrance, &column, &row);
            totalColumn += column;
            totalRow += row;
            ++entranceCount;

            std::vector<EdgeRef> neighbours;
            map->Neighbours(block, entrance, &neighbours);
            for (unsigned j = 0; j < neighbours.size(); ++j)
            {
                if (ParentBlock(neighbours[j].block) == superBlock)
                    continue;
                edgeCount += AddEdgeByte(bytes, start, edgeCount, superBlock, index, ParentBlock(neighbours[j].block),
                                         ParentEntrance(*offsets, bytes, neighbours[j].block, neighbours[j].entrance));
            }
        }
    }

    if (static_cast<int>(bytes->size()) < offset + 2)
        bytes->resize(offset + 2);
    if (index > 0)
        WriteByte(offset + 1, (*bytes)[offset - 1] + edgeCount, bytes);
    else
        WriteByte(offset + 1, edgeCount, bytes);

    int width = Half();
    // Average each coordinate in whole cells before packing the two 4-bit positions.
    float column = totalColumn / entranceCount - superBlockSide * (superBlock % width);
    float row = totalRow / entranceCount - superBlockSide * (superBlock / width);
    int subColumn = static_cast<int>(16.0 * column / static_cast<float>(superBlockSide));
    int subRow = static_cast<int>(row * 16.0 / static_cast<float>(superBlockSide));
    WriteByte(offset, (subRow & 15) | (subColumn << 4), bytes);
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
            counts[blocksX * row + col] = LabelBlockRegions(col, row);
            counts[blocksX * row + col] -= RemoveInteriorRegions(col, row);
        }
    }
}

// FUNCTION: 0x00A504A0
int MapAbstractionBuilder::ConnectBlockSide(unsigned blockA, unsigned cellA, int stepA, unsigned blockB, unsigned cellB,
                                            int stepB)
{
    int fromBlock = blockA;
    int toBlock = blockB;
    int fromCell = cellA;
    int toCell = cellB;
    int connected = 0;
    for (int i = 0; i < blockSide; ++i)
    {
        if (regionLabels[blockA][fromCell] != -1 && regionLabels[blockB][toCell] != -1)
        {
            if (gridPtr->CanStep(blockSide * (fromBlock / blocksX) + fromCell / blockSide,
                                 blockSide * (fromBlock % blocksX) + fromCell % blockSide,
                                 blockSide * (toBlock / blocksX) + toCell / blockSide,
                                 blockSide * (toBlock % blocksX) + toCell % blockSide))
            {
                AddEdgeRecord(blockA, blockB, regionLabels[blockA][fromCell], regionLabels[blockB][toCell]);
                ++connected;
            }
        }
        fromCell += stepA;
        toCell += stepB;
    }
    return connected;
}

// FUNCTION: 0x00A506C0
void MapAbstractionBuilder::ConnectBlockCorner(unsigned blockA, unsigned blockB, int direction)
{
    int fromBlock = blockA;
    int toBlock = blockB;
    unsigned int fromColumn = blockSide * (fromBlock % blocksX);
    unsigned int fromRow = blockSide * (fromBlock / blocksX);
    unsigned int toColumn = blockSide * (toBlock % blocksX);
    unsigned int toRow = blockSide * (toBlock / blocksX);

    switch (direction)
    {
    case 4:
        if (regionLabels[blockA][blockSide - 1] != -1 && regionLabels[blockA - blocksX][blockArea - 1] != -1 &&
            regionLabels[blockA + 1][0] != -1 && regionLabels[blockA - blocksX + 1][blockArea - blockSide] != -1 &&
            gridPtr->CanStep(fromRow, blockSide - 1 + fromColumn, blockSide - 1 + toRow, toColumn))
        {
            AddEdgeRecord(blockA, blockB, regionLabels[blockA][blockSide - 1],
                          regionLabels[blockA - blocksX + 1][blockArea - blockSide]);
        }
        break;
    case 5:
        if (regionLabels[blockA][blockArea - 1] != -1 && regionLabels[blockA + blocksX][blockSide - 1] != -1 &&
            regionLabels[blockA + 1][blockArea - blockSide] != -1 && regionLabels[blockA + blocksX + 1][0] != -1 &&
            gridPtr->CanStep(fromRow + blockSide - 1, fromColumn + blockSide - 1, toRow, toColumn))
        {
            AddEdgeRecord(blockA, blockB, regionLabels[blockA][blockArea - 1], regionLabels[blockA + blocksX + 1][0]);
        }
        break;
    case 6:
        if (regionLabels[blockA][blockArea - blockSide] != -1 && regionLabels[blocksX + blockA][0] != -1 &&
            regionLabels[blockA - 1][blockArea - 1] != -1 && regionLabels[blockA - 1 + blocksX][blockSide - 1] != -1 &&
            gridPtr->CanStep(fromRow + blockSide - 1, fromColumn, toRow, toColumn + blockSide - 1))
        {
            AddEdgeRecord(blockA, blockB, regionLabels[blockA][blockArea - blockSide],
                          regionLabels[blockA - 1 + blocksX][blockSide - 1]);
        }
        break;
    case 7:
        if (regionLabels[blockA][0] != -1 && regionLabels[blockA - blocksX][blockArea - blockSide] != -1 &&
            regionLabels[blockA - 1][blockSide - 1] != -1 && regionLabels[blockA - blocksX - 1][blockArea - 1] != -1 &&
            gridPtr->CanStep(fromRow, fromColumn, blockSide - 1 + toRow, blockSide - 1 + toColumn))
        {
            AddEdgeRecord(blockA, blockB, regionLabels[blockA][0], regionLabels[blockA - blocksX - 1][blockArea - 1]);
        }
        break;
    }
}

// FUNCTION: 0x00A50AC0
void MapAbstractionBuilder::EncodeSuperLevel(MapAbstraction *map, std::vector<int> *counts, std::vector<Block> *table,
                                             std::vector<unsigned char> *bytes)
{
    int tableCount = table->size();
    // Keeping the unsigned byte count separate preserves VC8's cursor initialization.
    const unsigned initialSize = bytes->size();
    int cursor = initialSize;

    table->resize(SuperBlockCount() + table->size());
    counts->resize(SuperBlockCount(), 0);

    for (int block = 0; block < SuperBlockCount(); ++block)
    {
        int start = cursor;
        int count = (*counts)[block];
        cursor += count * 2;
        (*table)[block + tableCount].offset = static_cast<unsigned short>(start);
        (*table)[block + tableCount].entranceCount = static_cast<unsigned char>((*counts)[block]);

        int pos = start;
        for (int i = 0; i < (*counts)[block]; ++i, pos += 2)
        {
            cursor += EncodeSuperEntrance(map, table, bytes, pos, cursor, block, i);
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
        if (ConnectBlockSide(blocksX * row + col, blockSide - 1, blockSide, blocksX * row + col + 1, 0, blockSide) > 0u)
            right = true;
    }
    if (col > 0)
    {
        if (ConnectBlockSide(blocksX * row + col, 0, blockSide, blocksX * row + col - 1, blockSide - 1, blockSide) > 0u)
            left = true;
    }
    if (row + 1 < blocksY)
    {
        if (ConnectBlockSide(blocksX * row + col, blockArea - blockSide, 1, blocksX * (row + 1) + col, 0, 1) > 0u)
            down = true;
    }
    if (row > 0)
    {
        if (ConnectBlockSide(blocksX * row + col, 0, 1, blocksX * (row - 1) + col, blockArea - blockSide, 1) > 0u)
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

// FUNCTION: 0x00A50FC0
void MapAbstractionBuilder::BuildSuperLevel(MapAbstraction *abstraction, std::vector<Block> *table,
                                            std::vector<unsigned char> *bytes, std::vector<EdgeRef> *entrances)
{
    std::vector<int> counts;
    std::vector<EdgeRef> pending;
    std::vector<EdgeRef> component;
    for (unsigned i = 0; i < entrances->size(); ++i)
    {
        EdgeRef seed;
        seed.block = (*entrances)[i].block;
        seed.entrance = (*entrances)[i].entrance;
        pending.push_back(seed);

        while (!pending.empty())
        {
            int parent = ParentEntrance(*table, bytes, pending.back().block, pending.back().entrance);
            int block = ParentBlock(pending.back().block);
            if (parent != 255)
            {
                pending.pop_back();
                continue;
            }

            if (block >= static_cast<int>(counts.size()))
                counts.resize(block + 1, 0);
            ++counts[block];
            component.push_back(pending.back());
            pending.pop_back();

            while (!component.empty())
            {
                std::vector<EdgeRef> neighbours;
                SetParentEntrance(*table, bytes, component.back().block, component.back().entrance, block,
                                  counts[block] - 1);
                abstraction->Neighbours(component.back().block, component.back().entrance, &neighbours);
                component.pop_back();
                for (unsigned j = 0; j < neighbours.size(); ++j)
                {
                    if (ParentEntrance(*table, bytes, neighbours[j].block, neighbours[j].entrance) != 255)
                        continue;
                    if (ParentBlock(neighbours[j].block) == block)
                        component.push_back(neighbours[j]);
                    else
                        pending.push_back(neighbours[j]);
                }
            }
        }
    }
    EncodeSuperLevel(abstraction, &counts, table, bytes);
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
        int side = static_cast<int>(pow(area, 0.25) * 0.5 + 1.0);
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
    superBlockSide = blockSide * 2;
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
    std::vector<EdgeRef> entrances;
    std::vector<int> counts;
    unsigned int maxIndex = 0;
    MapAbstraction abstraction(gridPtr, blockSide, *table, *bytes);
    unsigned int visitedCount = abstraction.blockColumns * abstraction.blockRows;
    std::vector<unsigned int> visited(visitedCount, 0);
    for (int block = 0; block < abstraction.blockColumns * abstraction.blockRows; ++block)
    {
        for (int entrance = 0; entrance < abstraction.EntranceCount(block); ++entrance)
        {
            if (!((visited[block] >> entrance) & 1))
            {
                EdgeRef entry;
                entry.block = static_cast<unsigned short>(block);
                entry.entrance = static_cast<unsigned short>(entrance);
                entrances.push_back(entry);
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
    Grid *grid = gridPtr;
    int rows = grid->rows;
    int columns = grid->columns;
    int side = blockSide;
    int blockRows = (side + rows - 1) / side;
    int blockColumns = (side + columns - 1) / side;
    blocksY = blockRows;
    blocksX = blockColumns;
    int blockCount = blocksX * blocksY;
    regionLabels.resize(blockCount, std::vector<int>());
    blockCount = blocksX * blocksY;
    edges.resize(blockCount, std::vector<EdgeRecord>());
    for (unsigned int i = 0; i < regionLabels.size(); ++i)
    {
        regionLabels[i].clear();
        regionLabels[i].resize(blockArea, 0);
    }
    CountEntrancesPerBlock();
    ConnectAllBlocks();
    std::vector<Block> blockTable;
    std::vector<unsigned char> bytes;
    EncodeFirstLevel(&blockTable, &bytes);
    BuildSuperLevelFromComponents(&blockTable, &bytes);
    return new MapAbstraction(gridPtr, blockSide, blockTable, bytes);
}
