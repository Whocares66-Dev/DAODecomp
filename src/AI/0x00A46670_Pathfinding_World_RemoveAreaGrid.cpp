namespace Pathfinding {
class AreaGridMap {
public:
    int RemoveAreaGrid(int);
};
}

namespace Pathfinding {
class World {
public:
    Pathfinding::AreaGridMap* p;
    int RemoveAreaGrid(int a0);
};
}
// FUNCTION: 0x00A46670
int Pathfinding::World::RemoveAreaGrid(int a0)
{
    return p->RemoveAreaGrid(a0);
}
