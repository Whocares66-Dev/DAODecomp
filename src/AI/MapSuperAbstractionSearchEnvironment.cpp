#include "Pathfinding/MapSuperAbstractionSearchEnvironment.h"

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

// From
// src/AI/0x00A45D10_Pathfinding_MapSuperAbstractionSearchEnvironment_GetSuccessors.cpp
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
