#include "Pathfinding/AreaGridMap.h"  // verified class header (tools/adopt.py)
namespace Pathfinding {



class Pathfinder {
public:
    int pad0[0x36];
    void* areaGrid;
    bool CanWalkStraight(const float* from, const float* to, char flagA, char ignoreCounter);
};

class World {
public:
    AreaGridMap* areaGrids;
    Pathfinder pathfinder;
    bool CanWalkStraight(void* location, void* goal, int flagA, int flagB);
};

}

// FUNCTION: 0x00A46710
bool Pathfinding::World::CanWalkStraight(void* location, void* goal, int flagA, int flagB)
{
    bool result = false;
    void* grid = (void*)areaGrids->Find(*(int*)((char*)location + 0x20));
    if (grid != 0) {
        pathfinder.areaGrid = grid;
        if (pathfinder.CanWalkStraight((const float*)location, (const float*)goal, (char)flagA, (char)flagB)) {
            result = true;
        }
    }
    return result;
}
