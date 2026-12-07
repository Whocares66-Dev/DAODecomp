// The original translation unit of the object 0x00A45570..0x00A46590 (tools/tu_map.py), functions in exe order.

#include "PCH/AIPCH.h"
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

// From src/AI/0x00A457E0_Pathfinding_MapAbstractionSearchEnvironment_Cost.cpp
// FUNCTION: 0x00A457E0
float Pathfinding::MapAbstractionSearchEnvironment::Cost(unsigned int param_2, unsigned int param_3,
                                                         unsigned int param_4)
{
    float local_10;
    int local_14;
    int local_4;
    int local_8;
    abstraction->EntranceCell(param_2 >> 16, param_2 & 0xffff, &local_8, &local_4);
    int block = param_3 >> 16;
    abstraction->EntranceCell(block, param_3 & 0xffff, (int *)&param_2, &local_14);

    int a = local_8 > (int)param_2 ? local_8 - (int)param_2 : (int)param_2 - local_8;
    int b = local_4 > local_14 ? local_4 - local_14 : local_14 - local_4;
    if (a > b)
    {
        a = a - b;
        local_10 = (float)b * 1.4142135381698608 + (float)a;
    }
    else
    {
        b = b - a;
        local_10 = (float)a * 1.4142135381698608 + (float)b;
    }

    if (param_3 == param_4 || local_10 == 0.0f)
        return local_10;
    {
        {
            unsigned char uVar1 = grid->CellKind(local_14, param_2);
            int cnt = abstraction->EntranceCount(block);
            if (cnt != 1)
            {
                local_10 = local_10 + 1.0;
            }
            if (grid->CellCounter(local_14, param_2) != 0)
            {
                param_3 = abstraction->blockSize * 2;
                local_10 = (float)(int)param_3 + local_10;
            }
            if (grid != 0)
            {
                unsigned char kind = grid->CellKind(local_14, param_2);
                bool penalty = false;
                if (kind >= 8 || uVar1 == 6)
                {
                    penalty = true;
                }
                else
                {
                    int ring = grid->CellRingCounter(local_14, param_2);
                    if (ring != 0)
                    {
                        penalty = true;
                    }
                    else if ((unsigned char)wide != ring)
                    {
                        bool ok =
                            grid->CanStepOnto(local_14 + 1, param_2) && grid->CanStepOnto(local_14 - 1, param_2) &&
                            grid->CanStepOnto(local_14, param_2 + 1) && grid->CanStepOnto(local_14, param_2 - 1) &&
                            grid->CanStepOnto(local_14 + 1, param_2 + 1) &&
                            grid->CanStepOnto(local_14 + 1, param_2 - 1) &&
                            grid->CanStepOnto(local_14 - 1, param_2 + 1) &&
                            grid->CanStepOnto(local_14 - 1, param_2 - 1);
                        if (!ok)
                            penalty = true;
                    }
                }
                if (penalty)
                {
                    *(volatile unsigned int *)&param_3 = abstraction->blockSize * 2;
                    local_10 = (float)(int)param_3 + local_10;
                }
            }
        }
    }
    return local_10;
}

// From
// src/AI/0x00A45A70_Pathfinding_MapSearchEnvironment_MapSearchEnvironment.cpp
// FUNCTION: 0x00A45A70
Pathfinding::MapSearchEnvironment::MapSearchEnvironment(Pathfinding::Grid *grid, Pathfinding::Pathfinder *pathfinder)
{
    field_0x4 = false;
    *(bool *)&field_0x8 = false;
    field_0xC = grid;
    this->pathfinder = pathfinder;
}

