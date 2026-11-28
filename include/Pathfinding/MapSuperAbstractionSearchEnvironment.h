#pragma once
#include "Pathfinding/MapAbstraction.h"
#include "Pathfinding/SearchEnvironment.h"
namespace Pathfinding
{
class MapSuperAbstractionSearchEnvironment : public SearchEnvironment
{
  public:
    MapSuperAbstractionSearchEnvironment(MapAbstraction *abstraction, Grid *grid);
    virtual void GetSuccessors(unsigned int node, void *outNodes);
    virtual float Cost(unsigned a, unsigned b, unsigned c);
    virtual bool IsDoorCell(unsigned int node);
    MapAbstraction *field_0x8;
    Grid *field_0xC;
};
} // namespace Pathfinding
