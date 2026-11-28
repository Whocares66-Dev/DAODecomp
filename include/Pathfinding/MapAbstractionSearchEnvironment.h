#pragma once
#include "Pathfinding/MapAbstraction.h"
#include "Pathfinding/SearchEnvironment.h"
namespace Pathfinding
{
class MapAbstractionSearchEnvironment : public SearchEnvironment
{
  public:
    MapAbstractionSearchEnvironment(void *abstraction, void *grid);
    virtual ~MapAbstractionSearchEnvironment();
    virtual void GetSuccessors(unsigned int node, void *out);
    virtual float Cost(unsigned int, unsigned int, unsigned int);
    virtual bool IsDoorCell(unsigned int);
    void SetRouteMask(std::vector<unsigned int> *route);
    MapAbstraction *abstraction;
    Grid *grid;
    std::vector<unsigned int> routeMask;
};
} // namespace Pathfinding
