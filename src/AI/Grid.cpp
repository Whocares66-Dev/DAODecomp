// The original translation unit of the object 0x00A48E30..0x00A49C70 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// The original translation unit of the object 0x00A48E30..0x00A49C70 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Pathfinding/AreaGridMap.h"

typedef std::map<int, Pathfinding::AreaGridEntry *>::_Mybase ClipTree;

template <> void ClipTree::_Erase(_Nodeptr);

template <> ClipTree::iterator ClipTree::erase(iterator first, iterator last);

template <> __declspec(noinline) ClipTree::_Nodeptr ClipTree::_Buynode()
{
    _Nodeptr node = this->_Alnod.allocate(1);
    this->_Alptr.construct(&_Left(node), 0);
    this->_Alptr.construct(&_Parent(node), 0);
    this->_Alptr.construct(&_Right(node), 0);
    _Color(node) = _Black;
    _Isnil(node) = false;
    return node;
}

template <> __declspec(noinline) void ClipTree::const_iterator::_Inc()
{
    _SCL_SECURE_VALIDATE(this->_Mycont != NULL);
    if (_Isnil(_Ptr))
    {
        _SCL_SECURE_OUT_OF_RANGE;
    }
    else if (!_Isnil(_Right(_Ptr)))
    {
        _Ptr = _Min(_Right(_Ptr));
    }
    else
    {
        _Nodeptr parent;
        while (!_Isnil(parent = _Parent(_Ptr)) && _Ptr == _Right(parent))
            _Ptr = parent;
        _Ptr = parent;
    }
}

#include "Pathfinding/Grid.h"
#include <intrin.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include "Math/Vector3.h"
#include "Pathfinding/MapAbstraction.h"
#pragma intrinsic(_ReadWriteBarrier)

extern float DAT_00C4C0D0;

#include <deque>

namespace Pathfinding
{
struct Block3
{
    int *first;
    int *last;
    int *end;
    void Tidy()
    {
        if (first != 0)
        {
            ::operator delete(first);
        }
        first = 0;
        last = 0;
        end = 0;
    }
};

struct BlockList
{
    int *first;
    int *last;
    unsigned size() const
    {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
};

} // namespace Pathfinding

void __cdecl _invalid_parameter_noinfo();

using namespace Pathfinding;

namespace Pathfinding
{
struct Binding
{
    unsigned int a;
    int b;
    unsigned char c;
    unsigned char pad[3];
};

struct BindingVec
{
    Binding *first;
    Binding *last;
    Binding *end;

    unsigned int size() const
    {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    bool empty() const
    {
        return size() == 0;
    }
    Binding &operator[](unsigned int i)
    {
        if (first == 0 || !(i < size()))
        {
            _invalid_parameter_noinfo();
        }
        return first[i];
    }
    void pop_back()
    {
        if (first != 0 && size() != 0)
        {
            last = last - 1;
        }
    }
};

struct SuperPlace
{
    unsigned int block;
    int entrance;
    unsigned char place;
    unsigned char pad[3];
};

struct SuperPlaceVec
{
    SuperPlace *first;
    SuperPlace *last;
    SuperPlace *end;

