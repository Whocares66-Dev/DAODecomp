// The original translation unit of the object 0x00A454D0..0x00A455A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AIPCH.h"
#include <limits>
#include "Pathfinding/World.h"
#include "Location.h"
#include "Pathfinding/MapSearchEnvironment.h"
#include <vector>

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

} // namespace Geometry

__declspec(align(16)) struct AlignedVec4Rec
{
    float x, y, z, w;
};

// From src/AI/0x00A454D0_Pathfinding_World_CreateInstance.cpp
// FUNCTION: 0x00A454D0
Pathfinding::World *Pathfinding::World::CreateInstance()
{
    if (!s_instance)
    {
        // Inlined derived/wrapper ctor keeps `esi` live across `World::World`
        // while letting `new` emit the exact compiler-generated `operator delete`
        // unwind funclet at 0x00ACBE50 (instead of an AllocationGuard dtor).
        struct Instance : World
        {
            __forceinline Instance()
            {
            }
        };
        s_instance = new Instance();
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

#pragma bss_seg(push, ".bss$inf1")
static float DAT_00c4c0b4 = std::numeric_limits<float>::infinity();
#pragma bss_seg(pop)

#pragma bss_seg(push, ".bss$inf2")
static double DAT_00c4c0b8 = std::numeric_limits<double>::infinity();
#pragma bss_seg(pop)

// FUNCTION: 0x00AD4880 `dynamic initializer for 'DAT_00c4c0b4''
// FUNCTION: 0x00AD4890 `dynamic initializer for 'DAT_00c4c0b8''
