// The original translation unit of the object 0x00A461A0..0x00A474A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define PATHFINDING_MAP_ABSTRACTION_SEARCH_ENVIRONMENT_IMPLEMENTATION
#include "Pathfinding/MapSearchEnvironment.h"
#include <vector>
#include "Pathfinding/MapAbstractionSearchEnvironment.h"

namespace std
{
template __declspec(noinline) unsigned int vector<unsigned int>::size() const;

}

namespace Pathfinding
{
// Preserve the checked inline operations while size() remains an external call.
struct RouteVectorAccess : std::vector<unsigned int>
{
    bool Empty() const
    {
        return (_Myfirst == 0 ? 0 : _Mylast - _Myfirst) == 0;
    }
    unsigned int &At(unsigned int i)
    {
        if (!(i < (unsigned int)(_Myfirst == 0 ? 0 : _Mylast - _Myfirst)))
            _invalid_parameter_noinfo();
        return _Myfirst[i];
    }
    __forceinline void Push(const unsigned int &val)
    {
        if ((unsigned int)(_Myfirst == 0 ? 0 : _Mylast - _Myfirst) < capacity())
            _Mylast = _Ufill(_Mylast, 1, val);
        else
            insert(end(), val);
    }
};

} // namespace Pathfinding

#include "Pathfinding/World.h"
#include "Location.h"

template <class T> struct AllocationGuard
{
    T *ptr;
    __forceinline AllocationGuard(T *p) : ptr(p)
    {
    }
    __forceinline ~AllocationGuard() throw()
    {
        if (ptr)
            ::operator delete(ptr);
    }
    __forceinline void release()
    {
        ptr = 0;
    }
};

namespace Pathfinding
{
struct AreaGrid
{
    char pad0[0x20];
    int width, height;
    char pad1[8];
    float cellSize, clearance;
};

} // namespace Pathfinding

double __cdecl ceil(double x);

extern "C" int _ftol2_sse();

__declspec(align(16)) struct Float4
{
    float x, y, z, w;
};

struct StampVec4
{
    float x, y, z, w;
    StampVec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d)
    {
    }
};

#include "Geometry.h"

namespace Geometry
{
struct Vec4f
{
    float x, y, z, w;
};

int PointWithinRadius2D(const Vec4f *a, const Vec4f *b, float r);

} // namespace Geometry

__declspec(align(16)) struct AlignedVec4Rec
{
    float x, y, z, w;
};

// The original destructor omits the derived vptr store.
// Apply novtable after compiling the constructor, which initializes that vptr.

namespace Pathfinding
{
class __declspec(novtable) MapAbstractionSearchEnvironment;

}

