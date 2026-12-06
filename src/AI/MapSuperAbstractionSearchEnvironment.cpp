// The original translation unit of the object 0x00A455A0..0x00A457E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AIPCH.h"
#define PATHFINDING_SEARCH_ENVIRONMENT_IMPLEMENTATION
#include <limits>
#include "Pathfinding/Grid.h"
#include "Pathfinding/MapAbstraction.h"
#include "Pathfinding/SearchEnvironment.h"
#include "Pathfinding/MapSearchEnvironment.h"
#include "Pathfinding/MapSuperAbstractionSearchEnvironment.h"

// Pathfinding search environment constants in .rdata (0x00B59288..0x00B592B0).
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const float kSearchEnvEpsilon = 1e-6f;           // 0x00B59288
extern const float kSearchEnvPi = 3.1415927f;           // 0x00B5928C
extern const float kSearchEnvMinCellSize = 0.01f;       // 0x00B59290
extern const float kSearchEnvHalfCell = 0.5f;           // 0x00B59294
extern const float kSearchEnvSuperBlockScale = 2.0f;    // 0x00B59298
extern const float kSearchEnvCellFlagCostWeight = 3.0f; // 0x00B5929C
extern const float kSearchEnvDoorCellCostWeight = 7.0f; // 0x00B592A0
extern const float kSearchEnvBlockedCellCost = 8.0f;    // 0x00B592A4
extern const float kSearchEnvUnitStepCost = 1.0f;       // 0x00B592A8
extern const float kSearchEnvDefaultCostScale = 1.0f;   // 0x00B592AC

const float Pathfinding::Grid::s_defaultCellSize = 0.75f;

// FUNCTION: 0x00AD48A0 `dynamic initializer for 'Pathfinding::Grid::s_infinityClear''
float Pathfinding::Grid::s_infinityClear = std::numeric_limits<float>::infinity();

// FUNCTION: 0x00A45570
bool Pathfinding::MapSearchEnvironment::IsDoorCell(unsigned int node)
{
    char cVar1 = ((Grid *)field_0xC)->CellKind(node & 0xffff, node >> 0x10);
    return cVar1 == 7;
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
    field_0x8 = abstraction;
    field_0xC = grid;
}

// From
// src/AI/0x00A45670_Pathfinding_MapSuperAbstractionSearchEnvironment_Cost.cpp
// FUNCTION: 0x00A45670
float Pathfinding::MapSuperAbstractionSearchEnvironment::Cost(unsigned a, unsigned b, unsigned c)
{
    int local_8, local_4, local_10, local_c;
    field_0x8->SuperEntranceCell(a >> 16, a & 0xffff, &local_8, &local_4);
    field_0x8->SuperEntranceCell(b >> 16, b & 0xffff, &local_10, &local_c);
    int dx = local_8 > local_10 ? local_8 - local_10 : local_10 - local_8;
    int dy = local_4 > local_c ? local_4 - local_c : local_c - local_4;
    float r;
    if (dx > dy)
    {
        r = (float)dy * 1.4142135381698608 + (float)(dx - dy);
    }
    else
    {
        r = (float)dx * 1.4142135381698608 + (float)(dy - dx);
    }
    if (b == c || r == 0.0f)
        return r;
    {
        {
            int n = field_0xC->CellCounter(local_c, local_10);
            if (n != 0)
            {
                int s = field_0x8->SuperBlockCells();
                r = (float)(s * 2) + r;
            }
            if (field_0xC != 0 &&
                (field_0xC->CellKind(local_c, local_10) >= 8 || field_0xC->CellKind(local_c, local_10) == 6 ||
                 field_0xC->CellRingCounter(local_c, local_10) != 0))
            {
                int s = field_0x8->SuperBlockCells();
                r = (float)(s * 2) + r;
            }
        }
    }
    return r;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool Pathfinding::MapSuperAbstractionSearchEnvironment::IsDoorCell(unsigned int)
{
    return 0;
}
