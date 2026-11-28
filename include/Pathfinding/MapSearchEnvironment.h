#pragma once
#include <Pathfinding/SearchEnvironment.h>
#include <Pathfinding/Grid.h>
#include "Pathfinding/Pathfinder.h"

namespace Pathfinding
{
class MapSearchEnvironment : public SearchEnvironment
{
  public:
    MapSearchEnvironment(Grid *grid, Pathfinder *pathfinder);
    virtual ~MapSearchEnvironment()
    {
    }
    virtual void GetSuccessors(unsigned int node, void *outNodes);
    virtual float Cost(unsigned int from, unsigned int to, unsigned int goal);
    virtual bool IsDoorCell(unsigned int node);
    void *field_0x8;
    Grid *field_0xC;
    Pathfinder *pathfinder;
};
} // namespace Pathfinding
