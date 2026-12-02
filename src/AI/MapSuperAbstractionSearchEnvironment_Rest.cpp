#include "Pathfinding/MapSuperAbstractionSearchEnvironment.h"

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
