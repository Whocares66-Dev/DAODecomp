namespace Pathfinding {

struct AreaGridBounds {
    unsigned int v0;
    unsigned int v1;
    unsigned int v2;
    unsigned int v3;
};

class AreaGridMap {
public:
    bool AddAreaGrid(unsigned int areaId, unsigned int arg2, AreaGridBounds bounds, unsigned int arg7);
};

class World {
public:
    AreaGridMap* areaGrids;
    bool AddAreaGrid(unsigned int areaId, unsigned int arg2, AreaGridBounds bounds, unsigned int arg7);
};

// FUNCTION: 0x00A46630
bool World::AddAreaGrid(unsigned int areaId, unsigned int arg2, AreaGridBounds bounds, unsigned int arg7)
{
    return areaGrids->AddAreaGrid(areaId, arg2, bounds, arg7);
}

}
