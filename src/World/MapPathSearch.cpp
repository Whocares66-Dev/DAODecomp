#include "MapPathSearch.h"

namespace ECBase
{
template <class T> T ECDynArray<T>::s_default;
}

#include <stddef.h>
namespace
{
typedef MapPathSearch StdLayoutClass0;
typedef char StdOffset0_map[offsetof(StdLayoutClass0, map) == 0x0 ? 1 : -1];
typedef char StdOffset0_resultTrails[offsetof(StdLayoutClass0, resultTrails) == 0x4 ? 1 : -1];
typedef char StdOffset0_open[offsetof(StdLayoutClass0, open) == 0x14 ? 1 : -1];
typedef char StdOffset0_closed[offsetof(StdLayoutClass0, closed) == 0x24 ? 1 : -1];
typedef char StdOffset0_cost[offsetof(StdLayoutClass0, cost) == 0x34 ? 1 : -1];
typedef char StdOffset0_predecessor[offsetof(StdLayoutClass0, predecessor) == 0x44 ? 1 : -1];
typedef char StdOffset0_reachedByTrail[offsetof(StdLayoutClass0, reachedByTrail) == 0x54 ? 1 : -1];
} // namespace

// From src/World/0x007C57E0_MapPathSearch_PopLowestCost.cpp
// FUNCTION: 0x007C57E0
unsigned char MapPathSearch::PopLowestCost(unsigned int *outIndex)
{
    bool found = false;
    unsigned int bestIndex = 0;
    unsigned int bestCost = 0;
    for (unsigned int i = 0; i < open.size(); ++i)
    {
        if (open[i] != 0)
        {
            if (!found)
            {
                found = true;
                bestIndex = i;
                bestCost = cost[i];
            }
            else if (cost[i] < bestCost)
            {
                bestIndex = i;
                bestCost = cost[i];
            }
        }
    }
    if (found)
    {
        open[bestIndex] = 0;
        *outIndex = bestIndex;
    }
    return found;
}

// From src/Core/0x007C58F0_ECBase_ECDynArray_TryGet.cpp
// FUNCTION: 0x007C58F0
bool MapPathSearch::TryGetResultTrail(unsigned int index, unsigned int *out)
{
    bool result = false;
    if (out != 0 && index < resultTrails.size())
    {
        *out = *static_cast<unsigned int *>(resultTrails.At(index));
        result = true;
    }
    return result;
}

// From src/World/0x007C6480_MapPathSearch_RelaxNeighbours.cpp
// FUNCTION: 0x007C6480
void MapPathSearch::RelaxNeighbours(unsigned int index)
{
    MapLocation *loc = map->PinAt(index);
    if (loc)
    {
        for (unsigned int i = 0; i < loc->GetConnectionCount(); ++i)
        {
            MapLocationConnection conn;
            loc->GetConnection(i, &conn);
            unsigned int other = conn.otherPinIndex;
            if (!closed[other])
            {
                unsigned int newCost = cost[index] + conn.cost;
                if (!open[other] || newCost < cost[other])
                {
                    predecessor[other] = index;
                    cost[other] = newCost;
                    unsigned int trail = conn.trailIndex;
                    reachedByTrail[other] = trail;
                    open[other] = 1;
                }
            }
        }
    }
}

// From src/World/0x007C6750_MapPathSearch_MapPathSearch.cpp
// FUNCTION: 0x007C6750
MapPathSearch::~MapPathSearch()
{
}

// From src/World/0x007C6F00_MapPathSearch_Initialize.cpp
// FUNCTION: 0x007C6F00
void MapPathSearch::Initialize(unsigned int startIndex)
{
    unsigned int n = map->locations.GetValueAddress()->size();
    open.resize(n);
    for (unsigned int i = 0; i < open.size(); ++i)
        open[i] = 0;
    closed.resize(n);
    for (unsigned int j = 0; j < closed.size(); ++j)
        closed[j] = 0;
    cost.resize(n);
    predecessor.resize(n);
    reachedByTrail.resize(n);
    cost[startIndex] = 0;
    open[startIndex] = 1;
}

// From src/World/0x007C70B0_MapPathSearch_MapPathSearch.cpp
// FUNCTION: 0x007C70B0
MapPathSearch::MapPathSearch(MapObject *mapObject, unsigned int goalIndex, unsigned int startIndex)
    : map(mapObject), resultTrails(0), open(0), closed(0), cost(0), predecessor(0), reachedByTrail(0)
{
    Initialize(startIndex);
    unsigned int index = startIndex;
    while (PopLowestCost(&index))
    {
        closed[index] = 1;
        if (index == goalIndex)
            break;
        RelaxNeighbours(index);
    }
    resultTrails.resize(0);
    if (index == goalIndex && index != startIndex)
    {
        do
        {
            resultTrails.push_back(reachedByTrail[index]);
            index = predecessor[index];
        } while (index != startIndex);
    }
}
