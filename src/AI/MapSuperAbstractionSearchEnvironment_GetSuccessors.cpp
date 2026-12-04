// The original translation unit of the object 0x00A45CD0..0x00A461A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define PATHFINDING_MAP_ABSTRACTION_SEARCH_ENVIRONMENT_IMPLEMENTATION
#include "Pathfinding/MapAbstraction.h"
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

#include "Pathfinding/MapAbstractionSearchEnvironment.h"
#include "Pathfinding/World.h"
#include "Location.h"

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
bool __cdecl PointInTriangle(void *p, void *a, void *b, void *c);

}

__declspec(align(16)) struct AlignedVec4Rec
{
    float x, y, z, w;
};

// From src/AI/0x00A45CD0_Pathfinding_MapAbstraction_HasSecondLevel.cpp
// FUNCTION: 0x00A45CD0
int Pathfinding::MapAbstraction::HasSecondLevel()
{
    int *first = ((int *)Storage(blocks).first);
    int size;
    if (first == 0)
    {
        size = 0;
    }
    else
    {
        size = (int)(((int *)Storage(blocks).last) - first);
    }
    return (size != blockRows * blockColumns) ? 1 : 0;
}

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
