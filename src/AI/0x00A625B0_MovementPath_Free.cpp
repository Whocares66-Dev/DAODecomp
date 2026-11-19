namespace Pathfinding {
class Path {
public:
    ~Path();
};
}

namespace ECMemory {
void __cdecl operator_delete(void *p);
}

class MovementPath {
public:
    char pad0[0x14];
    Pathfinding::Path* path;
    void Free();
};

// FUNCTION: 0x00A625B0
void MovementPath::Free()
{
    Pathfinding::Path* p = path;
    if (p != 0) {
        p->~Path();
        ECMemory::operator_delete(p);
        path = 0;
    }
}
