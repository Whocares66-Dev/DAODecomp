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
bool Pathfinding::World::RemoveAreaGrid(int areaId)
{
    return areaGrids->RemoveAreaGrid(areaId);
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

static inline bool WalkStraight(Pathfinding::Pathfinder &pathfinder, const Math::Vector4f &from,
                                const Math::Vector4f &to, int flagA, int flagB)
{
    return pathfinder.CanWalkStraight(from, to, static_cast<char>(flagA), static_cast<char>(flagB));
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
        if (WalkStraight(pathfinder, start.position, goal.position, flagA, flagB))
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
        return WalkStraight(pathfinder, from, to, flagA, flagB);
    }
    return false;
}

static inline bool HasGridCells(const Pathfinding::Grid *grid)
{
    return grid != 0 && grid->columns > 0 && grid->rows > 0;
}

// From src/AI/0x00A467A0_Pathfinding_World_StepPath.cpp
// FUNCTION: 0x00A467A0
int Pathfinding::World::StepPath(const PathEnd &start, const PathEnd &goal, unsigned int params, Path **pathPtr,
                                 float timeLimit)
{
    int result = 8;
    pathfinder.BeginStep(timer, timeLimit);
    pathfinder.moverSize = (*pathPtr)->waypointExtra->moverRadius;
    AreaGridEntry *entry = areaGrids->Find(start.areaId);
    if (entry != 0)
    {
        pathfinder.areaGrid = entry;
        Grid *grid = entry->grid;
        if (HasGridCells(grid))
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
        AreaGridEntry *entry = areaGrids->Find(*areaId);
        if (entry != 0)
        {
            Grid *grid = entry->grid;
            if (HasGridCells(grid))
            {
                result = grid->clearance;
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
        if (HasGridCells(grid))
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

static inline float GridCellSize(const Pathfinding::Grid &grid)
{
    return grid.cellSize;
}

static inline float RoundStampSizeUp(double value)
{
    return static_cast<float>(ceil(value));
}

// From src/AI/0x00A468F0_Pathfinding_World_GetStampRecordSize.cpp
// FUNCTION: 0x00A468F0
int Pathfinding::World::GetStampRecordSize(int areaId, float radius)
{
    AreaGridEntry *entry = areaGrids->Find(areaId);
    if (entry != 0)
    {
        Grid *grid = entry->grid;
        if (HasGridCells(grid))
        {
            // Keep a single-precision copy of the cell size before dividing the diameter.
            const float &cellSize = GridCellSize(*grid);
            const float diameter = (radius + radius) / cellSize;
            const float roundedDiameter = RoundStampSizeUp(diameter);
            const int cells = static_cast<int>(roundedDiameter);
            const float bytes = cells * cells * 0.125f;
            const float roundedBytes = RoundStampSizeUp(bytes);
            return static_cast<int>(roundedBytes);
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
        if (HasGridCells(grid))
        {
            return GridCellSize(*grid);
        }
    }
    return 0.5f;
}

// From src/AI/0x00A469C0_Pathfinding_World_StampCreature.cpp
// FUNCTION: 0x00A469C0
void Pathfinding::World::StampCreature(bool lift, const PathEnd &stamp, float radius, unsigned char ghost,
                                       unsigned char soft, unsigned char *record)
{
    const float radiusPadding = soft ? 0.5f : 1.0f;
    const Math::Vector4f &position = stamp.position;
    AreaGridEntry *entry = areaGrids->Find(stamp.areaId);
    if (entry == 0)
    {
        return;
    }
    Pathfinding::Grid *grid = entry->grid;
    if (grid == 0 || grid->columns <= 0 || grid->rows <= 0)
    {
        return;
    }
    const float cellSize = GridCellSize(*grid);
    double paddedRadius = radius;
    paddedRadius += radiusPadding;
    Math::Vector4f lo;
    Math::Vector4f hi;
    lo.x = position.x - paddedRadius;
    lo.y = position.y - paddedRadius;
    lo.z = 0.0f;
    hi.x = position.x + paddedRadius;
    hi.y = position.y + paddedRadius;
    hi.z = 0.0f;
    int minCol = grid->ColumnOfPoint(lo);
    int minRow = grid->RowOfPoint(lo);
    int maxCol = grid->ColumnOfPoint(hi);
    int maxRow = grid->RowOfPoint(hi);
    int centerCol = grid->ColumnOfPoint(position);
    int centerRow = grid->RowOfPoint(position);
    int bitIndex = -1;

    const float radiusSquared = radius * radius;
    const float paddedRadiusSquared = static_cast<float>(paddedRadius * paddedRadius);
    const float halfCellDiagonalSquared = cellSize * cellSize * 0.5f;
    int lastCol = -1;
    int lastRow = -1;
    const float zero = 0.0f;
    for (int row = minRow; row <= maxRow; ++row)
    {
        for (int col = minCol; col <= maxCol; ++col)
        {
            bool isRing = false;
            if (row != centerRow || col != centerCol)
            {
                Math::Vector4f center;
                grid->CellCentreXY(&center, row, col);
                const Math::Vector4f delta(_mm_sub_ps(center.v, position.v));
                float distanceSquared = delta.x * delta.x + delta.y * delta.y + zero * zero;
                if (distanceSquared > radiusSquared && !(distanceSquared - radiusSquared < halfCellDiagonalSquared))
                {
                    if (distanceSquared > paddedRadiusSquared || ghost)
                        continue;
                    isRing = true;
                }
            }
            if (row == lastRow && col == lastCol)
                continue;
            lastRow = row;
            lastCol = col;
            int kind = grid->CellKind(row, col);
            ++bitIndex;
            if (!lift)
            {
                if (kind < 7 && kind != 6 && (!isRing || static_cast<unsigned>(grid->CellRingCounter(row, col)) < 3u))
                {
                    record[bitIndex >> 3] |= 1 << (bitIndex & 7);
                    if (isRing || soft)
                    {
                        grid->AddRingCounter(row, col);
                    }
                    else
                    {
                        grid->SetCellKind(row, col, ghost ? 5 : 6);
                    }
                }
            }
            else
            {
                unsigned char stamped = record[bitIndex >> 3] & 1;
                record[bitIndex >> 3] >>= 1;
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

// From src/AI/0x00A46CC0_Pathfinding_World_StampPatch.cpp
// FUNCTION: 0x00A46CC0
void Pathfinding::World::StampPatch(int objectId, unsigned int areaId, Math::Vector4f *position, void *facing,
                                    Pathfinding::Grid *patch, int mode)
{
    AreaGridEntry *entry = areaGrids->Find(areaId);
    if (entry == 0)
    {
        return;
    }
    Pathfinding::Grid *grid = entry->grid;
    if (grid == 0 || grid->columns <= 0 || grid->rows <= 0)
    {
        return;
    }
    Quaternion rotation(0.0f, 0.0f, 0.0f, 1.0f);
    rotation = Quaternion::FromTo(&Vector3::UnitY()->x, static_cast<const float *>(facing));
    for (int patchColumn = 0; patchColumn < patch->columns; ++patchColumn)
    {
        for (int patchRow = 0; patchRow < patch->rows; ++patchRow)
        {
            Math::Vector4f cell;
            Math::Vector4f worldPosition;
            const Math::Vector4f *localPosition = patch->CellPosition(&cell, patchRow, patchColumn, false, 0);

            Quaternion::RotateVector(&worldPosition, &rotation, localPosition);
            worldPosition.v = _mm_add_ps(position->v, worldPosition.v);
            int row = grid->RowOfPoint(worldPosition);
            int column = grid->ColumnOfPoint(worldPosition);
            switch (mode)
            {
            case 0:
                if (grid->CellKind(row, column) < 8)
                {
                    grid->SetCellKind(row, column, patch->CellKind(patchRow, patchColumn));
                }
                break;
            case 1:
                if (grid->CellKind(row, column) == 8 || grid->CellKind(row, column) == 7)
                    grid->SetCellKind(row, column, 1);
                break;
            }
        }
    }
}

// From src/AI/0x00A46E60_Pathfinding_World_StampPlaceablePatch.cpp
// FUNCTION: 0x00A46E60
void Pathfinding::World::StampPlaceablePatch(int objectId, int areaId, Math::Vector4f *position, void *orientation,
                                             Pathfinding::Grid *patch, int mode)
{
    AreaGridEntry *entry = areaGrids->Find(areaId);
    if (entry == 0)
        return;
    Grid *grid = entry->grid;
    if (grid == 0 || grid->columns <= 0 || grid->rows <= 0)
        return;

    Quaternion rotation(0.0f, 0.0f, 0.0f, 1.0f);
    rotation = Quaternion::FromTo(&Vector3::UnitY()->x, static_cast<const float *>(orientation));

    for (int patchColumn = 0; patchColumn < patch->columns; ++patchColumn)
    {
        for (int patchRow = 0; patchRow < patch->rows; ++patchRow)
        {
            Math::Vector4f cell;
            Math::Vector4f worldPosition;
            const Math::Vector4f *localPosition = patch->CellPosition(&cell, patchRow, patchColumn, false, 0);
            Quaternion::RotateVector(&worldPosition, &rotation, localPosition);
            worldPosition.v = _mm_add_ps(position->v, worldPosition.v);
            int row = grid->RowOfPoint(worldPosition);
            int column = grid->ColumnOfPoint(worldPosition);
            switch (mode)
            {
            case 0:
                grid->AddPlaceableCounter(row, column);
                break;
            case 1:
                grid->RemovePlaceableCounter(row, column);
                break;
            }
        }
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
    const float cellSize = GridCellSize(*grid);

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
                    Math::Vector4f cellPosition;

                    cell.v = grid->CellPosition(&cellPosition, row, col, false, 0)->v;
                    if (static_cast<char>(Geometry::PointWithinRadius2D(&cell, position, radius)))
                    {
                        return false;
                    }
                    delta.v = _mm_sub_ps(cell.v, position->v);
                    float dx = delta.x;
                    float dy = delta.y;
                    const float zero = 0.0f;
                    float distanceSquared = (dy * dy + dx * dx) + zero * zero;
                    float distance = sqrtf(distanceSquared);
                    if (distance < cellSize)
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
    AreaGridEntry *entry = areaGrids->Find(areaId);
    if (entry == 0)
    {
        return false;
    }
    Pathfinding::Grid *grid = entry->grid;
    if (grid == 0)
    {
        return false;
    }
    if (grid->columns <= 0 || grid->rows <= 0)
    {
        return false;
    }
    Math::Vector4f minimum;
    minimum.x = p0->x;
    minimum.y = p0->y;
    minimum.z = p0->z;
    _mm_store_ps(&minimum.x, _mm_min_ps(_mm_min_ps(minimum.v, p1->v), p2->v));
    Math::Vector4f maximum;
    maximum.x = p0->x;
    maximum.y = p0->y;
    maximum.z = p0->z;
    _mm_store_ps(&maximum.x, _mm_max_ps(_mm_max_ps(maximum.v, p1->v), p2->v));

    if (minimum.x < Pathfinding::Grid::s_infinityClear && maximum.x > -Pathfinding::Grid::s_infinityClear)
    {
        Math::Vector4f point;
        point.z = 0.0f;
        point.x = maximum.x;
        point.y = minimum.y;
        int row = grid->RowOfPoint(point);
        int rowMax = grid->RowOfPoint(maximum);
        int colMin = grid->ColumnOfPoint(minimum);
        int colMax = grid->ColumnOfPoint(point);
        for (int rowIndex = row; rowIndex <= rowMax; ++rowIndex)
        {
            for (int column = colMin; column <= colMax; ++column)
            {
                unsigned char kind = grid->CellKind(rowIndex, column);
                if (kind >= 8 || kind == 7)
                {
                    Math::Vector4f cellPosition;
                    point.v = grid->CellPosition(&cellPosition, rowIndex, column, false, 0)->v;
                    if (Geometry::PointInTriangle(&point, p0, p1, p2))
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
        if (HasGridCells(grid))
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
