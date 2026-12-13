// The original translation unit of the object 0x00A45570..0x00A46590 (tools/tu_map.py), functions in exe order.

#include "PCH/AIPCH.h"
#include "Math/MathEpsilon.h"
#include "Math/MathPi.h"
#define PATHFINDING_SEARCH_ENVIRONMENT_IMPLEMENTATION
#define PATHFINDING_MAP_ABSTRACTION_SEARCH_ENVIRONMENT_IMPLEMENTATION
#include <limits>
#include <deque>
#include <vector>
#include "Pathfinding/Grid.h"
#include "Pathfinding/MapAbstraction.h"
#include "Pathfinding/SearchEnvironment.h"
#include "Pathfinding/MapSearchEnvironment.h"
#include "Pathfinding/MapAbstractionSearchEnvironment.h"
#include "Pathfinding/MapSuperAbstractionSearchEnvironment.h"
#include "Pathfinding/World.h"

void __cdecl _invalid_parameter_noinfo();

// Pathfinding search environment constants in .rdata (0x00B59288..0x00B592B0).
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const float kSearchEnvMinCellSize = 0.01f;       // 0x00B59290
extern const float kSearchEnvHalfCell = 0.5f;           // 0x00B59294
extern const float kSearchEnvSuperBlockScale = 2.0f;    // 0x00B59298
extern const float kSearchEnvCellFlagCostWeight = 3.0f; // 0x00B5929C
extern const float kSearchEnvDoorCellCostWeight = 7.0f; // 0x00B592A0
extern const float kSearchEnvBlockedCellCost = 8.0f;    // 0x00B592A4
extern const float kSearchEnvUnitStepCost = 1.0f;       // 0x00B592A8
extern const float kSearchEnvDefaultCostScale = 1.0f;   // 0x00B592AC

const float Pathfinding::Grid::s_defaultCellSize = 0.75f;

// FUNCTION: 0x00A45570
bool Pathfinding::MapSearchEnvironment::IsDoorCell(unsigned int node)
{
    return grid->CellKind(node & 0xffff, node >> 16) == 7;
}

// From src/AI/0x00A455A0_Pathfinding_Grid_CanStepOnto.cpp
// FUNCTION: 0x00A455A0
bool Pathfinding::Grid::CanStepOnto(unsigned row, unsigned column)
{
    unsigned char kind = CellKind(row, column);
    return kind < 8;
}

// FUNCTION: 0x00A455C0
bool Pathfinding::Grid::CanStep(unsigned fromRow, unsigned fromColumn, unsigned toRow, unsigned toColumn)
{
    static const float s_maxStepHeight = 0.5f; // 0x00B592B0
    return CellKind(fromRow, fromColumn) < 9 && CellKind(toRow, toColumn) < 8 &&
           CellHeightDifference(fromRow, fromColumn, toRow, toColumn) <= s_maxStepHeight;
}

// From src/AI/0x00A45620_Pathfinding_SearchEnvironment_SearchEnvironment.cpp
// FUNCTION: 0x00A45620
inline Pathfinding::SearchEnvironment::~SearchEnvironment()
{
}

// From
// src/AI/0x00A45650_Pathfinding_MapSuperAbstractionSearchEnvironment_MapSuperAbstractionSearchEnviro.cpp
// FUNCTION: 0x00A45650
Pathfinding::MapSuperAbstractionSearchEnvironment::MapSuperAbstractionSearchEnvironment(MapAbstraction *abstraction,
                                                                                        Grid *grid)
{
    this->abstraction = abstraction;
    this->grid = grid;
}

static __forceinline float GridDistance(int fromColumn, int fromRow, int column, int row, float diagonalCost)
{
    int dx = fromColumn > column ? fromColumn - column : column - fromColumn;
    int dy = fromRow > row ? fromRow - row : row - fromRow;
    if (dx > dy)
        return dy * diagonalCost + (dx - dy);
    return dx * diagonalCost + (dy - dx);
}

