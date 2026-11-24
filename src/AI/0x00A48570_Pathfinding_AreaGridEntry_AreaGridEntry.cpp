// Candidate for 0x00A48570 Pathfinding::AreaGridEntry::~AreaGridEntry.

namespace ECMemory {
}

namespace Pathfinding {
class Grid {
public:
    ~Grid();
};

class AreaGridEntry {
public:
    Grid* grid;
    int areaId;
    ~AreaGridEntry();
};
}

// FUNCTION: 0x00A48570
Pathfinding::AreaGridEntry::~AreaGridEntry()
{
    Pathfinding::Grid* g = grid;
    if (g != 0) {
        g->~Grid();
        ::operator delete(g);
        grid = 0;
    }
}
