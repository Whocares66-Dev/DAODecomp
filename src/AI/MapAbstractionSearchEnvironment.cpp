// The original translation unit of the object 0x00A46590..0x00A474A0 (tools/tu_map.py), functions in exe order.

#include "PCH/AIPCH.h"
#include <limits>
#include <math.h>
#include "Pathfinding/Grid.h"
#include "Pathfinding/World.h"
#include "Pathfinding/PathEnd.h"
#include "Location.h"
#include "Geometry.h"

// FUNCTION: 0x00AD48A0 `dynamic initializer for 'Pathfinding::Grid::s_infinityClear''
float Pathfinding::Grid::s_infinityClear = std::numeric_limits<float>::infinity();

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
bool World::AddAreaGrid(unsigned int areaId, unsigned int gridFlags, Gff4::StructReader reader, const wchar_t *name)
{
    return areaGrids->AddAreaGrid(areaId, gridFlags, reader, name);
}

} // namespace Pathfinding

// From src/AI/0x00A46670_Pathfinding_World_RemoveAreaGrid.cpp
// FUNCTION: 0x00A46670
bool Pathfinding::World::RemoveAreaGrid(int a0)
{
    return areaGrids->RemoveAreaGrid(a0);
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
bool Pathfinding::World::CanWalkStraight(const PathEnd &start, const PathEnd &goal, int flagA, int flagB)
{
    bool result = false;
    AreaGridEntry *grid = areaGrids->Find(start.areaId);
    if (grid != 0)
    {
        pathfinder.areaGrid = grid;
        if (pathfinder.CanWalkStraight(start.position, goal.position, static_cast<char>(flagA),
                                       static_cast<char>(flagB)))
        {
            result = true;
        }
    }
    return result;
}

// From src/AI/0x00A46760_Pathfinding_World_CanWalkStraightInArea.cpp
// FUNCTION: 0x00A46760
bool Pathfinding::World::CanWalkStraightInArea(int areaId, const Math::Vector4f &from, const Math::Vector4f &to,
                                               int flagA, int flagB)
{
    AreaGridEntry *grid = areaGrids->Find(areaId);
    if (grid != 0)
    {
        pathfinder.areaGrid = grid;
        return pathfinder.CanWalkStraight(from, to, static_cast<char>(flagA), static_cast<char>(flagB));
    }
    return false;
}

// From src/AI/0x00A467A0_Pathfinding_World_StepPath.cpp
// FUNCTION: 0x00A467A0
int Pathfinding::World::StepPath(const PathEnd &start, const PathEnd &goal, unsigned int params, Path **pathPtr,
                                 float timeLimit)
{
    int result = 8;
    pathfinder.BeginStep(timer, timeLimit);
    pathfinder.moverSize = (*pathPtr)->waypointExtra->moverRadius;
    AreaGridEntry *e = areaGrids->Find(start.areaId);
    if (e != 0)
    {
        pathfinder.areaGrid = e;
        Grid *g = e->grid;
        if (g != 0 && 0 < g->columns && 0 < g->rows)
        {
            result = pathfinder.Step(start.position, goal.position, pathPtr);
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
        AreaGridEntry *grid = areaGrids->Find(*areaId);
        if (grid != 0)
        {
            Grid *g = grid->grid;
            if (g != 0 && g->columns > 0 && g->rows > 0)
            {
                result = g->clearance;
            }
        }
    }
    return result;
}

} // namespace Pathfinding

static __forceinline bool GetLocationCellData(Pathfinding::AreaGridEntry *entry, const Location &location,
                                              unsigned char *soundOut, int *lightSubsetOut)
{
    if (entry != 0)
    {
        Pathfinding::Grid *grid = entry->grid;
        if (grid != 0 && grid->columns > 0 && grid->rows > 0)
        {
            int row = grid->RowOfPoint(location.position);
            int column = grid->ColumnOfPoint(location.position);
            if (soundOut != 0)
            {
                *soundOut = grid->CellSoundData(row, column);
            }
            if (lightSubsetOut != 0)
            {
                *lightSubsetOut = grid->GetLightSubset(row, column);
            }
            return true;
        }
    }
    return false;
}

// From src/AI/0x00A46870_Pathfinding_World_GetCellData.cpp
// FUNCTION: 0x00A46870
bool Pathfinding::World::GetCellData(const ::Location &location, unsigned char *soundOut, int *lightSubsetOut)
{
    return GetLocationCellData(areaGrids->Find(location.areaId), location, soundOut, lightSubsetOut);
}

// Typed noalias overload used by CCCreature::OnPositionChanged (folded in the exe with 0x00A46870).
bool Pathfinding::World::GetCellData(::Location *location, unsigned char *soundOut, int *lightSubsetOut)
{
    return GetLocationCellData(areaGrids->Find(location->areaId), *location, soundOut, lightSubsetOut);
}

// From src/AI/0x00A468F0_Pathfinding_World_GetStampRecordSize.cpp
// FUNCTION: 0x00A468F0
int Pathfinding::World::GetStampRecordSize(int areaId, float radius)
{
    AreaGridEntry *grid = areaGrids->Find(areaId);
    if (grid != 0)
    {
        Grid *g = grid->grid;
        if (g != 0 && g->columns > 0 && g->rows > 0)
        {
            volatile float d = g->cellSize;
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
    AreaGridEntry *found = areaGrids->Find(areaId);
    if (found != 0)
    {
        Pathfinding::Grid *grid = found->grid;
        if (grid != 0 && grid->columns > 0 && grid->rows > 0)
        {
            return grid->cellSize;
        }
    }
    return 0.5f;
}

// From src/AI/0x00A469C0_Pathfinding_World_StampCreature.cpp
// FUNCTION: 0x00A469C0
void Pathfinding::World::StampCreature(bool lift, const PathEnd &stamp, float radius, unsigned char ghost,
                                       unsigned char soft, unsigned char *record)
{
    float radiusPadding = soft ? 0.5f : 1.0f;
    const Math::Vector4f &position = stamp.position;
    unsigned char *bits = record;
    AreaGridEntry *slot = areaGrids->Find(stamp.areaId);
    if (slot == 0)
    {
        return;
    }
    Pathfinding::Grid *grid = slot->grid;
    if (grid == 0 || grid->columns <= 0 || grid->rows <= 0)
    {
        return;
    }
    float cellSize = grid->cellSize;
    double dr = radiusPadding + (double)radius;
    Math::Vector4f lo;
    Math::Vector4f hi;
    lo.x = (float)(position.x - dr);
    lo.y = (float)(position.y - dr);
    lo.z = 0.0f;
    hi.x = (float)(position.x + dr);
    hi.y = (float)(position.y + dr);
    hi.z = 0.0f;
    int minCol = grid->ColumnOfPoint(lo);
    int minRow = grid->RowOfPoint(lo);
    int maxCol = grid->ColumnOfPoint(hi);
    int maxRow = grid->RowOfPoint(hi);
    int cCol = grid->ColumnOfPoint(position);
    int cRow = grid->RowOfPoint(position);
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
                Math::Vector4f c;
                grid->CellCentreXY(&c, row, col);
                __m128 dv = _mm_sub_ps(c.v, position.v);
                Math::Vector4f d;
                d.v = dv;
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
void Pathfinding::World::StampPatch(int a1, unsigned int areaId, Math::Vector4f *position, void *facing,
                                    Pathfinding::Grid *extra, int mode)
{
    AreaGridEntry *slot = areaGrids->Find((int)areaId);
    if (slot == 0)
    {
        return;
    }
    Pathfinding::Grid *g = slot->grid;
    if (g == 0 || g->columns <= 0 || g->rows <= 0)
    {
        return;
    }
    Quaternion dir(0.0f, 0.0f, 0.0f, 1.0f);
    dir = Quaternion::FromTo(&Vector3::UnitY()->x, static_cast<const float *>(facing));
    int outer = 0;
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
                    Math::Vector4f tmp;
                    Math::Vector4f sum;
                    const Math::Vector4f *pos = extra->CellPosition(&tmp, inner, outer, false, 0);

                    Quaternion::RotateVector(&sum, &dir, pos);
                    sum.v = _mm_add_ps(position->v, sum.v);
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
void Pathfinding::World::StampPlaceablePatch(int a1, int areaId, Math::Vector4f *position, void *orientation,
                                             Pathfinding::Grid *patch, int mode)
{
    AreaGridEntry *found = areaGrids->Find(areaId);
    if (found == 0)
        return;
    Grid *grid = found->grid;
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
    q = Quaternion::FromTo(&Vector3::UnitY()->x, static_cast<const float *>(orientation));

    int j = 0;
    int i = 0;
    if (patch->columns > 0)
    {
        do
        {
            j = 0;
            if (patch->rows > 0)
            {
                do
                {
                    Math::Vector4f cell;
                    Math::Vector4f rot;
                    const Math::Vector4f *pc = patch->CellPosition(&cell, j, i, false, 0);
                    Quaternion::RotateVector(&rot, &q, pc);
                    rot.v = _mm_add_ps(position->v, rot.v);
                    int row = grid->RowOfPoint(rot);
                    int column = grid->ColumnOfPoint(rot);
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
                } while (j < patch->rows);
            }
            ++i;
        } while (i < patch->columns);
    }
}

// From src/AI/0x00A46FC0_Pathfinding_World_CircleClear.cpp
// FUNCTION: 0x00A46FC0
bool Pathfinding::World::CircleClear(int areaId, const Math::Vector4f *position, float radius, unsigned char flagA,
                                     unsigned char flagB)
{
    AreaGridEntry *found = areaGrids->Find(areaId);
    if (found == 0)
    {
        return false;
    }
    Pathfinding::Grid *grid = found->grid;
    if (grid == 0 || grid->columns <= 0 || grid->rows <= 0)
    {
        return false;
    }
    float cellSize = grid->cellSize;

    Math::Vector4f lo;
    Math::Vector4f hi;

    lo.x = position->x - radius;
    lo.y = position->y - radius;
    lo.z = position->z;
    hi.x = position->x + radius;
    hi.y = radius + position->y;
    hi.z = position->z;

    if (lo.x < Grid::s_infinityClear && hi.x > -Grid::s_infinityClear)
    {
        Math::Vector4f cell;
        cell.z = 0.0f;
        cell.x = hi.x;
        cell.y = lo.y;
        int row = grid->RowOfPoint(lo);
        int rowMax = grid->RowOfPoint(hi);
        int colMin = grid->ColumnOfPoint(lo);
        int colMax = grid->ColumnOfPoint(hi);

        for (; row <= rowMax; ++row)
        {
            for (int col = colMin; col <= colMax; ++col)
            {
                unsigned char kind = grid->CellKind(row, col);
                if (kind >= 8 || kind == 7 || (flagA && kind == 6) || (flagB && grid->CellCounter(row, col) > 0))
                {
                    Math::Vector4f delta;
                    Math::Vector4f tmp;

                    cell.v = grid->CellPosition(&tmp, row, col, false, 0)->v;
                    if ((char)Geometry::PointWithinRadius2D(&cell, position, radius))
                    {
                        return false;
                    }
                    delta.v = _mm_sub_ps(cell.v, position->v);
                    float dx = delta.x;
                    float dy = delta.y;
                    float zero = 0.0f;
                    float d2 = (dy * dy + dx * dx) + zero * zero;
                    float dist = (float)sqrt((double)d2);
                    if (dist < cellSize)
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
bool Pathfinding::World::TriangleClear(int areaId, Math::Vector4f *p0, Math::Vector4f *p1, Math::Vector4f *p2)
{
    AreaGridEntry *slot = areaGrids->Find(areaId);
    if (slot == 0)
    {
        return false;
    }
    Pathfinding::Grid *grid = slot->grid;
    if (grid == 0)
    {
        return false;
    }
    if (!(0 < grid->columns) || !(0 < grid->rows))
    {
        return false;
    }
    Math::Vector4f mnv;
    mnv.x = p0->x;
    mnv.y = p0->y;
    mnv.z = p0->z;
    _mm_store_ps(&mnv.x, _mm_min_ps(_mm_min_ps(mnv.v, p1->v), p2->v));
    Math::Vector4f mxv;
    mxv.x = p0->x;
    mxv.y = p0->y;
    mxv.z = p0->z;
    _mm_store_ps(&mxv.x, _mm_max_ps(_mm_max_ps(mxv.v, p1->v), p2->v));

    if (mnv.x < Pathfinding::Grid::s_infinityClear && mxv.x > -Pathfinding::Grid::s_infinityClear)
    {
        Math::Vector4f pt;
        pt.z = 0.0f;
        pt.x = mxv.x;
        pt.y = mnv.y;
        int row = grid->RowOfPoint(pt);
        int rowMax = grid->RowOfPoint(mxv);
        int colMax = grid->ColumnOfPoint(mnv);
        int colMin = grid->ColumnOfPoint(pt);
        for (int rowIndex = row; rowIndex <= rowMax; ++rowIndex)
        {
            for (int column = colMax; column <= colMin; ++column)
            {
                unsigned char kind = grid->CellKind(rowIndex, column);
                if (kind >= 8 || kind == 7)
                {
                    Math::Vector4f buf;
                    const Math::Vector4f *r = grid->CellPosition(&buf, rowIndex, column, false, 0);
                    pt.v = r->v;
                    if (Geometry::PointInTriangle(&pt, p0, p1, p2))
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
float World::GetCellHeight(int areaId, const Math::Vector4f &position)
{
    AreaGridEntry *entry = areaGrids->Find(areaId);
    if (entry != 0)
    {
        Grid *grid = entry->grid;
        if (grid != 0 && grid->columns > 0 && grid->rows > 0)
        {
            int row = grid->RowOfPoint(position);
            int column = grid->ColumnOfPoint(position);
            return grid->CellHeight(row, column);
        }
    }
    return 0.0f;
}

} // namespace Pathfinding

// From src/AI/0x00A473F0_Pathfinding_World_Step.cpp
// FUNCTION: 0x00A473F0
int Pathfinding::World::Step(const PathEnd &start, const PathEnd &goal, unsigned int params, Path **pathPtr,
                             float timeLimit)
{
    int result = 8;
    if (*pathPtr != 0 && (*pathPtr)->waypointExtra != 0)
    {
        PathFollower *follower = (*pathPtr)->waypointExtra;
        if ((*pathPtr)->waypoints.InlineSize() == 0)
        {
            follower->fineExpansions = 0;
            (*pathPtr)->waypointExtra->elapsedTime = 0.0f;
            (*pathPtr)->waypointExtra->list14.Clear(false);
            (*pathPtr)->waypointExtra->list24.Clear(false);
            follower->currentNode = 0;
        }
        result = StepPath(start, goal, params, pathPtr, timeLimit);
    }
    return result;
}