// From
// src/AI/0x00A45670_Pathfinding_MapSuperAbstractionSearchEnvironment_Cost.cpp
// FUNCTION: 0x00A45670
float Pathfinding::MapSuperAbstractionSearchEnvironment::Cost(unsigned from, unsigned to, unsigned goal)
{
    int fromColumn, fromRow, column, row;
    abstraction->SuperEntranceCell(from >> 16, from & 0xffff, &fromColumn, &fromRow);
    abstraction->SuperEntranceCell(to >> 16, to & 0xffff, &column, &row);
    float cost = GridDistance(fromColumn, fromRow, column, row, 1.41421356f);
    if (to == goal || cost == 0.0f)
        return cost;
    if (grid->CellCounter(row, column) != 0)
        cost += abstraction->SuperBlockCells() * 2;
    if (grid && (grid->CellKind(row, column) >= 8 || grid->CellKind(row, column) == 6 ||
                 grid->CellRingCounter(row, column) != 0))
        cost += abstraction->SuperBlockCells() * 2;
    return cost;
}

// From src/AI/0x00A457E0_Pathfinding_MapAbstractionSearchEnvironment_Cost.cpp
// FUNCTION: 0x00A457E0
float Pathfinding::MapAbstractionSearchEnvironment::Cost(unsigned int from, unsigned int to, unsigned int goal)
{
    int row;
    int column;
    int fromRow;
    int fromColumn;
    abstraction->EntranceCell(from >> 16, from & 0xffff, &fromColumn, &fromRow);
    int block = to >> 16;
    abstraction->EntranceCell(block, to & 0xffff, &column, &row);

    float cost = GridDistance(fromColumn, fromRow, column, row, 1.41421356f);

    if (to == goal || cost == 0.0f)
        return cost;
    unsigned char cellKind = grid->CellKind(row, column);
    if (abstraction->EntranceCount(block) != 1)
        cost += 1.0;
    if (grid->CellCounter(row, column) != 0)
    {
        cost += abstraction->blockSize * 2;
    }
    if (grid != 0)
    {
        unsigned char kind = grid->CellKind(row, column);
        bool penalty = false;
        if (kind >= 8 || cellKind == 6)
        {
            penalty = true;
        }
        else
        {
            int ring = grid->CellRingCounter(row, column);
            if (ring != 0)
            {
                penalty = true;
            }
            else if (wide)
            {
                bool ok = grid->CanStepOnto(row + 1, column) && grid->CanStepOnto(row - 1, column) &&
                          grid->CanStepOnto(row, column + 1) && grid->CanStepOnto(row, column - 1) &&
                          grid->CanStepOnto(row + 1, column + 1) && grid->CanStepOnto(row + 1, column - 1) &&
                          grid->CanStepOnto(row - 1, column + 1) && grid->CanStepOnto(row - 1, column - 1);
                if (!ok)
                    penalty = true;
            }
        }
        if (penalty)
        {
            cost += abstraction->blockSize * 2;
        }
    }
    return cost;
}

// From
// src/AI/0x00A45A70_Pathfinding_MapSearchEnvironment_MapSearchEnvironment.cpp
// FUNCTION: 0x00A45A70
Pathfinding::MapSearchEnvironment::MapSearchEnvironment(Pathfinding::Grid *grid, Pathfinding::Pathfinder *pathfinder)
{
    wide = false;
    ignoreCellPenalties = false;
    this->grid = grid;
    this->pathfinder = pathfinder;
}

