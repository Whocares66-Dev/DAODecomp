// The original translation unit of the object 0x00A455A0..0x00A457E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define PATHFINDING_SEARCH_ENVIRONMENT_IMPLEMENTATION
#include <limits>
#include "Pathfinding/Grid.h"
#include <intrin.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include "Math/Vector3.h"
#include "Pathfinding/MapAbstraction.h"
#pragma intrinsic(_ReadWriteBarrier)

extern float DAT_00C4C0D0;

const float Pathfinding::Grid::s_defaultCellSize = 0.75f;

#include "Pathfinding/SearchEnvironment.h"
#include "Pathfinding/MapSuperAbstractionSearchEnvironment.h"

// From src/AI/0x00A455A0_Pathfinding_Grid_CanStepOnto.cpp
// FUNCTION: 0x00A455A0
bool Pathfinding::Grid::CanStepOnto(unsigned row, unsigned column)
{
    unsigned char kind = CellKind(row, column);
    return kind < 8;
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

float Pathfinding::Grid::s_infinityClear = std::numeric_limits<float>::infinity();

// FUNCTION: 0x00A455C0
bool Pathfinding::Grid::CanStep(unsigned fromRow, unsigned fromColumn, unsigned toRow, unsigned toColumn)
{
    return CellKind(fromRow, fromColumn) < 9 && CellKind(toRow, toColumn) < 8 &&
           CellHeightDifference(fromRow, fromColumn, toRow, toColumn) <= 0.5f;
}

#include "Pathfinding/FineSearch.h"
#include "EC/ITimer.h" // verified class header (tools/adopt.py)

void __cdecl _invalid_parameter_noinfo();

namespace Pathfinding
{
// Preserve the checked iterator and volatile increment emitted by the original.
template <class T> struct VectorAccess : std::vector<T>
{

    struct iterator : std::_Iterator_base
    {
        T *position;
        iterator() : position(0)
        {
        }
        iterator(T *p, const std::_Container_base *owner)
        {
            if (!(owner && ((const VectorAccess *)owner)->_Myfirst <= p && p <= ((const VectorAccess *)owner)->_Mylast))
                _invalid_parameter_noinfo();
            _Mycont = owner;
            position = p;
        }
        T &operator*() const
        {
            if (!_Mycont)
                _invalid_parameter_noinfo();
            if (!(position < ((const VectorAccess *)_Mycont)->_Mylast))
                _invalid_parameter_noinfo();
            return *position;
        }
        iterator &operator++()
        {
            if (!_Mycont)
                _invalid_parameter_noinfo();
            if (!(position < ((const VectorAccess *)_Mycont)->_Mylast))
                _invalid_parameter_noinfo();
            ++static_cast<T *volatile &>(position);
            return *this;
        }
        bool operator==(const iterator &other) const
        {
            if (!(_Mycont && _Mycont == other._Mycont))
                _invalid_parameter_noinfo();
            return position == other.position;
        }
        bool operator!=(const iterator &other) const
        {
            return !(*this == other);
        }
    };
    iterator begin()
    {
        return iterator(this->_Myfirst, (const std::_Container_base *)this);
    }
    iterator finish()
    {
        return iterator(this->_Mylast, (const std::_Container_base *)this);
    }
};

} // namespace Pathfinding

using namespace Pathfinding;

__forceinline unsigned clampCost(float cost)
{
    unsigned value = (unsigned)(cost * 2.0);
    if (value >= 4096)
        value = 4095;
    return value & 8191;
}

__forceinline unsigned pack(float g, float h)
{
    unsigned gq = clampCost(g);
    unsigned hq = clampCost(h);
    return ((hq | 0xfffe8000u) << 13) | (gq & 8191);
}

// From src/AI/0x00A45620_Pathfinding_SearchEnvironment_SearchEnvironment.cpp
// FUNCTION: 0x00A45620
inline Pathfinding::SearchEnvironment::~SearchEnvironment()
{
}

// From
// src/AI/0x00A45650_Pathfinding_MapSuperAbstractionSearchEnvironment_MapSuperAbstractionSearchEnviro.cpp
// FUNCTION: 0x00A45650
Pathfinding::MapSuperAbstractionSearchEnvironment::MapSuperAbstractionSearchEnvironment(MapAbstraction *abstraction,
                                                                                        Grid *grid)
{
    field_0x8 = abstraction;
    field_0xC = grid;
}

// From
// src/AI/0x00A45670_Pathfinding_MapSuperAbstractionSearchEnvironment_Cost.cpp
// FUNCTION: 0x00A45670
float Pathfinding::MapSuperAbstractionSearchEnvironment::Cost(unsigned a, unsigned b, unsigned c)
{
    int local_8, local_4, local_10, local_c;
    field_0x8->SuperEntranceCell(a >> 16, a & 0xffff, &local_8, &local_4);
    field_0x8->SuperEntranceCell(b >> 16, b & 0xffff, &local_10, &local_c);
    int dx = local_8 > local_10 ? local_8 - local_10 : local_10 - local_8;
    int dy = local_4 > local_c ? local_4 - local_c : local_c - local_4;
    float r;
    if (dx > dy)
    {
        r = (float)dy * 1.4142135381698608 + (float)(dx - dy);
    }
    else
    {
        r = (float)dx * 1.4142135381698608 + (float)(dy - dx);
    }
    if (b == c || r == 0.0f)
        return r;
    {
        {
            int n = field_0xC->CellCounter(local_c, local_10);
            if (n != 0)
            {
                int s = field_0x8->SuperBlockCells();
                r = (float)(s * 2) + r;
            }
            if (field_0xC != 0 &&
                (field_0xC->CellKind(local_c, local_10) >= 8 || field_0xC->CellKind(local_c, local_10) == 6 ||
                 field_0xC->CellRingCounter(local_c, local_10) != 0))
            {
                int s = field_0x8->SuperBlockCells();
                r = (float)(s * 2) + r;
            }
        }
    }
    return r;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool Pathfinding::MapSuperAbstractionSearchEnvironment::IsDoorCell(unsigned int)
{
    return 0;
}
