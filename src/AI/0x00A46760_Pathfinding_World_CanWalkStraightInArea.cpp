#include "Pathfinding/AreaGridMap.h"  // verified class header (tools/adopt.py)
namespace Pathfinding {



class Pathfinder {
public:
    int pad0[0x36];
    void* areaGrid;
    bool CanWalkStraight(void* from, void* to, char flagA, char ignoreCounter);
};

class World {
public:
    AreaGridMap* areaGrids;
    Pathfinder pathfinder;
    bool CanWalkStraightInArea(int areaId, void* from, void* to, int flagA, int flagB);
};

}

// FUNCTION: 0x00A46760
bool Pathfinding::World::CanWalkStraightInArea(int areaId, void* from, void* to, int flagA, int flagB)
{
    void* grid = (void*)areaGrids->Find(areaId);
    if (grid != 0) {
        pathfinder.areaGrid = grid;
        return pathfinder.CanWalkStraight(from, to, (char)flagA, (char)flagB);
    }
    return false;
}
