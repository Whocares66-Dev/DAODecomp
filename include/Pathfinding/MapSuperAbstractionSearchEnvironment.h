#pragma once
#include "Pathfinding/MapAbstraction.h"
#include "Pathfinding/SearchEnvironment.h"
#include <vector>
namespace Pathfinding
{
class MapSuperAbstractionSearchEnvironment : public SearchEnvironment
{
  public:
    MapSuperAbstractionSearchEnvironment(MapAbstraction *abstraction, Grid *grid);
    virtual void GetSuccessors(unsigned int node, std::vector<unsigned int> *outNodes);
    virtual float Cost(unsigned a, unsigned b, unsigned c);
    virtual bool IsDoorCell(unsigned int node);
    MapAbstraction *abstraction;
    Grid *grid;
};
} // namespace Pathfinding
