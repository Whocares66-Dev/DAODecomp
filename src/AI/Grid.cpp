#include "PCH/AIPCH.h"
#include "Pathfinding/Grid.h"
#include "Pathfinding/MapAbstraction.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Physics/IPhysicsScene.h"
#include "Math/CollisionOutputParameter.h"
#include "dao_vc8_intrin.h"
#include <limits>

#pragma intrinsic(_ReadWriteBarrier)

using namespace Pathfinding;

// Grid default constant in .rdata (0x00B5930C; 0x00B59308 is EPSILON from Vector3f.h).
extern const float kGridDefaultClearance = 1.0f; // 0x00B5930C

// FUNCTION: 0x00A48F00
Pathfinding::Grid::Grid()
{
    Math::Vector4f tmp;
    *(volatile float *)&tmp.w = 0.0f;
    float zero = tmp.w;
    origin.x = zero;
    origin.y = zero;
    origin.z = zero;
    this->normal.x = zero;
    this->normal.y = zero;
    this->normal.z = zero;
    volatile int *__restrict pc = &columns;
    *pc = 0;
    this->cellSize = s_defaultCellSize;
    this->rows = 0;
    this->clearance = 1.0f;
    this->cells = 0;
    this->heights = 0;
    this->cellPadding = 0.25f;
    this->soundData = 0;
    this->lightSubsets8 = 0;
    this->lightSubsets16 = 0;
    this->abstraction = 0;
    this->ownsArrays = false;
    this->ownsAbstraction = true;
}

// FUNCTION: 0x00A48F70
void Pathfinding::Grid::SetNormal(const Math::Vector4f *normal)
{
    this->normal.v = normal->v;
    Math::Vector4f tmp;
    this->normal.v = Vector3::Normalized(&tmp, &this->normal)->v;
}

// FUNCTION: 0x00A48FB0
bool Pathfinding::Grid::FindSubsetShift(unsigned int count, int rows, int columns, int *outShift)
{
    if (rows != -1 && columns != -1)
    {
        unsigned int height = rows;
        unsigned int width = columns;
        unsigned int product = height * width;
        int shift = 0;
        while (true)
        {
            if (product == count)
            {
                *outShift = shift;
                return true;
            }
            if (product == 0)
                break;
            shift++;
            product = (height >> shift) * (width >> shift);
        }
        return false;
    }
    return false;
}

// From src/AI/0x00A49010_Pathfinding_Grid_GetLightSubset.cpp
// FUNCTION: 0x00A49010
int Pathfinding::Grid::GetLightSubset(int row, int column)
{
    int subsetRow = row >> lightSubsetShift;
    int result = -1;
    int subsetColumn = column >> lightSubsetShift;
    if (subsetRow < lightSubsetRows && subsetColumn < lightSubsetColumns && subsetRow >= 0 && subsetColumn >= 0)
    {
        int idx = lightSubsetColumns * subsetRow + subsetColumn;
        if (lightSubsets8 != 0)
        {
            unsigned char b = lightSubsets8[idx];
            if (b != 0xff)
                return b;
        }
        else if (lightSubsets16 != 0)
        {
            unsigned short v = lightSubsets16[idx];
            if (v != 0xff)
                result = v;
        }
    }
    return result;
}

static inline bool IsValidCell(const Grid &grid, int row, int column)
{
    return row < grid.rows && column < grid.columns && row >= 0 && column >= 0;
}

// From src/AI/0x00A49070_Pathfinding_Grid_CellKind.cpp
// FUNCTION: 0x00A49070
unsigned char Pathfinding::Grid::CellKind(int row, int column)
{
    unsigned char result = 9;
    if (cells != 0 && IsValidCell(*this, row, column))
    {
        result = cells[column + columns * row] & 0xf;
    }
    return result;
}

// From src/AI/0x00A490B0_Pathfinding_Grid_AddPlaceableCounter.cpp
// FUNCTION: 0x00A490B0
void Pathfinding::Grid::AddPlaceableCounter(int row, int column)
{
    if (cells != 0 && IsValidCell(*this, row, column))
    {
        int idx = columns * row + column;
        int count = (cells[idx] >> 4) & 3;
        if (count < 3)
            ++count;
        cells[idx] ^= ((count << 4) ^ cells[idx]) & 0x30;
    }
}

// From src/AI/0x00A49110_Pathfinding_Grid_RemovePlaceableCounter.cpp
// FUNCTION: 0x00A49110
void Pathfinding::Grid::RemovePlaceableCounter(int row, int column)
{
    if (cells != 0 && IsValidCell(*this, row, column))
    {
        int idx = columns * row + column;
        int count = (cells[idx] >> 4) & 3;
        if (count > 0)
            --count;
        cells[idx] ^= ((count << 4) ^ cells[idx]) & 0x30;
    }
}