    unsigned int size() const
    {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    bool empty() const
    {
        return size() == 0;
    }
    SuperPlace &operator[](unsigned int i)
    {
        if (first == 0 || !(i < size()))
        {
            _invalid_parameter_noinfo();
        }
        return first[i];
    }
    void pop_back()
    {
        if (first != 0 && size() != 0)
        {
            last = last - 1;
        }
    }
};

struct ListRef
{
    union {
        unsigned int *ptr;
        unsigned int count;
    };
    int index;
    int pad[2];
};

} // namespace Pathfinding

struct UintVec
{
    unsigned int *first;
    unsigned int *last;
    __forceinline unsigned int &operator[](unsigned int i)
    {
        if (!(i < (first == 0 ? 0u : (unsigned int)(last - first))))
        {
            _invalid_parameter_noinfo();
        }
        return *(first + i);
    }
};

__forceinline unsigned int checkedBytes(unsigned char *first, unsigned char *last)
{
    return first == 0 ? 0 : (unsigned int)(last - first);
}

__forceinline int checkedCount(Pathfinding::Block *first, Pathfinding::Block *last)
{
    return first == 0 ? 0 : int(last - first);
}

__forceinline short addBlock(int block, int delta)
{
    return (short)(block + delta);
}

// FUNCTION: 0x00842950 std::_Tree<std::_Tmap_traits<int,Pathfinding::AreaGridEntry *,std::less<int>,std::allocator<std::pair<int const ,Pathfinding::AreaGridEntry *> >,0> >::insert
// FUNCTION: 0x00A48E30
bool Pathfinding::AreaGridMap::AddAreaGrid(int areaId, unsigned int s0, AreaGridBounds bounds, void *extra)
{
    if (Find(areaId) == 0)
    {
        AreaGridEntry *node = new AreaGridEntry(bounds, true, extra);
        node->unk4 = areaId;
        node->unk8 = s0;
        bounds.v1 = (unsigned int)node;
        bounds.v0 = areaId;
        entries.insert(*reinterpret_cast<std::pair<const int, AreaGridEntry *> *>(&bounds.v0));
    }
    return true;
}

// FUNCTION: 0x00A48F00
Pathfinding::Grid::Grid()
{
    Math::Vector4f tmp;
    *(volatile float *)&tmp.w = 0.0f;
    float zero = tmp.w;
    originX = zero;
    originY = zero;
    baseZ = zero;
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
    this->unk59 = true;
}

// FUNCTION: 0x00A48F70
void Pathfinding::Grid::SetNormal(Math::Vector4f *normal)
{
    *(__m128 *)&this->normal = *(__m128 *)normal;
    Math::Vector4f tmp;
    *(__m128 *)&this->normal = *(__m128 *)Vector3::Normalized(reinterpret_cast<Vector3 *>(&tmp),
                                                              reinterpret_cast<const Vector3 *>(&this->normal));
}

// FUNCTION: 0x00A48FB0
bool Pathfinding::Grid::FindSubsetShift(unsigned int count, int rows, int columns, int *outShift)
{
    if (rows != -1 && columns != -1)
    {
        int product = rows * columns;
        int shift = 0;
        while (true)
        {
            if (product == (int)count)
            {
                *outShift = shift;
                return true;
            }
            if (product == 0)
                break;
            shift++;
            product = ((unsigned int)rows >> shift) * ((unsigned int)columns >> shift);
        }
        return false;
    }
    return false;
}

// From src/AI/0x00A49010_Pathfinding_Grid_GetLightSubset.cpp
// FUNCTION: 0x00A49010
int Pathfinding::Grid::GetLightSubset(int row, int column)
{
    int iVar4 = row >> lightSubsetShift;
    int result = -1;
    int iVar5 = column >> lightSubsetShift;
    if (iVar4 < lightSubsetRows && iVar5 < lightSubsetColumns && iVar4 >= 0 && iVar5 >= 0)
    {
        int idx = lightSubsetColumns * iVar4 + iVar5;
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

// From src/AI/0x00A49070_Pathfinding_Grid_CellKind.cpp
// FUNCTION: 0x00A49070
unsigned char Pathfinding::Grid::CellKind(int row, int column)
{
    unsigned char result = 9;
    if (this->cells != 0)
    {
        if (row < this->rows && column < this->columns && row >= 0 && column >= 0)
        {
            result = this->cells[column + this->columns * row] & 0xf;
        }
    }
    return result;
}

// From src/AI/0x00A490B0_Pathfinding_Grid_AddPlaceableCounter.cpp
// FUNCTION: 0x00A490B0
void Pathfinding::Grid::AddPlaceableCounter(int row, int column)
{
    if (this->cells != 0)
    {
        if (row < this->rows && column < this->columns && row >= 0 && column >= 0)
        {
            int idx = this->columns * row + column;
            int bVar2 = (this->cells[idx] >> 4) & 3;
            if (bVar2 < 3)
            {
                bVar2 = bVar2 + 1;
            }
            this->cells[idx] = this->cells[idx] ^ ((unsigned char)(bVar2 << 4) ^ this->cells[idx]) & 0x30;
        }
    }
}

// From src/AI/0x00A49110_Pathfinding_Grid_RemovePlaceableCounter.cpp
// FUNCTION: 0x00A49110
void Pathfinding::Grid::RemovePlaceableCounter(int row, int column)
{
    if (this->cells != 0)
    {
        if (row < this->rows && column < this->columns && row >= 0 && column >= 0)
        {
            int idx = this->columns * row + column;
            int count = (this->cells[idx] >> 4) & 3;
            if (count > 0)
                count = count - 1;
            this->cells[idx] = this->cells[idx] ^ ((unsigned char)(count << 4) ^ this->cells[idx]) & 0x30;
        }
    }
}

// From src/AI/0x00A49160_Pathfinding_Grid_CellCounter.cpp
// FUNCTION: 0x00A49160
int Pathfinding::Grid::CellCounter(int row, int column)
{
    int result = 0;
    if (this->cells != 0 && row < this->rows && column < this->columns && row >= 0 && column >= 0)
    {
        result = (this->cells[this->columns * row + column] >> 4) & 3;
    }
    return result;
}

// From src/AI/0x00A491A0_Pathfinding_Grid_AddRingCounter.cpp
// FUNCTION: 0x00A491A0
void Pathfinding::Grid::AddRingCounter(int row, int column)
{
    if (this->cells != 0)
    {
        if (row < this->rows && column < this->columns && row >= 0 && column >= 0)
        {
            int idx = this->columns * row + column;
            unsigned int level = this->cells[idx] >> 6;
            if ((int)level < 3)
            {
                level = level + 1;
            }
            this->cells[idx] = (unsigned char)((this->cells[idx] & 0x3f) | (level << 6));
        }
    }
}

// From src/AI/0x00A491F0_Pathfinding_Grid_RemoveRingCounter.cpp
// FUNCTION: 0x00A491F0
void Pathfinding::Grid::RemoveRingCounter(int row, int column)
{
    if (cells != 0 && row < rows && column < columns && row >= 0 && column >= 0)
    {
        int idx = columns * row + column;
        int v = cells[idx] >> 6;
        if (v > 0)
        {
            v = v - 1;
        }
        cells[idx] = (unsigned char)((cells[idx] & 0x3f) | (v << 6));
    }
}

// From src/AI/0x00A49240_Pathfinding_Grid_CellRingCounter.cpp
// FUNCTION: 0x00A49240
int Pathfinding::Grid::CellRingCounter(int row, int col)
{
    unsigned char *data = cells;
    int result = 0;
    if (data != 0 && row < rows && col < columns && row >= 0 && col >= 0)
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
    if (this->soundData != 0)
    {
        if (row < this->rows && column < this->columns && row >= 0 && column >= 0)
        {
            result = this->soundData[column + this->columns * row];
        }
    }
    return result;
}

// From src/AI/0x00A492D0_Pathfinding_Grid_CellHeight.cpp
// FUNCTION: 0x00A492D0
float Pathfinding::Grid::CellHeight(int row, int column)
{
    float result = 0.0f;
    if (heights != 0 && row < rows)
    {
        if (column < columns && row >= 0 && column >= 0)
        {
            result = (float)(int)heights[columns * row + column] * 0.0625;
        }
    }
    return result;
}

// From src/AI/0x00A49320_Pathfinding_Grid_CellHeightDifference.cpp
// FUNCTION: 0x00A49320
float Pathfinding::Grid::CellHeightDifference(int row1, int column1, int row2, int column2)
{
    float result = DAT_00C4C0D0;
    if (heights != 0 && row1 < rows && column1 < columns && row1 >= 0 && column1 >= 0 && row2 < rows &&
        column2 < columns && row2 >= 0 && column2 >= 0)
    {
        int diff = (int)heights[columns * row1 + column1] - (int)heights[columns * row2 + column2];
        int absDiff = abs(diff);
        result = (float)(absDiff * 0.0625);
    }
    return result;
}

// FUNCTION: 0x00A493B0
float *Pathfinding::Grid::CellCentreXY(float *out, int row, int column)
{
    __declspec(align(16)) float tmp[3];
    out[0] = originX;
    out[1] = originY;
    out[2] = baseZ;
    tmp[0] = 0.0f;
    if (row < rows && column < columns && row >= 0 && column >= 0)
    {
        out[0] = (float)column * cellSize + cellPadding + out[0];
        out[1] = (float)row * cellSize + cellPadding + out[1];
        out[2] = 0.0f;
    }
    return out;
}

// From src/AI/0x00A49410_Pathfinding_Grid_RowOfPoint.cpp
// FUNCTION: 0x00A49410
int Pathfinding::Grid::RowOfPoint(float *point)
{
    int row = (int)(((point[1] - cellPadding) - originY) / cellSize + 0.5);
    return row < 0 ? 0 : row;
}

// From src/AI/0x00A49440_Pathfinding_Grid_ColumnOfPoint.cpp
// FUNCTION: 0x00A49440
int Pathfinding::Grid::ColumnOfPoint(float *point)
{
    int col = (int)(((*point - cellPadding) - originX) / cellSize + 0.5);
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
    if (row < this->rows)
    {
        if (column < this->columns && row >= 0 && column >= 0)
        {
            int index = this->columns * row + column;
            unsigned char *cell = this->cells + index;
            *cell = *cell ^ ((unsigned char)(this->cells[index] ^ kind) & 0xf);
        }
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

    int row = RowOfPoint(&lo.x);
    int maxRow = rows;
    int row0 = row < (maxRow - 1) ? row : (maxRow - 1);
    row0 = row0 < 0 ? 0 : (row < (maxRow - 1) ? row : (maxRow - 1));
    --maxRow;
    int col = ColumnOfPoint(&lo.x);
    int columnLimit = columns;
    // Preserve the column limit across the two upper-point lookups.
    volatile int maxCol = columnLimit - 1;
    int col0 = col < (columnLimit - 1) ? col : (columnLimit - 1);
    col0 = col0 < 0 ? 0 : (col < (columnLimit - 1) ? col : (columnLimit - 1));
    int rowHi = RowOfPoint(&hi.x);
    int row1 = rowHi < maxRow ? rowHi : maxRow;
    row1 = row1 < 0 ? 0 : (rowHi < maxRow ? rowHi : maxRow);
    int colHi = ColumnOfPoint(&hi.x);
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
void Pathfinding::MapAbstraction::Free()
{
    ((Block3 *)&Storage(savedSuperPlaces).first)->Tidy();
    ((Block3 *)&Storage(savedPlaces).first)->Tidy();
    reinterpret_cast<FloodBits &>(floodVisited).bitCount = 0;
    ((Block3 *)&Storage(reinterpret_cast<FloodBits &>(floodVisited).words).first)->Tidy();
    ((Block3 *)&Storage(memory).first)->Tidy();
    ((Block3 *)&Storage(blocks).first)->Tidy();
}

// From
// src/AI/0x00A4A8E0_Pathfinding_MapAbstraction_OverrideSuperEntrancePlace.cpp
#define SuperBlockCells() (blockSize + blockSize)
#undef SuperBlockCells

// From src/AI/0x00A497C0_Pathfinding_Grid_SetAbstraction.cpp
// FUNCTION: 0x00A497C0
void Pathfinding::Grid::SetAbstraction(void *mapAbstraction)
{
    MapAbstraction *old = this->abstraction;
    if (old != 0)
    {
        old->Free();
        ::operator delete(old);
        this->abstraction = 0;
    }
    this->abstraction = (MapAbstraction *)mapAbstraction;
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
        p->Free();
        ::operator delete(p);
        abstraction = 0;
    }
}

#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Physics/IPhysicsScene.h"
#include "Math/CollisionOutputParameter.h"
#include "GraphicsStructures/Object.h"
#include "ECBase/ECDynArray.h"

extern Eclipse::IGraphicsInternal *g_graphics;

extern Math::CollisionOutputParameter g_collisionOutputParameter;

__forceinline Math::CollisionOutputParameter &HitAt(ECBase::ECDynArray<Math::CollisionOutputParameter> &hits,
                                                    unsigned int i)
{
    if (i < hits.InlineSize())
        return hits.CheckedAt(i);
    return g_collisionOutputParameter;
}

__forceinline bool HitBit(const Math::CollisionOutputParameter &h, int bit)
{
    return (unsigned char)((unsigned)h.collisionMask >> bit) & 1;
}

struct __declspec(align(16)) AlignedPoint
{
    Vector3 point;
    __forceinline explicit AlignedPoint(Vector3 &source)
    {
        point.CopyXYZ(&source);
    }
};

// FUNCTION: 0x00A49890
bool Pathfinding::Grid::TraceGround(float *position, CCArea *area, int flags)
{
    bool found = false;
    Graphics::ISceneInstance *scene = reinterpret_cast<Graphics::ISceneInstance *>(area);
    if (scene || (scene = g_graphics->GetCurrentScene()) != 0)
    {
        Physics::IPhysicsScene *physics = static_cast<Physics::IPhysicsScene *>(scene->GetPhysicsScene(0));
        if (physics)
        {
            Math::Vector4f origin(position[0], position[1], static_cast<float>(position[2] + 1.0));
            Math::Vector4f direction(-normal.x, -normal.y, -normal.z);
            float highest = -1000000.0f;
            ECBase::ECDynArray<Math::CollisionOutputParameter> hits(0);
            physics->RaycastAllRay(&hits, &origin.x, &direction.x, 0x2000024, 0);
            for (unsigned int i = 0; i < hits.InlineSize(); ++i)
            {
                if (!HitBit(HitAt(hits, i), 25) && HitBit(HitAt(hits, i), 24))
                    continue;
                int material = 0;
                if (flags && HitBit(HitAt(hits, i), 5) && !(HitAt(hits, i).collisionMask & (1u << 12)))
                {
                    Physics::ISimulatable *owner =
                        reinterpret_cast<Physics::ISimulatable *>(HitAt(hits, i).ownerSimulatable);
                    static_cast<GraphicsStructures::Object *>(owner)->GetSoundMaterial(&material);
                }
                const Math::CollisionOutputParameter::Point3 &point = HitAt(hits, i).point;
                Vector3 xyz;
                xyz.x = point.x;
                xyz.y = point.y;
                xyz.z = point.z;
                const AlignedPoint &hitp = AlignedPoint(xyz);
                Math::Vector4f aligned;
                aligned.x = hitp.point.x;
                aligned.y = hitp.point.y;
                aligned.z = hitp.point.z;
                found = true;
                Math::Vector4f candidate;
                candidate.v = aligned.v;
                if (candidate.z > highest)
                {
                    _mm_store_ps(position, candidate.v);
                    highest = position[2];
                    if (flags)
                        *reinterpret_cast<unsigned char *>(flags) = static_cast<unsigned char>(material);
                }
            }
        }
    }
    return found;
}

// FUNCTION: 0x00A49B70
float *Pathfinding::Grid::CellPosition(float *out, int row, int column, bool useTrace, CCArea *area)
{
    // The original aligns the stack for the local vector.
    Math::Vector4f tmp;
    out[0] = originX;
    out[1] = originY;
    out[2] = baseZ;
    if (row < rows && column < columns && row >= 0 && column >= 0)
    {
        out[0] = (float)column * cellSize + cellPadding + out[0];
        out[1] = (float)row * cellSize + cellPadding + out[1];
        if (!useTrace)
        {
            out[2] = CellHeight(row, column);
            return out;
        }
        TraceGround(out, area, 0);
    }
    return out;
}

// From src/AI/0x00A49BF0_Pathfinding_Grid_CanStepCoarse.cpp
// FUNCTION: 0x00A49BF0
int Pathfinding::Grid::CanStepCoarse(int row1, int column1, int row2, int column2)
{
    if (CellKind(row1, column1) < 9)
    {
        if (CellKind(row2, column2) < 9)
        {
            if (CellHeightDifference(row1, column1, row2, column2) <= 0.5f)
            {
                return 1;
            }
        }
    }
    return 0;
}

// From src/AI/0x00A49C50_Pathfinding_Grid_IsWalkableCell.cpp
// FUNCTION: 0x00A49C50
bool Pathfinding::Grid::IsWalkableCell(int row, int column)
{
    unsigned char kind = CellKind(row, column);
    return kind < 9;
}