// From src/AI/0x00A45AA0_Pathfinding_MapSearchEnvironment_Cost.cpp
// FUNCTION: 0x00A45AA0
float Pathfinding::MapSearchEnvironment::Cost(unsigned int from, unsigned int to, unsigned int goal)
{
    static float s_cellFlagCostWeight = 3.0f;
    int fromColumn = from >> 16;
    int column = to >> 16;
    int fromRow = from & 0xffff;
    int row = to & 0xffff;
    float cost = GridDistance(fromColumn, fromRow, column, row, 1.5f);
    if (!ignoreCellPenalties && to != goal && cost != 0.0f)
    {
        unsigned char kind = grid->CellKind(row, column);
        if (!pathfinder || !pathfinder->flag0C0)
        {
            if (kind == 6)
                cost += 7.0;
            if (grid->CellRingCounter(row, column) != 0)
                cost = grid->CellRingCounter(row, column) * s_cellFlagCostWeight + cost;
        }
        else if (kind == 5)
        {
            cost += 7.0;
        }
        if (kind == 7)
            cost += 8.0;
        if (grid->CellKind(row + 1, column + 1) >= 8)
            cost += 1.0;
        if (grid->CellKind(row - 1, column - 1) >= 8)
            cost += 1.0;
        if (grid->CellKind(row + 1, column - 1) >= 8)
            cost += 1.0;
        if (grid->CellKind(row - 1, column + 1) >= 8)
            cost += 1.0;
        if (grid->CellKind(row + 1, column + 1) == 7 || grid->CellKind(row - 1, column - 1) == 7 ||
            grid->CellKind(row + 1, column - 1) == 7 || grid->CellKind(row - 1, column + 1) == 7)
            cost += 1.0;
        if (grid->CellCounter(row, column) != 0)
            cost += 2.0;
        return cost;
    }
    return cost;
}

using namespace Pathfinding;

// FUNCTION: 0x00A45CD0
int Pathfinding::MapAbstraction::HasSecondLevel()
{
    return !IsRoot();
}

// FUNCTION: 0x00A45D10
void Pathfinding::MapSuperAbstractionSearchEnvironment::GetSuccessors(unsigned int node,
                                                                      std::vector<unsigned int> *outNodes)
{
    std::vector<EdgeRef> nbrs;
    abstraction->SuperNeighbours(node >> 16, node & 0xffff, &nbrs);
    for (unsigned int i = 0; i < nbrs.size(); i++)
    {
        const EdgeRef &edge = nbrs[i];
        const unsigned int entrance = nbrs[i].entrance;
        node = (static_cast<unsigned int>(edge.block) << 16) | entrance;
        outNodes->push_back(node);
    }
}

// FUNCTION: 0x00A45E40
Pathfinding::MapAbstractionSearchEnvironment::MapAbstractionSearchEnvironment(MapAbstraction *abstraction, Grid *grid)
    : abstraction(abstraction), grid(grid)
{
}

// The original destructor omits the derived vptr store.
// Apply novtable after compiling the constructor, which initializes that vptr.

namespace Pathfinding
{
class __declspec(novtable) MapAbstractionSearchEnvironment;

}

// FUNCTION: 0x00A45EA0
Pathfinding::MapAbstractionSearchEnvironment::~MapAbstractionSearchEnvironment()
{
}

// FUNCTION: 0x00A45F20
void Pathfinding::MapAbstractionSearchEnvironment::GetSuccessors(unsigned int node, std::vector<unsigned int> *outNodes)
{
    std::vector<EdgeRef> cand;
    MapAbstraction *abstraction = this->abstraction;
    abstraction->Neighbours(node >> 16, node & 0xffff, &cand);
    for (unsigned int i = 0; i < cand.size(); ++i)
    {
        if (!routeMask.empty() && !this->abstraction->IsRoot())
        {
            int pe = this->abstraction->ParentEntrance(cand[i].block, cand[i].entrance);
            int pb = this->abstraction->ParentBlock(cand[i].block);
            if (routeMask[pb] & (1u << pe))
            {
                node = (static_cast<unsigned int>(cand[i].block) << 16) | cand[i].entrance;
                outNodes->push_back(node);
            }
        }
        else
        {
            node = (static_cast<unsigned int>(cand[i].block) << 16) | cand[i].entrance;
            outNodes->push_back(node);
        }
    }
}

