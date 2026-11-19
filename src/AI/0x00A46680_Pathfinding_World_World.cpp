namespace EC {
class ITimer {
public:
    virtual ~ITimer() {}
};
}

namespace Pathfinding {

class AreaGridMap {
public:
    ~AreaGridMap();
};

class Pathfinder {
public:
    int pad[0x37];
    ~Pathfinder();
};

class World {
public:
    AreaGridMap* areaGrids;
    Pathfinder pathfinder;
    EC::ITimer* timer;
    ~World();
};

}

// FUNCTION: 0x00A46680
Pathfinding::World::~World()
{
    if (timer != 0) {
        delete timer;
        timer = 0;
    }
    if (areaGrids != 0) {
        delete areaGrids;
        areaGrids = 0;
    }
}
