#include "Pathfinding/PathFollower.h"
#include "Pathfinding/AreaGridMap.h"
#include "EC/ITimer.h"

namespace Pathfinding {

class Path { public: int pad0[0x80/4]; PathFollower* waypointExtra; };

class Grid {
public:
    char pad[0x20];
    int columns;
    int rows;
};

class Pathfinder {
public:
    __forceinline void BeginStep(EC::ITimer* clock, float limit) { timer = clock; timeLimit = limit; unkD4 = 0.0f; }
    Pathfinder();
    ~Pathfinder();
    int Step(void* start, void* goal, Path** path);
    char pad0[0xc4];
    float moverSize;
    int unkC8;
    EC::ITimer* timer;
    float timeLimit;
    float unkD4;
    AreaGridEntry* areaGrid;
};

class World {
public:
    World();
    ~World();
    int StepPath(void* start, void* goal, unsigned int params, Path** pathPtr, float timeLimit);
    AreaGridMap* areaGrids;
    Pathfinder pathfinder;
    EC::ITimer* timer;
};

}

// FUNCTION: 0x00A467A0
int Pathfinding::World::StepPath(void* start, void* goal, unsigned int params, Path** pathPtr, float timeLimit)
{
    Path** pp = pathPtr;
    int result = 8;
    Pathfinder* pf = &pathfinder;
    pathfinder.BeginStep(timer, timeLimit);
    pathfinder.moverSize = (*pp)->waypointExtra->moverRadius;
    AreaGridEntry* e = (AreaGridEntry*)areaGrids->Find(*(int*)((int)start + 0x20));
    if (e != 0) {
        pathfinder.areaGrid = e;
        Grid* g = (Grid*)e->unk0;
        if (g != 0 && 0 < g->columns && 0 < g->rows) {
            result = pf->Step(start, goal, pp);
        }
    }
    return result;
}
