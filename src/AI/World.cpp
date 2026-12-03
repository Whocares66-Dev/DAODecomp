// The original translation unit of the object 0x00A454D0..0x00A455A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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

#include "Pathfinding/MapSearchEnvironment.h"
#include <vector>

// From src/AI/0x00A454D0_Pathfinding_World_CreateInstance.cpp
// FUNCTION: 0x00A454D0
Pathfinding::World *Pathfinding::World::CreateInstance()
{
    World *p = s_instance;
    if (!p)
    {
        p = (World *)::operator new(sizeof(World));
        AllocationGuard<World> guard(p);
        if (p)
            p->World::World();
        else
            p = 0;
        guard.release();
        s_instance = p;
    }
    return s_instance;
}

// From src/AI/0x00A45540_Pathfinding_World_DestroyInstance.cpp
// FUNCTION: 0x00A45540
void Pathfinding::World::DestroyInstance()
{
    if (s_instance != 0)
    {
        delete s_instance;
        s_instance = 0;
    }
}

// From src/AI/0x00A46630_Pathfinding_World_AddAreaGrid.cpp

Pathfinding::World *Pathfinding::World::s_instance;

// From src/AI/0x00A45570_Pathfinding_MapSearchEnvironment_IsDoorCell.cpp
// FUNCTION: 0x00A45570
bool Pathfinding::MapSearchEnvironment::IsDoorCell(unsigned int node)
{
    char cVar1 = ((Grid *)field_0xC)->CellKind(node & 0xffff, node >> 0x10);
    return cVar1 == 7;
}
