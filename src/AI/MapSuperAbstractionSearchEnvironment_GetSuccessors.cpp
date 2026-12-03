// The original translation unit of the object 0x00A45D10..0x00A461A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define PATHFINDING_MAP_ABSTRACTION_SEARCH_ENVIRONMENT_IMPLEMENTATION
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
    void Push(const unsigned int &val)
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

namespace Geometry
{
struct Vec4f
{
    float x, y, z, w;
};

int PointWithinRadius2D(const Vec4f *a, const Vec4f *b, float r);

bool __cdecl PointInTriangle(void *p, void *a, void *b, void *c);

} // namespace Geometry

__declspec(align(16)) struct AlignedVec4Rec
{
    float x, y, z, w;
};

// From
// src/AI/0x00A45E40_Pathfinding_MapAbstractionSearchEnvironment_MapAbstractionSearchEnvironment.cpp
// FUNCTION: 0x00A45E40
Pathfinding::MapAbstractionSearchEnvironment::MapAbstractionSearchEnvironment(void *abstraction, void *grid)
    : abstraction(static_cast<MapAbstraction *>(abstraction)), grid(static_cast<Grid *>(grid))
{
}

// The original destructor omits the derived vptr store.
// Apply novtable after compiling the constructor, which initializes that vptr.

namespace Pathfinding
{
class __declspec(novtable) MapAbstractionSearchEnvironment;

}

// From
// src/AI/0x00A45EA0_Pathfinding_MapAbstractionSearchEnvironment_MapAbstractionSearchEnvironment.cpp
// FUNCTION: 0x00A45EA0
Pathfinding::MapAbstractionSearchEnvironment::~MapAbstractionSearchEnvironment()
{
}

// From
// src/AI/0x00A45F20_Pathfinding_MapAbstractionSearchEnvironment_GetSuccessors.cpp
// FUNCTION: 0x00A45F20
void Pathfinding::MapAbstractionSearchEnvironment::GetSuccessors(unsigned int node, void *outNodes)
{
    std::vector<unsigned int> *out = static_cast<std::vector<unsigned int> *>(outNodes);
    std::vector<std::pair<unsigned short, unsigned short> > cand;
    MapAbstraction *abstraction = this->abstraction;
    abstraction->Neighbours(node >> 16, node & 0xffff, &cand);
    for (unsigned int i = 0; i < cand.size(); ++i)
    {
        if (!((RouteVectorAccess &)routeMask).Empty() && !this->abstraction->IsRoot())
        {
            int pe = this->abstraction->ParentEntrance(cand[i].first, cand[i].second);
            int pb = this->abstraction->ParentBlock(cand[i].first);
            if (((RouteVectorAccess &)routeMask).At(pb) & (1u << pe))
            {
                node = (cand[i].first << 16) | cand[i].second;
                ((RouteVectorAccess *)out)->Push(node);
            }
        }
        else
        {
            node = (cand[i].first << 16) | cand[i].second;
            ((RouteVectorAccess *)out)->Push(node);
        }
    }
}
