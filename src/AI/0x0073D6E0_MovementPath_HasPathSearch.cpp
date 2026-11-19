namespace Pathfinding {
struct IntVec {
    int* first;
    int* last;
    int size() const { return first == 0 ? 0 : last - first; }
};
class Path {
public:
    bool active;
    char pad0[0x18 - 1];
    IntVec route;
};
}

class MovementPath {
public:
    char pad0[0x14];
    Pathfinding::Path* path;
    int HasPathSearch();
};

// FUNCTION: 0x0073D6E0
int MovementPath::HasPathSearch()
{
    Pathfinding::Path* p = path;
    if (p != 0 && (p->active || p->route.size() != 0)) {
        return 1;
    }
    return 0;
}