// FUNCTION: 0x00A461A0
void Pathfinding::MapSearchEnvironment::GetSuccessors(unsigned node, std::vector<unsigned int> *outNodes)
{
    int col = node >> 16;
    int row = node & 0xffff;
    int toRow, toCol;
    bool east = false, west = false, south = false, eastDoor = false, westDoor = false, southDoor = false,
         northDoor = false;
    toRow = row;
    toCol = col + 1;
    if (grid->CanStep(row, col, toRow, toCol) && (!wide || !grid->CellRingCounter(toRow, toCol)))
    {
        east = true;
        node = ((col + 1) << 16) | row;
        outNodes->push_back(node);
        if (grid->CellKind(toRow, toCol) == 7)
            eastDoor = true;
    }
    toRow = row;
    toCol = col - 1;
    if (grid->CanStep(row, col, toRow, toCol) && (!wide || !grid->CellRingCounter(toRow, toCol)))
    {
        west = true;
        node = ((col - 1) << 16) | row;
        outNodes->push_back(node);
        if (grid->CellKind(toRow, toCol) == 7)
            westDoor = true;
    }
    toRow = row + 1;
    toCol = col;
    if (grid->CanStep(row, col, toRow, toCol) && (!wide || !grid->CellRingCounter(toRow, toCol)))
    {
        node = (col << 16) | (row + 1);
        south = true;
        outNodes->push_back(node);
        if (grid->CellKind(toRow, toCol) == 7)
            southDoor = true;
    }
    toRow = row - 1;
    toCol = col;
    if (grid->CanStep(row, col, toRow, toCol) && (!wide || !grid->CellRingCounter(toRow, toCol)))
    {
        node = (col << 16) | (row - 1);
        outNodes->push_back(node);
        if (grid->CellKind(row - 1, col) == 7)
            northDoor = true;
        toRow = row - 1;
        toCol = col - 1;
        if (west && !northDoor && !westDoor && grid->CanStep(row, col, toRow, toCol) &&
            (!wide || !grid->CellRingCounter(toRow, toCol)))
        {
            node = ((col - 1) << 16) | (row - 1);
            outNodes->push_back(node);
        }
        toRow = row - 1;
        toCol = col + 1;
        if (east && !northDoor && !eastDoor && grid->CanStep(row, col, toRow, toCol) &&
            (!wide || !grid->CellRingCounter(toRow, toCol)))
        {
            node = ((col + 1) << 16) | (row - 1);
            outNodes->push_back(node);
        }
    }
    if (south)
    {
        toRow = row + 1;
        toCol = col - 1;
        if (west && !southDoor && !westDoor && grid->CanStep(row, col, toRow, toCol) &&
            (!wide || !grid->CellRingCounter(toRow, toCol)))
        {
            node = ((col - 1) << 16) | (row + 1);
            outNodes->push_back(node);
        }
        toRow = row + 1;
        toCol = col + 1;
        if (east && !southDoor && !eastDoor && grid->CanStep(row, col, toRow, toCol) &&
            (!wide || !grid->CellRingCounter(toRow, toCol)))
        {
            node = ((col + 1) << 16) | (row + 1);
            outNodes->push_back(node);
        }
    }
}

// FUNCTION: 0x00A464D0
void Pathfinding::MapAbstractionSearchEnvironment::SetRouteMask(std::vector<unsigned int> *route)
{
    std::vector<unsigned int> *mask = &routeMask;
    mask->resize(0, 0);
    unsigned int words = abstraction->GetMaskWordCount();
    mask->resize(words, 0);
    for (unsigned int i = 0; i < route->size(); ++i)
    {
        unsigned int block = (*route)[i] >> 16;
        unsigned int &bits = (*mask)[block];
        unsigned int bit = 1u << ((*route)[i] & 0xff);
        bits |= bit;
    }
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool Pathfinding::MapSuperAbstractionSearchEnvironment::IsDoorCell(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool Pathfinding::MapAbstractionSearchEnvironment::IsDoorCell(unsigned int)
{
    return 0;
}
