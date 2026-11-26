#include "Pathfinding/MapAbstractionBuilder.h"
#include <vector>
#include <stdlib.h>
#include "Pathfinding/Grid.h"

using namespace Pathfinding;

void __cdecl _invalid_parameter_noinfo();

struct CellCoordinates { int row, column; };

__forceinline CellCoordinates CellPosition(int side, int blockRow, int blockColumn, int cell) {
    CellCoordinates c;
    c.column = side * blockColumn + cell % side;
    c.row = side * blockRow + cell / side;
    return c;
}

__forceinline unsigned char CellKindAt(Grid* grid, CellCoordinates c) {
    return grid->CellKind(c.row, c.column);
}


// From src/AI/0x00A4E580_Pathfinding_MapAbstractionBuilder_SuperBlockCount.cpp
// FUNCTION: 0x00A4E580
int Pathfinding::MapAbstractionBuilder::SuperBlockCount()
{
    return ((blocksY - 1) / 2) * ((blocksX + 1) / 2) + 1 + (blocksX - 1) / 2;
}

// From src/AI/0x00A4E620_Pathfinding_MapAbstractionBuilder_FloodFillRegion.cpp
// FUNCTION: 0x00A4E620
void MapAbstractionBuilder::FloodFillRegion(int block, int cell, int label)
{
    while (true) {
        int colBase = blockSide * (block % blocksX);
        int rowBase = blockSide * (block / blocksX);
        int row = cell / blockSide + rowBase;
        if (gridPtr->CellKind(row, cell % blockSide + colBase) >= 8)
            break;
        if (listB[block][cell] != 0)
            return;
        listB[block][cell] = label;
        if (cell + blockSide < blockArea) {
            int col = cell % blockSide + colBase;
            int row = cell / blockSide + rowBase;
            if (gridPtr->CanStep(row, col, row + 1, col))
                FloodFillRegion(block, cell + blockSide, label);
        }
        if (cell - blockSide >= 0) {
            int col = cell % blockSide + colBase;
            int row = cell / blockSide + rowBase;
            if (gridPtr->CanStep(row, col, row - 1, col))
                FloodFillRegion(block, cell - blockSide, label);
        }
        if ((cell + 1) % blockSide != 0) {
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

// From src/AI/0x00A4E890_Pathfinding_MapAbstractionBuilder_FindRegionCentreCell.cpp
// FUNCTION: 0x00A4E890
int MapAbstractionBuilder::FindRegionCentreCell(int block, int label)
{
    int centreColumn = 0;
    int centreRow = 0;
    int count = 0;
    int offset = 0;
    int row;

    if (blockSide > 0) {
        do {
            row = 0;
            if (blockSide > 0) {
                do {
                    if (listB[block][blockSide * row + offset] == label) {
                        centreColumn += offset;
                        centreRow += row;
                        ++count;
                    }
                    ++row;
                } while (row < blockSide);
            }
            ++offset;
        } while (offset < blockSide);
        if (count != 0) {
            centreColumn /= count;
            centreRow /= count;
        }
    }

    int bestDistance = blockArea;
    int bestCell = -1;
    int column = 0;
    if (blockSide > 0) {
        do {
            offset = 0;
            if (blockSide > 0) {
                do {
                    if (listB[block][blockSide * offset + column] == label) {
                        int dist = abs(column - centreColumn) + abs(offset - centreRow);
                        if (dist < bestDistance) {
                            int gridCol = blockSide * (block % blocksX) + column;
                            int gridRow = blockSide * (block / blocksX) + offset;
                            Grid* grid = gridPtr;
                            unsigned char kind = grid->CellKind(gridRow, gridCol);
                            if (kind < 8) {
                                bestDistance = dist;
                                bestCell = blockSide * offset + column;
                            } else if (bestCell == -1) {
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

// From src/AI/0x00A4EAC0_Pathfinding_MapAbstractionBuilder_LabelBlockRegions.cpp
// FUNCTION: 0x00A4EAC0
int MapAbstractionBuilder::LabelBlockRegions(int blockColumn, int blockRow)
{
    int block = blocksX * blockRow + blockColumn;
    int label = 1;
    int cell = 0;
    if (blockArea > 0) {
        do {
            int side = blockSide;
            unsigned char kind = CellKindAt(gridPtr, CellPosition(side, blockRow, blockColumn, cell));
            if (kind >= 8) {
                listB[block][cell] = -1;
            } else {
                if (listB[block][cell] == 0) {
                    FloodFillRegion(block, cell, label);
                    label = label + 1;
                }
            }
            cell = cell + 1;
        } while (cell < blockArea);
    }
    return label - 1;
}

// From src/AI/0x00A51C20_Pathfinding_MapAbstractionBuilder_ConnectAllBlocks.cpp
// FUNCTION: 0x00A51C20
void MapAbstractionBuilder::ConnectAllBlocks()
{
    for (int col = 0; col < blocksX; ++col) {
        for (int row = 0; row < blocksY; ++row) {
            ConnectBlockToNeighbours(col, row);
        }
    }
}
