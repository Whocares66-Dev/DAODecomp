#include <windows.h>

void __cdecl operator_delete(void* p) throw();

namespace std {
template <class T>
struct vector {
    T* first;
    T* last;
    T* end;
    void _Tidy() throw();
};
}

namespace Pathfinding {
struct Vector3 {
    float x, y, z;
};

class Path {
public:
    char pad0[8];
    struct Route {
        unsigned int* first;
        unsigned int* last;
        unsigned int* end;
        ~Route() throw() {
            if (first != 0)
                operator_delete(first);
            first = 0;
            last = 0;
            end = 0;
        }
    };
    Route superRoute;       // +0x08
    char pad1[4];
    Route firstLevelRoute;  // +0x18
    char pad2[0x70 - 0x24];
    std::vector<void*> waypoints; // +0x70
    void Free();
    ~Path();
};
}

// FUNCTION: 0x00A484C0
Pathfinding::Path::~Path()
{
    Free();
    waypoints._Tidy();
}