// From src/AI/0x00A49160_Pathfinding_Grid_CellCounter.cpp
// FUNCTION: 0x00A49160
int Pathfinding::Grid::CellCounter(int row, int column)
{
    int result = 0;
    if (cells != 0 && IsValidCell(*this, row, column))
    {
        result = (cells[columns * row + column] >> 4) & 3;
    }
    return result;
}

// From src/AI/0x00A491A0_Pathfinding_Grid_AddRingCounter.cpp
// FUNCTION: 0x00A491A0
void Pathfinding::Grid::AddRingCounter(int row, int column)
{
    if (cells != 0 && IsValidCell(*this, row, column))
    {
        int idx = columns * row + column;
        int level = cells[idx] >> 6;
        if (level < 3)
            ++level;
        cells[idx] = (cells[idx] & 0x3f) | (level << 6);
    }
}

// From src/AI/0x00A491F0_Pathfinding_Grid_RemoveRingCounter.cpp
// FUNCTION: 0x00A491F0
void Pathfinding::Grid::RemoveRingCounter(int row, int column)
{
    if (cells != 0 && IsValidCell(*this, row, column))
    {
        int idx = columns * row + column;
        int level = cells[idx] >> 6;
        if (level > 0)
            --level;
        cells[idx] = (cells[idx] & 0x3f) | (level << 6);
    }
}

// From src/AI/0x00A49240_Pathfinding_Grid_CellRingCounter.cpp
// FUNCTION: 0x00A49240
int Pathfinding::Grid::CellRingCounter(int row, int col)
{
    unsigned char *data = cells;
    int result = 0;
    if (data != 0 && IsValidCell(*this, row, col))
    {
        row = columns * row + col;
        _ReadWriteBarrier();
        unsigned char value = data[row];
        result = (value & 0xc0) > 0x40 ? 1 : value >> 6;
    }
    return result;
}

// From src/AI/0x00A49290_Pathfinding_Grid_CellSoundData.cpp
// FUNCTION: 0x00A49290
unsigned char Pathfinding::Grid::CellSoundData(int row, int column)
{
    unsigned char result = 0;
    if (soundData && IsValidCell(*this, row, column))
        result = soundData[column + columns * row];
    return result;
}

// From src/AI/0x00A492D0_Pathfinding_Grid_CellHeight.cpp
// FUNCTION: 0x00A492D0
float Pathfinding::Grid::CellHeight(int row, int column)
{
    float result = 0.0f;
    if (heights && IsValidCell(*this, row, column))
        result = heights[columns * row + column] * 0.0625f;
    return result;
}

// FUNCTION: 0x00AD48B0 `dynamic initializer for 's_infinityCellHeight''
static float s_infinityCellHeight = std::numeric_limits<float>::infinity();

// From src/AI/0x00A49320_Pathfinding_Grid_CellHeightDifference.cpp
// FUNCTION: 0x00A49320
float Pathfinding::Grid::CellHeightDifference(int row1, int column1, int row2, int column2)
{
    float result = s_infinityCellHeight;
    if (heights != 0 && IsValidCell(*this, row1, column1) && IsValidCell(*this, row2, column2))
    {
        int diff = heights[columns * row1 + column1] - heights[columns * row2 + column2];
        int absDiff = abs(diff);
        result = absDiff * 0.0625f;
    }
    return result;
}

static __forceinline bool SetCellXY(const Grid &grid, Math::Vector4f *out, int row, int column)
{
    out->x = grid.origin.x;
    out->y = grid.origin.y;
    out->z = grid.origin.z;
    if (IsValidCell(grid, row, column))
    {
        Math::Vector4f center;
        center.x = column * grid.cellSize + grid.cellPadding + out->x;
        out->x = center.x;
        center.y = row * grid.cellSize + grid.cellPadding + out->y;
        out->y = center.y;
        return true;
    }
    return false;
}

// FUNCTION: 0x00A493B0
Math::Vector4f *Pathfinding::Grid::CellCentreXY(Math::Vector4f *out, int row, int column)
{
    if (SetCellXY(*this, out, row, column))
        out->z = 0.0f;
    return out;
}

// From src/AI/0x00A49410_Pathfinding_Grid_RowOfPoint.cpp
// FUNCTION: 0x00A49410
int Pathfinding::Grid::RowOfPoint(const Math::Vector4f &point)
{
    int row = static_cast<int>(((point.y - cellPadding) - origin.y) / cellSize + 0.5);
    return row < 0 ? 0 : row;
}

