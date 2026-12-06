// The original translation unit of the object 0x00A454D0..0x00A455A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AIPCH.h"
#include <limits>
#include "Pathfinding/World.h"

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

Pathfinding::World *Pathfinding::World::s_instance;

float DAT_00c4c0b4 = std::numeric_limits<float>::infinity();
double DAT_00c4c0b8 = std::numeric_limits<double>::infinity();

// FUNCTION: 0x00AD4880 `dynamic initializer for 'DAT_00c4c0b4''
// FUNCTION: 0x00AD4890 `dynamic initializer for 'DAT_00c4c0b8''