// From src/AI/0x00A45AA0_Pathfinding_MapSearchEnvironment_Cost.cpp
// FUNCTION: 0x00A45AA0
float Pathfinding::MapSearchEnvironment::Cost(unsigned int from, unsigned int to, unsigned int goal)
{
    static float s_cellFlagCostWeight = 3.0f;
    int a = (int)(from >> 0x10);
    int b = (int)(to >> 0x10);
    int c = (int)(from & 0xffff);
    int d = (int)(to & 0xffff);
    int iVar5;
    int iVar7;
    float cost;
    if (a > b)
        iVar5 = a - b;
    else
        iVar5 = b - a;
    if (c > d)
        iVar7 = c - d;
    else
        iVar7 = d - c;
    if (iVar5 > iVar7)
    {
        int iVar8 = iVar5 - iVar7;
        cost = (float)iVar7 * 1.5 + (float)iVar8;
    }
    else
    {
        int iVar8 = iVar7 - iVar5;
        cost = (float)iVar5 * 1.5 + (float)iVar8;
    }
    double result = cost;
    if (!*(bool *)&field_0x8 && to != goal && result != 0.0f)
    {
        unsigned char k = ((Grid *)field_0xC)->CellKind(d, b);
        Pathfinder *p = pathfinder;
        if (p == 0 || p->flag0C0 == 0)
        {
            if (k == 6)
                cost += 7.0;
            if (((Grid *)field_0xC)->CellRingCounter(d, b) != 0)
                cost = (float)((Grid *)field_0xC)->CellRingCounter(d, b) * s_cellFlagCostWeight + cost;
        }
        else if (k == 5)
        {
            cost += 7.0;
            goto done;
        }
        if (k == 7)
            cost += 8.0;
    done:
        if (((Grid *)field_0xC)->CellKind(d + 1, b + 1) >= 8)
            cost += 1.0;
        if (((Grid *)field_0xC)->CellKind(d - 1, b - 1) >= 8)
            cost += 1.0;
        if (((Grid *)field_0xC)->CellKind(d + 1, b - 1) >= 8)
            cost += 1.0;
        if (((Grid *)field_0xC)->CellKind(d - 1, b + 1) >= 8)
            cost += 1.0;
        if (((Grid *)field_0xC)->CellKind(d + 1, b + 1) == 7 || ((Grid *)field_0xC)->CellKind(d - 1, b - 1) == 7 ||
            ((Grid *)field_0xC)->CellKind(d + 1, b - 1) == 7 || ((Grid *)field_0xC)->CellKind(d - 1, b + 1) == 7)
            cost += 1.0;
        if (((Grid *)field_0xC)->CellCounter(d, b) != 0)
            cost += 2.0;
        return cost;
    }
    return cost;
}

using namespace Pathfinding;

namespace Pathfinding
{
struct RouteVectorAccess : std::vector<unsigned int>
{
    bool Empty() const
    {
        return (_Myfirst == 0 ? 0 : _Mylast - _Myfirst) == 0;
    }
    unsigned int &At(unsigned int i)
    {
        if (!(i < (unsigned int)(_Myfirst == 0 ? 0 : _Mylast - _Myfirst)))
            _invalid_parameter_noinfo();
        return _Myfirst[i];
    }
    void Push(const unsigned int &val)
    {
        if ((unsigned int)(_Myfirst == 0 ? 0 : _Mylast - _Myfirst) < capacity())
            _Mylast = _Ufill(_Mylast, 1, val);
        else
            insert(end(), val);
    }
};

} // namespace Pathfinding

// FUNCTION: 0x00A45CD0
int Pathfinding::MapAbstraction::HasSecondLevel()
{
    int *first = ((int *)Storage(blocks).first);
    int size;
    if (first == 0)
    {
        size = 0;
    }
    else
    {
        size = (int)(((int *)Storage(blocks).last) - first);
    }
    return (size != blockRows * blockColumns) ? 1 : 0;
}

// FUNCTION: 0x00A45D10
void Pathfinding::MapSuperAbstractionSearchEnvironment::GetSuccessors(unsigned int node, void *outNodes)
{
    std::vector<SuperPair> nbrs;
    ((MapAbstraction *)field_0x8)->SuperNeighbours(node >> 16, node & 0xffff, &nbrs);
    std::vector<unsigned int> *out = (std::vector<unsigned int> *)outNodes;
    for (unsigned int i = 0; i < nbrs.size(); i++)
    {
        const SuperPair &v = nbrs[i];
        unsigned int l = nbrs[i].lo;
        node = ((unsigned int)v.hi << 16) | l;
        out->push_back(node);
    }
}

