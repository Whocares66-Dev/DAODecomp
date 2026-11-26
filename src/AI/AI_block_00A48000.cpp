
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

namespace Pathfinding {
bool __stdcall FindSubsetShift(unsigned int count, int rows, int columns, int* outShift);
}

namespace Pathfinding {

struct PathSearch {
    int pad0[12];
    int unk30;
    int pad1[2];
    int unk3C;
    int pad2[1];
    int unk44;
};

class Pathfinder {
public:
    int ShouldCollapseTail(void* pathSearch, void* pathSearchHolder);
};

}

// From src/AI/0x00A48570_Pathfinding_AreaGridEntry_AreaGridEntry.cpp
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

// From src/AI/0x00A48FB0_Pathfinding_FindSubsetShift.cpp
// FUNCTION: 0x00A48FB0
bool __stdcall Pathfinding::FindSubsetShift(unsigned int count, int rows, int columns, int* outShift)
{
    if (rows != -1 && columns != -1) {
        int product = rows * columns;
        int shift = 0;
        while (true) {
            if (product == (int)count) {
                *outShift = shift;
                return true;
            }
            if (product == 0)
                break;
            shift++;
            product = ((unsigned int)rows >> shift) * ((unsigned int)columns >> shift);
        }
        return false;
    }
    return false;
}

// From src/AI/0x00A4BA70_Pathfinding_Pathfinder_ShouldCollapseTail.cpp
// FUNCTION: 0x00A4BA70
int Pathfinding::Pathfinder::ShouldCollapseTail(void* pathSearch, void* pathSearchHolder) {
    Pathfinding::PathSearch* s = (Pathfinding::PathSearch*)pathSearch;
    int d = s->unk3C - s->unk44;
    if (d > 5 || s->unk3C == s->unk30) {
        return true;
    }
    return false;
}
