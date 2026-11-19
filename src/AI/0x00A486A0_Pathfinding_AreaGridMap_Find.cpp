// Candidate for 0x00A486A0 Pathfinding::AreaGridMap::Find. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Core {
    void* __stdcall MapFindValue(int* key);
}

namespace Pathfinding {
    struct AreaGridMap {
        static int __stdcall Find(int key);
    };
}

// FUNCTION: 0x00A486A0
int __stdcall Pathfinding::AreaGridMap::Find(int key)
{
    int* p = (int*)Core::MapFindValue(&key);
    return *p;
}
