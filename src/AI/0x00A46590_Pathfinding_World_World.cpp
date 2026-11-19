namespace EC {
class ITimer {
public:
    ITimer();
    char pad[0x20];
};
}

namespace Pathfinding {

class AreaGridMap {
public:
    AreaGridMap();
    char pad[0x14];
};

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