// From src/AI/0x00A49440_Pathfinding_Grid_ColumnOfPoint.cpp
// FUNCTION: 0x00A49440
int Pathfinding::Grid::ColumnOfPoint(const Math::Vector4f &point)
{
    int col = static_cast<int>(((point.x - cellPadding) - origin.x) / cellSize + 0.5);
    return col < 0 ? 0 : col;
}

// FUNCTION: 0x00A49470
void Pathfinding::Grid::SetArrays(unsigned char *cells, short *heights, unsigned char *soundData,
                                  unsigned char *lightSubsets8, unsigned short *lightSubsets16, unsigned int lightCount)
{
    if (ownsArrays == true)
    {
        ownsArrays = false;
        if (this->soundData != 0)
        {
            ::operator delete(this->soundData);
            this->soundData = 0;
        }
        if (this->lightSubsets8 != 0)
        {
            ::operator delete(this->lightSubsets8);
            this->lightSubsets8 = 0;
        }
        if (this->lightSubsets16 != 0)
        {
            ::operator delete(this->lightSubsets16);
            this->lightSubsets16 = 0;
        }
        if (this->heights != 0)
        {
            ::operator delete(this->heights);
            this->heights = 0;
        }
        if (this->cells != 0)
        {
            ::operator delete(this->cells);
            this->cells = 0;
        }
    }
    this->cells = cells;
    this->heights = heights;
    this->soundData = soundData;
    this->lightSubsets8 = lightSubsets8;
    this->lightSubsets16 = lightSubsets16;
    if (!this->FindSubsetShift(lightCount, rows, columns, &lightSubsetShift))
    {
        this->lightSubsets8 = 0;
        this->lightSubsets16 = 0;
        return;
    }
    lightSubsetRows = rows >> lightSubsetShift;
    lightSubsetColumns = columns >> lightSubsetShift;
}

// From src/AI/0x00A49550_Pathfinding_Grid_SetCellKind.cpp
// FUNCTION: 0x00A49550
void Pathfinding::Grid::SetCellKind(int row, int column, unsigned char kind)
{
    if (IsValidCell(*this, row, column))
    {
        int index = columns * row + column;
        unsigned char *cell = cells + index;
        *cell ^= (cells[index] ^ kind) & 0xf;
    }
}

// From src/AI/0x00A49590_Pathfinding_Grid_HasOpenCellInBox.cpp
// FUNCTION: 0x00A49590
bool Pathfinding::Grid::HasOpenCellInBox(Math::Vector4f *boxMin, Math::Vector4f *boxMax, float margin,
                                         float heightTolerance)
{
    Math::Vector4f lo;
    lo.v = boxMin->v;
    lo.x = lo.x - margin;
    lo.y = lo.y - margin;
    Math::Vector4f hi;
    hi.v = boxMax->v;
    hi.x = hi.x + margin;
    hi.y = hi.y + margin;

    int row = RowOfPoint(lo);
    int maxRow = rows;
    int row0 = row < (maxRow - 1) ? row : (maxRow - 1);
    row0 = row0 < 0 ? 0 : (row < (maxRow - 1) ? row : (maxRow - 1));
    --maxRow;
    int col = ColumnOfPoint(lo);
    int columnLimit = columns;
    // Preserve the column limit across the two upper-point lookups.
    int maxCol = columnLimit - 1;
    int col0 = col < (columnLimit - 1) ? col : (columnLimit - 1);
    col0 = col0 < 0 ? 0 : (col < (columnLimit - 1) ? col : (columnLimit - 1));
    int rowHi = RowOfPoint(hi);
    int row1 = rowHi < maxRow ? rowHi : maxRow;
    row1 = row1 < 0 ? 0 : (rowHi < maxRow ? rowHi : maxRow);
    int colHi = ColumnOfPoint(hi);
    int columnCap = maxCol;
    int col1 = (colHi < columnCap ? colHi : columnCap) < 0 ? 0 : (colHi < columnCap ? colHi : columnCap);

    if (row0 <= row1 && col0 <= col1)
    {
        do
        {
            int c = col0;
            do
            {
                unsigned char kind = CellKind(row0, c);
                if (kind < 8)
                {
                    float h = CellHeight(row0, c);
                    if (boxMax->z > h - 1.0 && boxMin->z <= h + heightTolerance)
                    {
                        return true;
                    }
                }
                ++c;
            } while (c <= col1);
            ++row0;
        } while (row0 <= row1);
    }
    return false;
}

// From src/AI/0x00A49730_Pathfinding_MapAbstraction_Free.cpp
// FUNCTION: 0x00A49730
Pathfinding::MapAbstraction::~MapAbstraction() throw()
{
}

