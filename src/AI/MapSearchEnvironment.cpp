#include "Pathfinding/MapSearchEnvironment.h"

#include <vector>

// From src/AI/0x00A45570_Pathfinding_MapSearchEnvironment_IsDoorCell.cpp
// FUNCTION: 0x00A45570
bool Pathfinding::MapSearchEnvironment::IsDoorCell(unsigned int node)
{
    char cVar1 = ((Grid *)field_0xC)->CellKind(node & 0xffff, node >> 0x10);
    return cVar1 == 7;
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

// From src/AI/0x00A461A0_Pathfinding_MapSearchEnvironment_GetSuccessors.cpp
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