// FUNCTION: 0x00A45E40
Pathfinding::MapAbstractionSearchEnvironment::MapAbstractionSearchEnvironment(void *abstraction, void *grid)
    : abstraction(static_cast<MapAbstraction *>(abstraction)), grid(static_cast<Grid *>(grid))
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
void Pathfinding::MapAbstractionSearchEnvironment::GetSuccessors(unsigned int node, void *outNodes)
{
    std::vector<unsigned int> *out = static_cast<std::vector<unsigned int> *>(outNodes);
    std::vector<std::pair<unsigned short, unsigned short> > cand;
    MapAbstraction *abstraction = this->abstraction;
    abstraction->Neighbours(node >> 16, node & 0xffff, &cand);
    for (unsigned int i = 0; i < cand.size(); ++i)
    {
        if (!((RouteVectorAccess &)routeMask).Empty() && !this->abstraction->IsRoot())
        {
            int pe = this->abstraction->ParentEntrance(cand[i].first, cand[i].second);
            int pb = this->abstraction->ParentBlock(cand[i].first);
            if (((RouteVectorAccess &)routeMask).At(pb) & (1u << pe))
            {
                node = (cand[i].first << 16) | cand[i].second;
                out->push_back(node);
            }
        }
        else
        {
            node = (cand[i].first << 16) | cand[i].second;
            out->push_back(node);
        }
    }
}

// FUNCTION: 0x00A461A0
void Pathfinding::MapSearchEnvironment::GetSuccessors(unsigned node, void *outNodes)
{

    std::vector<unsigned> *out = (std::vector<unsigned> *)outNodes;
    int col = node >> 16;
    int row = node & 65535;
    int toRow, toCol;
    bool east = false, west = false, south = false, eastDoor = false, westDoor = false, southDoor = false,
         northDoor = false;
    toRow = row;
    toCol = col + 1;
    if (((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
        (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
    {
        east = true;
        node = ((col + 1) << 16) | row;
        out->push_back(node);
        if (((Grid *)field_0xC)->CellKind(toRow, toCol) == 7)
            eastDoor = true;
    }
    toRow = row;
    toCol = col - 1;
    if (((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
        (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
    {
        west = true;
        node = ((col - 1) << 16) | row;
        out->push_back(node);
        if (((Grid *)field_0xC)->CellKind(toRow, toCol) == 7)
            westDoor = true;
    }
    toRow = row + 1;
    toCol = col;
    if (((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
        (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
    {
        node = (col << 16) | (row + 1);
        south = true;
        out->push_back(node);
        if (((Grid *)field_0xC)->CellKind(toRow, toCol) == 7)
            southDoor = true;
    }
    toRow = row - 1;
    toCol = col;
    if (((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
        (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
    {
        node = (col << 16) | (row - 1);
        out->push_back(node);
        if (((Grid *)field_0xC)->CellKind(row - 1, col) == 7)
            northDoor = true;
        toRow = row - 1;
        toCol = col - 1;
        if (west && !northDoor && !westDoor && ((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
            (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
        {
            node = ((col - 1) << 16) | (row - 1);
            out->push_back(node);
        }
        toRow = row - 1;
        toCol = col + 1;
        if (east && !northDoor && !eastDoor && ((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
            (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
        {
            node = ((col + 1) << 16) | (row - 1);
            out->push_back(node);
        }
    }
    if (south)
    {
        toRow = row + 1;
        toCol = col - 1;
        if (west && !southDoor && !westDoor && ((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
            (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
        {
            node = ((col - 1) << 16) | (row + 1);
            out->push_back(node);
        }
        toRow = row + 1;
        toCol = col + 1;
        if (east && !southDoor && !eastDoor && ((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
            (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
        {
            node = ((col + 1) << 16) | (row + 1);
            out->push_back(node);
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
        unsigned short node = (unsigned short)(((RouteVectorAccess *)route)->At(i) >> 16);
        unsigned int *p = &((RouteVectorAccess *)mask)->At(node);
        unsigned int bit = 1u << (unsigned char)((RouteVectorAccess *)route)->At(i);
        *p = *p | bit;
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
