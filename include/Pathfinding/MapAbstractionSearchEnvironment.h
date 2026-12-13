#pragma once
#include "Pathfinding/MapAbstraction.h"
#include "Pathfinding/SearchEnvironment.h"
#include <vector>
namespace Pathfinding
{
class MapAbstractionSearchEnvironment : public SearchEnvironment
{
  public:
    MapAbstractionSearchEnvironment(MapAbstraction *abstraction, Grid *grid);
    virtual void GetSuccessors(unsigned int node, std::vector<unsigned int> *out);
    virtual float Cost(unsigned int, unsigned int, unsigned int);
    virtual bool IsDoorCell(unsigned int);
    void SetRouteMask(std::vector<unsigned int> *route);
    MapAbstraction *abstraction;
    Grid *grid;
    std::vector<unsigned int> routeMask;
};
} // namespace Pathfinding
