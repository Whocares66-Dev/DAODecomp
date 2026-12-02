// The original translation unit of the object 0x00A457E0..0x00A45CD0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define PATHFINDING_MAP_ABSTRACTION_SEARCH_ENVIRONMENT_IMPLEMENTATION
#include "Pathfinding/MapAbstractionSearchEnvironment.h"

namespace std
{
template <> unsigned int vector<unsigned int>::size() const;

template <> void vector<unsigned int>::resize(unsigned int, unsigned int);

} // namespace std

namespace Pathfinding
{
// Preserve the checked inline operations while size() remains an external call.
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

#include "Pathfinding/MapSearchEnvironment.h"
#include <vector>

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

// The original destructor omits the derived vptr store.
// Apply novtable after compiling the constructor, which initializes that vptr.

namespace Pathfinding
{
class __declspec(novtable) MapAbstractionSearchEnvironment;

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
