#include "Pathfinding/MapAbstraction.h"
#include <xmmintrin.h>
#include <algorithm>
namespace EC
{
class ITimer;
}

namespace std
{
template <> unsigned int vector<unsigned int>::size() const;
template <> void vector<unsigned int>::resize(unsigned int, unsigned int);
template <> unsigned int &vector<unsigned int>::operator[](unsigned int);
template <> vector<unsigned int>::iterator vector<unsigned int>::begin();
template <> vector<unsigned int>::iterator vector<unsigned int>::end();
template <> void vector<void *>::_Tidy() throw();
template <> void reverse(vector<unsigned int>::iterator, vector<unsigned int>::iterator);
} // namespace std
namespace Pathfinding
{
class MapAbstraction;
class SearchEnvironment
{
  public:
    virtual ~SearchEnvironment()
    {
    }
    virtual void GetSuccessors(unsigned, void *) = 0;
    virtual float Cost(unsigned, unsigned, unsigned) = 0;
    virtual bool IsDoorCell(unsigned) = 0;
    unsigned char field_0x4;
    MapAbstraction *field_0x8;
    Grid *field_0xC;
};
class MapAbstractionSearchEnvironment : public SearchEnvironment
{
  public:
    MapAbstractionSearchEnvironment(MapAbstraction *, Grid *);
    ~MapAbstractionSearchEnvironment() throw();
    void SetRouteMask(std::vector<unsigned> *);
    virtual void GetSuccessors(unsigned, void *);
    virtual float Cost(unsigned, unsigned, unsigned);
    virtual bool IsDoorCell(unsigned);
    int pad10[4];
};
class MapSuperAbstractionSearchEnvironment : public SearchEnvironment
{
  public:
    MapSuperAbstractionSearchEnvironment(MapAbstraction *, Grid *);
    virtual void GetSuccessors(unsigned, void *);
    virtual float Cost(unsigned, unsigned, unsigned);
    virtual bool IsDoorCell(unsigned);
};
class AbstractSearch
{
  public:
    int Search(SearchEnvironment *, unsigned, unsigned, std::vector<unsigned> *, EC::ITimer *, float);
    int pad[25];
};
struct AreaGridEntry
{
    Grid *grid;
};
struct PathSearch
{
    bool hasValidSearch;
    std::vector<unsigned> abstractRoute;
    std::vector<unsigned> superRoute;
    int pad24[2];
    int abstractRouteIndex;
    int pad30[8];
    __m128 start;
    __m128 goal;
    int pad70[7];
    unsigned char unk8c;
    unsigned char unk8d;
};
class Pathfinder
{
  public:
    AbstractSearch abstractSearch;
    int pad64[26];
    EC::ITimer *timer;
    float timeLimit;
    int unkD4;
    AreaGridEntry *areaGrid;
    int Setup(float *, float *, PathSearch *);
};
} // namespace Pathfinding
// FUNCTION: 0x00A4D8E0
int Pathfinding::Pathfinder::Setup(float *start, float *goal, PathSearch *path)
{
    if (!areaGrid)
        return 5;
    Grid *grid = areaGrid->grid;
    if (!grid)
        return 5;
    MapAbstraction *map = grid->abstraction;
    if (!map)
        return 5;
    MapAbstractionSearchEnvironment env(map, grid);
    env.field_0x4 = path->unk8d;
    int sx = grid->ColumnOfPoint(start);
    int sy = grid->RowOfPoint(start);
    int sb = map->BlockOfCell(sx, sy);
    int sr = map->RegionOfCell(sx, sy);
    int gx = grid->ColumnOfPoint(goal);
    int gy = grid->RowOfPoint(goal);
    int gb = map->BlockOfCell(gx, gy);
    int gr = map->RegionOfCell(gx, gy);
    if (sr == -1 || gr == -1)
        return 8;
    int spb = map->ParentBlock(sb);
    int spe = map->ParentEntrance(sb, sr);
    int gpb = map->ParentBlock(gb);
    int gpe = map->ParentEntrance(gb, gr);
    std::vector<void *> temp;
    if (sb == gb && sr == gr)
    {
        path->abstractRouteIndex = 0;
        path->abstractRoute.resize(0, 0);
        path->hasValidSearch = true;
        path->start = *(__m128 *)start;
        path->goal = *(__m128 *)goal;
        return 7;
    }
    if (map->HasSecondLevel() && path->superRoute.size() == 0 && spe != 255 && gpe != 255 && (spb != gpb || spe != gpe))
    {
        MapSuperAbstractionSearchEnvironment super(map, grid);
        map->OverrideSuperEntrancePlace(spb, spe, sx, sy);
        map->OverrideSuperEntrancePlace(gpb, gpe, gx, gy);
        abstractSearch.Search(&super, (spb << 16) | spe, (gpb << 16) | gpe, &path->superRoute, timer, timeLimit);
        map->RestoreSuperEntrancePlaces();
        if (!path->superRoute.size())
            return 5;
        return 4;
    }
    if (path->superRoute.size() > 5)
        env.SetRouteMask(&path->superRoute);
    if (path->superRoute.size() > 25)
    {
        int mid = (int)path->superRoute.size() / 2;
        unsigned *v = &path->superRoute[mid];
        unsigned *v2 = &path->superRoute[mid];
        map->FindChildEntrance(*v2 >> 16, *v & 65535, &gb, &gr);
        if (gb == -1 || gr == -1)
            return 5;
    }
    else
    {
        map->OverrideEntrancePlace(sb, sr, sx, sy);
        map->OverrideEntrancePlace(gb, gr, gx, gy);
    }
    abstractSearch.Search(&env, (sb << 16) | sr, (gb << 16) | gr, &path->abstractRoute, timer, timeLimit);
    map->RestoreEntrancePlaces();
    std::reverse(path->abstractRoute.begin(), path->abstractRoute.end());
    if (!path->abstractRoute.size())
    {
        path->hasValidSearch = false;
        return 5;
    }
    path->abstractRouteIndex = 0;
    path->hasValidSearch = true;
    path->start = *(__m128 *)start;
    path->goal = *(__m128 *)goal;
    return 4;
}
