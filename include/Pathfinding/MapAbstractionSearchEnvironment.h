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
    // throw(): callers store no EH state before calling it (Setup 0x00A4D8E0)
    virtual inline ~MapAbstractionSearchEnvironment() throw();
    virtual void GetSuccessors(unsigned int node, std::vector<unsigned int> *out);
    virtual float Cost(unsigned int, unsigned int, unsigned int);
    virtual bool IsDoorCell(unsigned int);
    void SetRouteMask(std::vector<unsigned int> *route);
    MapAbstraction *abstraction;
    Grid *grid;
    std::vector<unsigned int> routeMask;
};
// The owner (MapAbstractionSearchEnvironment.cpp) emits the destructor out of
// line; callers see its empty body inline (ReplanLongRoute 0x00A4DDA0 inlines it
// on one path and calls it on the others). It stores no vptr of its own
// (0x00A45EA0 and the inlined copy), hence novtable from here on; the owner
// applies the same after its constructor, which does store it.
#ifndef PATHFINDING_MAP_ABSTRACTION_SEARCH_ENVIRONMENT_IMPLEMENTATION
class __declspec(novtable) MapAbstractionSearchEnvironment;
inline MapAbstractionSearchEnvironment::~MapAbstractionSearchEnvironment() throw()
{
}
#endif
} // namespace Pathfinding
