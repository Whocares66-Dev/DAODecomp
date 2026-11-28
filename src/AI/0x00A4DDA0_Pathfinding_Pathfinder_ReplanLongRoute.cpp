#include "Pathfinding/MapAbstraction.h"
#include <stddef.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
void __cdecl operator delete(void *) throw();

namespace EC
{
class ITimer;
}
namespace std
{
template <> void vector<unsigned int>::push_back(const unsigned int &);
}
namespace Pathfinding
{
struct AreaGridEntry
{
    Grid *grid;
};
class SearchEnvironment
{
  public:
    virtual ~SearchEnvironment()
    {
    }
    virtual void GetSuccessors() = 0;
    virtual void Cost() = 0;
    virtual bool IsDoorCell(unsigned) = 0;
    bool wide;
};
class __declspec(novtable) MapAbstractionSearchEnvironment : public SearchEnvironment
{
  public:
    virtual ~MapAbstractionSearchEnvironment() throw()
    {
    }
    virtual void GetSuccessors();
    virtual void Cost();
    virtual bool IsDoorCell(unsigned);
    MapAbstraction *abstraction;
    Grid *grid;
    std::vector<unsigned, std::allocator<unsigned> > routeMask;
    MapAbstractionSearchEnvironment(MapAbstraction *, Grid *);
    void SetRouteMask(std::vector<unsigned, std::allocator<unsigned> > *);
};
class AbstractSearch
{
  public:
    char pad[0x64];
    int Search(SearchEnvironment *, unsigned, unsigned, std::vector<unsigned, std::allocator<unsigned> > *,
               EC::ITimer *, float);
};
struct PathSearch
{
    int unk0;
    std::vector<unsigned, std::allocator<unsigned> > abstractRoute;
    std::vector<unsigned, std::allocator<unsigned> > superRoute;
};
class Pathfinder
{
  public:
    AbstractSearch abstractSearch;
    char pad[0x68];
    EC::ITimer *timer;
    float timeLimit;
    int unkD4;
    AreaGridEntry *areaGrid;
    int ReplanLongRoute(float *, PathSearch *);
};
} // namespace Pathfinding
// FUNCTION: 0x00A4DDA0
int Pathfinding::Pathfinder::ReplanLongRoute(float *goalPoint, PathSearch *pathSearch)
{
    Grid *grid;
    MapAbstraction *abstraction;
    if (areaGrid && (grid = areaGrid->grid) && (abstraction = grid->abstraction))
    {
        MapAbstractionSearchEnvironment env(abstraction, grid);
        int col = grid->ColumnOfPoint(goalPoint);
        int row = grid->RowOfPoint(goalPoint);
        int block = abstraction->BlockOfCell(col, row);
        unsigned region = abstraction->RegionOfCell(col, row);
        if (region == (unsigned)-1)
            return 8;

        std::vector<unsigned, std::allocator<unsigned> > &route = pathSearch->abstractRoute;
        route.pop_back();
        route.pop_back();
        std::vector<unsigned, std::allocator<unsigned> > mask;
        int parent = abstraction->ParentBlock(route.back() >> 16);
        int entrance = abstraction->ParentEntrance(route.back() >> 16, route.back() & 0xffff);
        for (unsigned i = 0; i < pathSearch->superRoute.size(); ++i)
        {
            mask.push_back(pathSearch->superRoute[i]);
            if (pathSearch->superRoute[i] == ((parent << 16) | (entrance & 0xffff)))
                break;
        }
        env.SetRouteMask(&mask);

        if (block != -1)
        {
            if (true)
            {
                std::vector<unsigned, std::allocator<unsigned> > result;
                abstraction->OverrideEntrancePlace(block, region, col, row);
                abstractSearch.Search(&env, route.back(), (block << 16) | region, &result, timer, timeLimit);
                abstraction->RestoreEntrancePlaces();
                while (!result.empty())
                {
                    if (result.back() != route.back())
                        route.push_back(result.back());
                    result.pop_back();
                }
                return 4;
            }
        }
    }
    return 5;
}