// From src/AI/0x00A497C0_Pathfinding_Grid_SetAbstraction.cpp
// FUNCTION: 0x00A497C0
void Pathfinding::Grid::SetAbstraction(MapAbstraction *mapAbstraction)
{
    MapAbstraction *old = this->abstraction;
    if (old != 0)
    {
        delete old;
        this->abstraction = 0;
    }
    this->abstraction = mapAbstraction;
}

// From src/AI/0x00A49800_Pathfinding_Grid_Grid.cpp
// FUNCTION: 0x00A49800
Pathfinding::Grid::~Grid()
{
    if (ownsArrays)
    {
        if (soundData)
        {
            ::operator delete(soundData);
            soundData = 0;
        }
        if (lightSubsets8)
        {
            ::operator delete(lightSubsets8);
            lightSubsets8 = 0;
        }
        if (lightSubsets16)
        {
            ::operator delete(lightSubsets16);
            lightSubsets16 = 0;
        }
        if (heights)
        {
            ::operator delete(heights);
            heights = 0;
        }
        if (cells)
        {
            ::operator delete(cells);
            cells = 0;
        }
    }
    MapAbstraction *p = abstraction;
    if (p)
    {
        delete p;
        abstraction = 0;
    }
}

extern Eclipse::IGraphicsInternal *g_graphics;

inline bool HitBit(const Math::CollisionOutputParameter &h, int bit)
{
    return (static_cast<unsigned>(h.collisionMask) >> bit) & 1;
}

// FUNCTION: 0x00A49890
bool Pathfinding::Grid::TraceGround(Math::Vector4f *position, Graphics::ISceneInstance *scene, unsigned char *flags)
{
    bool found = false;
    if (scene || (scene = g_graphics->GetCurrentScene()) != 0)
    {
        Physics::IPhysicsScene *physics = scene->GetPhysicsScene(0);
        if (physics)
        {
            Math::Vector4f rayOrigin(position->x, position->y, static_cast<float>(position->z + 1.0));
            Math::Vector4f direction(-normal.x, -normal.y, -normal.z);
            float highest = -1000000.0f;
            ECBase::ECDynArray<Math::CollisionOutputParameter> hits(0);
            physics->RaycastAllRay(&hits, &rayOrigin.x, &direction.x, 0x2000024, 0);
            for (unsigned int i = 0; i < hits.InlineSize(); ++i)
            {
                if (!HitBit(hits[i], 25) && HitBit(hits[i], 24))
                    continue;
                int material = 0;
                if (flags && HitBit(hits[i], 5) && !(hits[i].collisionMask & (1u << 12)))
                {
                    Physics::ISimulatable *owner = hits[i].ownerSimulatable;
                    static_cast<GraphicsStructures::Object *>(owner)->GetSoundMaterial(&material);
                }
                const Math::CollisionOutputParameter::Point3 &point = hits[i].point;
                Vector3 xyz;
                xyz.x = point.x;
                xyz.y = point.y;
                xyz.z = point.z;
                Math::Vector4f hitp;
                hitp.CopyXYZ(&xyz.x);
                Math::Vector4f aligned(hitp.x, hitp.y, hitp.z);
                found = true;
                Math::Vector4f candidate(aligned.v);
                if (candidate.z > highest)
                {
                    position->v = candidate.v;
                    highest = position->z;
                    if (flags)
                        *flags = static_cast<unsigned char>(material);
                }
            }
        }
    }
    return found;
}

// FUNCTION: 0x00A49B70
Math::Vector4f *Pathfinding::Grid::CellPosition(Math::Vector4f *out, int row, int column, bool useTrace,
                                                Graphics::ISceneInstance *scene)
{
    if (SetCellXY(*this, out, row, column))
    {
        if (!useTrace)
        {
            out->z = CellHeight(row, column);
            return out;
        }
        TraceGround(out, scene, 0);
    }
    return out;
}

// From src/AI/0x00A49BF0_Pathfinding_Grid_CanStepCoarse.cpp
// FUNCTION: 0x00A49BF0
int Pathfinding::Grid::CanStepCoarse(int row1, int column1, int row2, int column2)
{
    if (CellKind(row1, column1) < 9 && CellKind(row2, column2) < 9 &&
        CellHeightDifference(row1, column1, row2, column2) <= 0.5f)
        return 1;
    return 0;
}

// From src/AI/0x00A49C50_Pathfinding_Grid_IsWalkableCell.cpp
// FUNCTION: 0x00A49C50
bool Pathfinding::Grid::IsWalkableCell(int row, int column)
{
    unsigned char kind = CellKind(row, column);
    return kind < 9;
}
