#include "Pathfinding/AreaGridMap.h"  // verified class header (tools/adopt.py)
#include "EC/ITimer.h"  // verified class header (tools/adopt.py)
namespace EC {

}

namespace Pathfinding {



class Pathfinder {
public:
    Pathfinder();
    ~Pathfinder();
    char pad[0xDC];
};

class World {
public:
    World();
    ~World();
    AreaGridMap* areaGrids;
    Pathfinder pathfinder;
    EC::ITimer* timer;
};

}

// FUNCTION: 0x00A46590
Pathfinding::World::World()
{
    areaGrids = new AreaGridMap();
    timer = new EC::ITimer();
}