// From src/AI/0x00A461A0_Pathfinding_MapSearchEnvironment_GetSuccessors.cpp
// FUNCTION: 0x00A461A0
void Pathfinding::MapSearchEnvironment::GetSuccessors(unsigned node, void *outNodes)
{

    std::vector<unsigned> *out = (std::vector<unsigned> *)outNodes;
    int col = node >> 16;
    int row = node & 65535;
    int toRow, toCol;
    bool east = false, west = false, south = false, eastDoor = false, westDoor = false, southDoor = false,
         northDoor = false;
    toRow = row;
    toCol = col + 1;
    if (((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
        (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
    {
        east = true;
        node = ((col + 1) << 16) | row;
        out->push_back(node);
        if (((Grid *)field_0xC)->CellKind(toRow, toCol) == 7)
            eastDoor = true;
    }
    toRow = row;
    toCol = col - 1;
    if (((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
        (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
    {
        west = true;
        node = ((col - 1) << 16) | row;
        out->push_back(node);
        if (((Grid *)field_0xC)->CellKind(toRow, toCol) == 7)
            westDoor = true;
    }
    toRow = row + 1;
    toCol = col;
    if (((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
        (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
    {
        node = (col << 16) | (row + 1);
        south = true;
        out->push_back(node);
        if (((Grid *)field_0xC)->CellKind(toRow, toCol) == 7)
            southDoor = true;
    }
    toRow = row - 1;
    toCol = col;
    if (((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
        (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
    {
        node = (col << 16) | (row - 1);
        out->push_back(node);
        if (((Grid *)field_0xC)->CellKind(row - 1, col) == 7)
            northDoor = true;
        toRow = row - 1;
        toCol = col - 1;
        if (west && !northDoor && !westDoor && ((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
            (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
        {
            node = ((col - 1) << 16) | (row - 1);
            out->push_back(node);
        }
        toRow = row - 1;
        toCol = col + 1;
        if (east && !northDoor && !eastDoor && ((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
            (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
        {
            node = ((col + 1) << 16) | (row - 1);
            out->push_back(node);
        }
    }
    if (south)
    {
        toRow = row + 1;
        toCol = col - 1;
        if (west && !southDoor && !westDoor && ((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
            (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
        {
            node = ((col - 1) << 16) | (row + 1);
            out->push_back(node);
        }
        toRow = row + 1;
        toCol = col + 1;
        if (east && !southDoor && !eastDoor && ((Grid *)field_0xC)->CanStep(row, col, toRow, toCol) &&
            (!field_0x4 || !((Grid *)field_0xC)->CellRingCounter(toRow, toCol)))
        {
            node = ((col + 1) << 16) | (row + 1);
            out->push_back(node);
        }
    }
}

// From
// src/AI/0x00A464D0_Pathfinding_MapAbstractionSearchEnvironment_SetRouteMask.cpp
// FUNCTION: 0x00A464D0
void Pathfinding::MapAbstractionSearchEnvironment::SetRouteMask(std::vector<unsigned int> *route)
{
    std::vector<unsigned int> *mask = &routeMask;
    mask->resize(0, 0);
    unsigned int words = abstraction->GetMaskWordCount();
    mask->resize(words, 0);
    unsigned int i = 0;
    if (route->size() > 0)
    {
        do
        {
            unsigned short node = (unsigned short)(((RouteVectorAccess *)route)->At(i) >> 16);
            unsigned int *p = &((RouteVectorAccess *)mask)->At(node);
            unsigned int bit = 1u << (unsigned char)((RouteVectorAccess *)route)->At(i);
            i = i + 1;
            *p = *p | bit;
        } while (i < route->size());
    }
}

// From src/AI/0x00A46590_Pathfinding_World_World.cpp
// FUNCTION: 0x00A46590
Pathfinding::World::World()
{
    areaGrids = new AreaGridMap();
    timer = new EC::ITimer();
}

namespace Pathfinding
{
// FUNCTION: 0x00A46630
bool World::AddAreaGrid(unsigned int areaId, unsigned int arg2, AreaGridBounds bounds, unsigned int arg7)
{
    return areaGrids->AddAreaGrid(areaId, arg2, bounds, (void *)arg7);
}

} // namespace Pathfinding

// From src/AI/0x00A46670_Pathfinding_World_RemoveAreaGrid.cpp
// FUNCTION: 0x00A46670
bool Pathfinding::World::RemoveAreaGrid(int a0)
{
    return p->RemoveAreaGrid(a0);
}

// From src/AI/0x00A46680_Pathfinding_World_World.cpp
// FUNCTION: 0x00A46680
Pathfinding::World::~World()
{
    if (timer != 0)
    {
        delete timer;
        timer = 0;
    }
    if (areaGrids != 0)
    {
        delete areaGrids;
        areaGrids = 0;
    }
}

// From src/AI/0x00A46710_Pathfinding_World_CanWalkStraight.cpp
// FUNCTION: 0x00A46710
bool Pathfinding::World::CanWalkStraight(void *location, void *goal, int flagA, int flagB)
{
    bool result = false;
    void *grid = (void *)areaGrids->Find(((::Location *)location)->areaId);
    if (grid != 0)
    {
        pathfinder.areaGrid = grid;
        if (pathfinder.CanWalkStraight((const float *)location, (const float *)goal, (char)flagA, (char)flagB))
        {
            result = true;
        }
    }
    return result;
}

// From src/AI/0x00A46760_Pathfinding_World_CanWalkStraightInArea.cpp
// FUNCTION: 0x00A46760
bool Pathfinding::World::CanWalkStraightInArea(int areaId, void *from, void *to, int flagA, int flagB)
{
    void *grid = (void *)areaGrids->Find(areaId);
    if (grid != 0)
    {
        pathfinder.areaGrid = grid;
        return pathfinder.CanWalkStraight(static_cast<const float *>(from), static_cast<const float *>(to), (char)flagA,
                                          (char)flagB);
    }
    return false;
}

// From src/AI/0x00A467A0_Pathfinding_World_StepPath.cpp
// FUNCTION: 0x00A467A0
int Pathfinding::World::StepPath(void *start, void *goal, unsigned int params, Path **pathPtr, float timeLimit)
{
    Path **pp = pathPtr;
    int result = 8;
    Pathfinder *pf = &pathfinder;
    pathfinder.BeginStep(timer, timeLimit);
    pathfinder.moverSize = (*pp)->waypointExtra->moverRadius;
    AreaGridEntry *e = (AreaGridEntry *)areaGrids->Find(*(int *)((int)start + 0x20));
    if (e != 0)
    {
        pathfinder.areaGrid = e;
        Grid *g = e->grid;
        if (g != 0 && 0 < g->columns && 0 < g->rows)
        {
            result = pf->Step(start, goal, pp);
        }
    }
    return result;
}

namespace Pathfinding
{
// FUNCTION: 0x00A46830
float World::GetClearance(int *areaId)
{
    float result = 1.0f;
    if (areaGrids != 0)
    {
        int grid = areaGrids->Find(*areaId);
        if (grid != 0)
        {
            AreaGrid *g = *(AreaGrid **)grid;
            if (g != 0 && g->width > 0 && g->height > 0)
            {
                result = g->clearance;
            }
        }
    }
    return result;
}

} // namespace Pathfinding

// From src/AI/0x00A46870_Pathfinding_World_GetCellData.cpp
// FUNCTION: 0x00A46870
bool Pathfinding::World::GetCellData(void *location, void *soundOut, void *lightSubsetOut)
{
    int *entry = (int *)areaGrids->Find(((::Location *)location)->areaId);
    if (entry != 0)
    {
        Grid *grid = (Grid *)*entry;
        if (grid != 0 && grid->columns > 0 && grid->rows > 0)
        {
            int row = grid->RowOfPoint((float *)location);
            int column = grid->ColumnOfPoint((float *)location);
            if (soundOut != 0)
            {
                *(unsigned char *)soundOut = grid->CellSoundData(row, column);
            }
            if (lightSubsetOut != 0)
            {
                *(int *)lightSubsetOut = grid->GetLightSubset(row, column);
            }
            return true;
        }
    }
    return false;
}

// From src/AI/0x00A468F0_Pathfinding_World_GetStampRecordSize.cpp
// FUNCTION: 0x00A468F0
int Pathfinding::World::GetStampRecordSize(int areaId, float radius)
{
    int *grid = (int *)areaGrids->Find(areaId);
    if (grid != 0)
    {
        int g = *grid;
        if (g != 0 && *(int *)(g + 0x20) > 0 && *(int *)(g + 0x24) > 0)
        {
            volatile float d = *(float *)(g + 0x30);
            float q = (radius + radius) / d;
            float a = (float)ceil((double)q);
            int n = (int)a;
            float c = (float)((double)(n * n) * 0.125);
            float b = (float)ceil((double)c);
            return (int)b;
        }
    }
    return -1;
}

// From src/AI/0x00A46980_Pathfinding_World_GetCellSize.cpp
// FUNCTION: 0x00A46980
float Pathfinding::World::GetCellSize(int areaId)
{
    int *found = (int *)areaGrids->Find(areaId);
    if (found != 0)
    {
        Pathfinding::AreaGrid *grid = (Pathfinding::AreaGrid *)*found;
        if (grid != 0 && grid->width > 0 && grid->height > 0)
        {
            return grid->cellSize;
        }
    }
    return 0.5f;
}

// From src/AI/0x00A469C0_Pathfinding_World_StampCreature.cpp
// FUNCTION: 0x00A469C0
void Pathfinding::World::StampCreature(bool lift, void *position, float radius, unsigned char ghost, unsigned char soft,
                                       void *record)
{
    float radiusPadding = soft ? 0.5f : 1.0f;
    float *pos = (float *)position;
    unsigned char *bits = (unsigned char *)record;
    int *slot = (int *)areaGrids->Find(((::Location *)pos)->areaId);
    if (slot == 0)
    {
        return;
    }
    Pathfinding::Grid *grid = (Pathfinding::Grid *)*slot;
    if (grid == 0 || grid->columns <= 0 || grid->rows <= 0)
    {
        return;
    }
    float cellSize = grid->cellSize;
    double dr = radiusPadding + (double)radius;
    Float4 lo;
    Float4 hi;
    lo.x = (float)(pos[0] - dr);
    lo.y = (float)(pos[1] - dr);
    lo.z = 0.0f;
    hi.x = (float)(pos[0] + dr);
    hi.y = (float)(pos[1] + dr);
    hi.z = 0.0f;
    int minCol = grid->ColumnOfPoint((float *)&lo);
    int minRow = grid->RowOfPoint((float *)&lo);
    int maxCol = grid->ColumnOfPoint((float *)&hi);
    int maxRow = grid->RowOfPoint((float *)&hi);
    int cCol = grid->ColumnOfPoint(pos);
    int cRow = grid->RowOfPoint(pos);
    int idx = -1;

    float r2 = radius * radius;
    float sq = (float)(dr * dr);
    float thr = (float)(cellSize * cellSize * 0.5);
    int lastCol = -1;
    int lastRow = -1;
    float zero = 0.0f;
    for (int row = minRow; row <= maxRow; ++row)
    {
        for (int col = minCol; col <= maxCol; ++col)
        {
            bool isRing = false;
            if (row == cRow && col == cCol)
            {
                goto cell;
            }
            {
                Float4 c;
                grid->CellCentreXY((float *)&c, row, col);
                __m128 dv = _mm_sub_ps(_mm_load_ps((float *)&c), _mm_load_ps(pos));
                Float4 d;
                _mm_store_ps((float *)&d, dv);
                float distanceSquared = d.x * d.x + d.y * d.y + zero * zero;
                if (!(distanceSquared > r2) || distanceSquared - r2 < thr)
                {
                    goto cell;
                }
                if (!(distanceSquared > sq) && !ghost)
                {
                    isRing = true;
                    goto cell;
                }
                continue;
            }
        cell:
            if (row != lastRow || col != lastCol)
            {
                lastRow = row;
                lastCol = col;
                int kind = grid->CellKind(row, col);
                idx = idx + 1;
                if (!lift)
                {
                    if (kind < 7 && kind != 6 && (!isRing || (unsigned)grid->CellRingCounter(row, col) < 3u))
                    {
                        bits[idx >> 3] = (unsigned char)(bits[idx >> 3] | (1 << (idx & 7)));
                        if (isRing || soft)
                        {
                            grid->AddRingCounter(row, col);
                        }
                        else
                        {
                            grid->SetCellKind(row, col, !ghost + 5);
                        }
                    }
                }
                else
                {
                    unsigned char stamped = bits[idx >> 3] & 1;
                    bits[idx >> 3] >>= 1;
                    if (stamped)
                    {
                        if (isRing || soft)
                        {
                            grid->RemoveRingCounter(row, col);
                        }
                        else if (kind == 6 || kind == 5)
                        {
                            grid->SetCellKind(row, col, 1);
                        }
                    }
                }
            }
        }
    }
}

// From src/AI/0x00A46CC0_Pathfinding_World_StampPatch.cpp
// FUNCTION: 0x00A46CC0
void Pathfinding::World::StampPatch(int a1, unsigned int areaId, void *position, void *facing, Pathfinding::Grid *extra,
                                    int mode)
{
    float *pv = (float *)position;
    int *slot = (int *)areaGrids->Find((int)areaId);
    if (slot == 0)
    {
        return;
    }
    Pathfinding::Grid *g = (Pathfinding::Grid *)*slot;
    if (g == 0 || g->columns <= 0 || g->rows <= 0)
    {
        return;
    }
    float tmp[4];
    __declspec(align(16)) float sum[4];
    StampVec4 dir(0.0f, 0.0f, 0.0f, 1.0f);
    typedef Quaternion *(__cdecl * FromToWithResult)(Quaternion *, const Vector3 *, const Vector3 *);
    Quaternion *qp = reinterpret_cast<FromToWithResult>(static_cast<Quaternion (*)(const Vector3 *, const Vector3 *)>(
        &Quaternion::FromTo))((Quaternion *)sum, Vector3::UnitY(), (const Vector3 *)facing);
    dir.x = qp->x;
    dir.y = qp->y;
    int outer = 0;
    dir.z = qp->z;
    dir.w = qp->w;
    if (extra->columns > 0)
    {
        int inner = 0;

        do
        {
            inner = 0;
            if (extra->rows > 0)
            {
                do
                {
                    float *pos = extra->CellPosition(tmp, inner, outer, false, 0);

                    Quaternion::RotateVector((Vector3 *)sum, (const Quaternion *)&dir, (const Vector3 *)pos);
                    *(__m128 *)sum = _mm_add_ps(*(__m128 *)pv, *(__m128 *)sum);
                    int row = g->RowOfPoint(sum);
                    int column = g->ColumnOfPoint(sum);
                    switch (mode)
                    {
                    case 0:
                        if (g->CellKind(row, column) < 8)
                        {
                            g->SetCellKind(row, column, extra->CellKind(inner, outer));
                        }
                        break;
                    case 1:
                        if (g->CellKind(row, column) != 8)
                        {
                            if (g->CellKind(row, column) != 7)
                            {
                                break;
                            }
                        }
                        g->SetCellKind(row, column, 1);
                        break;
                    }
                    ++inner;
                } while (inner < extra->rows);
            }
            ++outer;
        } while (outer < extra->columns);
    }
}

// From src/AI/0x00A46E60_Pathfinding_World_StampPlaceablePatch.cpp
// FUNCTION: 0x00A46E60
void Pathfinding::World::StampPlaceablePatch(int a1, int areaId, void *position, void *orientation, void *patch,
                                             int mode)
{
    int found = areaGrids->Find(areaId);
    if (found == 0)
        return;
    Grid *grid = *(Grid **)found;
    if (grid == 0)
        return;
    if (grid->columns <= 0)
        return;
    if (grid->rows <= 0)
        return;

    Quaternion q;
    q.x = 0;
    q.y = 0;
    q.z = 0;
    q.w = 1;
    Math::Vector4f rot;
    typedef Quaternion *(__cdecl * FromToWithResult)(Quaternion *, const Vector3 *, const Vector3 *);
    Quaternion *f = reinterpret_cast<FromToWithResult>(static_cast<Quaternion (*)(const Vector3 *, const Vector3 *)>(
        &Quaternion::FromTo))((Quaternion *)&rot, Vector3::UnitY(), (const Vector3 *)orientation);
    q.x = f->x;
    q.y = f->y;
    q.z = f->z;
    q.w = f->w;

    Grid *patchGrid = (Grid *)patch;
    int j = 0;
    int i = 0;
    if (patchGrid->columns > 0)
    {
        do
        {
            j = 0;
            if (patchGrid->rows > 0)
            {
                do
                {
                    Math::Vector4f cell;
                    float *pc = patchGrid->CellPosition((float *)&cell, j, i, false, 0);
                    Quaternion::RotateVector((Vector3 *)&rot, &q, (const Vector3 *)pc);
                    *(__m128 *)&rot = _mm_add_ps(*(__m128 *)position, *(__m128 *)&rot);
                    int row = grid->RowOfPoint((float *)&rot);
                    int column = grid->ColumnOfPoint((float *)&rot);
                    switch (mode)
                    {
                    case 0:
                        grid->AddPlaceableCounter(row, column);
                        break;
                    case 1:
                        grid->RemovePlaceableCounter(row, column);
                        break;
                    }
                    ++j;
                } while (j < patchGrid->rows);
            }
            ++i;
        } while (i < patchGrid->columns);
    }
}

// From src/AI/0x00A46FC0_Pathfinding_World_CircleClear.cpp
// FUNCTION: 0x00A46FC0
bool Pathfinding::World::CircleClear(int areaId, void *position, float radius, unsigned char flagA, unsigned char flagB)
{
    void *volatile spill = position;
    float *pos = (float *)position;
    int found = areaGrids->Find(areaId);
    if (found == 0)
    {
        return false;
    }
    Pathfinding::Grid *grid = *(Pathfinding::Grid **)found;
    if (grid == 0 || grid->columns <= 0 || grid->rows <= 0)
    {
        return false;
    }
    struct
    {
        int rowMax;
        float cellSize;
    } limits;
    limits.cellSize = grid->cellSize;

    struct Box3
    {
        float x, y, z, w;
    };
    struct Bounds
    {
        Box3 lo, hi;
    } bounds;

    bounds.lo.x = pos[0] - radius;
    bounds.lo.y = pos[1] - radius;
    bounds.lo.z = pos[2];
    bounds.hi.x = pos[0] + radius;
    bounds.hi.y = radius + pos[1];
    bounds.hi.z = pos[2];

    if (bounds.lo.x < Grid::s_infinityClear && bounds.hi.x > -Grid::s_infinityClear)
    {
        __declspec(align(16)) Geometry::Vec4f cell;
        cell.z = 0.0f;
        cell.x = bounds.hi.x;
        cell.y = bounds.lo.y;
        int row = grid->RowOfPoint((float *)&bounds.lo);
        limits.rowMax = grid->RowOfPoint((float *)&bounds.hi);
        int colMin = grid->ColumnOfPoint((float *)&bounds.lo);
        int colMax = grid->ColumnOfPoint((float *)&bounds.hi);

        for (; row <= limits.rowMax; ++row)
        {
            for (int col = colMin; col <= colMax; ++col)
            {
                unsigned char kind = grid->CellKind(row, col);
                if (kind >= 8 || kind == 7 || (flagA && kind == 6) || (flagB && grid->CellCounter(row, col) > 0))
                {
                    __declspec(align(16)) Geometry::Vec4f delta;
                    __declspec(align(16)) Geometry::Vec4f tmp;

                    *(__m128 *)&cell = *(__m128 *)grid->CellPosition((float *)&tmp, row, col, false, 0);
                    if ((char)Geometry::PointWithinRadius2D(&cell, (Geometry::Vec4f *)spill, radius))
                    {
                        return false;
                    }
                    *(__m128 *)&delta = _mm_sub_ps(*(__m128 *)&cell, *(__m128 *)spill);
                    float dx = ((float *)&delta)[0];
                    float dy = ((float *)&delta)[1];
                    float zero = 0.0f;
                    float d2 = (dy * dy + dx * dx) + zero * zero;
                    float dist = (float)sqrt((double)d2);
                    if (dist < limits.cellSize)
                    {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

// From src/AI/0x00A471E0_Pathfinding_World_TriangleClear.cpp
// FUNCTION: 0x00A471E0
bool Pathfinding::World::TriangleClear(int areaId, float *p0, void *p1, void *p2)
{
    int *slot = (int *)areaGrids->Find(areaId);
    if (slot == 0)
    {
        return false;
    }
    Pathfinding::Grid *grid = (Pathfinding::Grid *)*slot;
    if (grid == 0)
    {
        return false;
    }
    if (!(0 < grid->columns) || !(0 < grid->rows))
    {
        return false;
    }
    AlignedVec4Rec mnv;
    mnv.x = p0[0];
    mnv.y = p0[1];
    mnv.z = p0[2];
    _mm_store_ps(&mnv.x, _mm_min_ps(_mm_min_ps(*(__m128 *)&mnv, *(__m128 *)p1), *(__m128 *)p2));
    AlignedVec4Rec mxv;
    mxv.x = p0[0];
    mxv.y = p0[1];
    mxv.z = p0[2];
    _mm_store_ps(&mxv.x, _mm_max_ps(_mm_max_ps(*(__m128 *)&mxv, *(__m128 *)p1), *(__m128 *)p2));

    if (mnv.x < Pathfinding::Grid::s_infinityClear && mxv.x > -Pathfinding::Grid::s_infinityClear)
    {
        AlignedVec4Rec pt;
        pt.z = 0.0f;
        pt.x = mxv.x;
        pt.y = mnv.y;
        int row = grid->RowOfPoint(&pt.x);
        int rowMax = grid->RowOfPoint(&mxv.x);
        int colMax = grid->ColumnOfPoint(&mnv.x);
        int colMin = grid->ColumnOfPoint(&pt.x);
        for (int rowIndex = row; rowIndex <= rowMax; ++rowIndex)
        {
            for (int column = colMax; column <= colMin; ++column)
            {
                unsigned char kind = grid->CellKind(rowIndex, column);
                if (kind >= 8 || kind == 7)
                {
                    AlignedVec4Rec buf;
                    float *r = grid->CellPosition(&buf.x, rowIndex, column, false, 0);
                    _mm_store_ps(&pt.x, *(__m128 *)r);
                    if (Geometry::PointInTriangle(
                            reinterpret_cast<Math::Vector4f *>(&pt), reinterpret_cast<Math::Vector4f *>(p0),
                            reinterpret_cast<Math::Vector4f *>(p1), reinterpret_cast<Math::Vector4f *>(p2)))
                        return false;
                }
            }
        }
    }
    return true;
}

namespace Pathfinding
{
// FUNCTION: 0x00A473A0
float World::GetCellHeight(int areaId, void *position)
{
    int *entry = (int *)areaGrids->Find(areaId);
    if (entry != 0)
    {
        Grid *grid = (Grid *)*entry;
        if (grid != 0 && grid->columns > 0 && grid->rows > 0)
        {
            int row = grid->RowOfPoint((float *)position);
            int column = grid->ColumnOfPoint((float *)position);
            return grid->CellHeight(row, column);
        }
    }
    return 0.0f;
}

} // namespace Pathfinding

// From src/AI/0x00A473F0_Pathfinding_World_Step.cpp
// FUNCTION: 0x00A473F0
int Pathfinding::World::Step(void *start, void *goal, unsigned int params, void **pathPtr, float timeLimit)
{
    int iVar3 = 8;
    if (*pathPtr != 0 && ((Path *)*pathPtr)->waypointExtra != 0)
    {
        PathFollower *d = ((Path *)*pathPtr)->waypointExtra;
        if ((int)((Path *)*pathPtr)->waypoints.RawFirst() == 0 ||
            ((int)((Path *)*pathPtr)->waypoints.RawLast() - (int)((Path *)*pathPtr)->waypoints.RawFirst()) / 12 == 0)
        {
            d->fineExpansions = 0;
            ((Path *)*pathPtr)->waypointExtra->elapsedTime = 0.0f;
            ((Path *)*pathPtr)->waypointExtra->list14.Clear(false);
            ((Path *)*pathPtr)->waypointExtra->list24.FUN_005198D0(false);
            d->currentNode = 0;
        }
        iVar3 = StepPath(start, goal, params, reinterpret_cast<Path **>(pathPtr), timeLimit);
    }
    return iVar3;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool Pathfinding::MapAbstractionSearchEnvironment::IsDoorCell(unsigned int)
{
    return 0;
}
