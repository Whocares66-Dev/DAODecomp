#pragma once
#include <Pathfinding/SearchEnvironment.h>
#include <Pathfinding/Grid.h>
#include "Pathfinding/Pathfinder.h"
#include <vector>

namespace Pathfinding
{
class MapSearchEnvironment : public SearchEnvironment
{
  public:
    MapSearchEnvironment(Grid *grid, Pathfinder *pathfinder);
    virtual ~MapSearchEnvironment()
    {
    }
    virtual void GetSuccessors(unsigned int node, std::vector<unsigned int> *outNodes);
    virtual float Cost(unsigned int from, unsigned int to, unsigned int goal);
    virtual bool IsDoorCell(unsigned int node);
    bool ignoreCellPenalties; // +0x08: disables the per-cell penalties in Cost
    Grid *grid;
    Pathfinder *pathfinder;
};
} // namespace Pathfinding
