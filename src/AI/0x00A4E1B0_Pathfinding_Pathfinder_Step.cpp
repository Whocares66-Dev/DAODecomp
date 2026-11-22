#include "Pathfinding/Path.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

namespace Pathfinding {

struct PathSearch {
    unsigned char valid;
    unsigned char flag1;
    char pad2[0x16];
    unsigned int* first;
    unsigned int* last;
    int pad20;
    int unk24;
    int pad28[7];
    int unk44;

    __forceinline unsigned int routeCount() const {
        return first ? last - first : 0;
    }
};

class Pathfinder {
public:
    int Step(float* start, float* goal, Path** holder);
    bool IsSmoothingDone(PathSearch*, Path**);
    bool CanWalkStraight(const float*, const float*, char, char);
    int Setup(float*, float*, PathSearch*);
    int ReplanLongRoute(float*, PathSearch*);
    bool NeedsSmoothing(PathSearch*, Path**);
    int CanCornerPass(PathSearch*, Path**);
    int SmoothWindow(PathSearch*, Path**);
    int ShouldCollapseTail(PathSearch*, Path**);
    int CornerPass(PathSearch*, Path**);
    bool TailCollapsible(PathSearch*, Path**);
    int CollapseTail(PathSearch*, Path**);
    int RunLeg(PathSearch*, Path*);
};

}

// FUNCTION: 0x00A4E1B0
int Pathfinding::Pathfinder::Step(float* start, float* goal, Path** holder)
{
    PathSearch* search = reinterpret_cast<PathSearch*>(*holder);
    int flag;
    volatile int& smoothingAllowed = flag;
    smoothingAllowed = ((*holder)->farGoal == 0);
    ++search->unk24;

    int nextIndex = (*holder)->nextIndex;
    if (search->unk44 > nextIndex)
        nextIndex = search->unk44;
    search->unk44 = nextIndex;

    if (IsSmoothingDone(search, holder))
        return 1;

    if (!search->valid) {
        if (CanWalkStraight(start, goal, 0, 0)) {
            (*holder)->ClearWaypoints();
            Vector3 point;
            point.x = start[0];
            point.y = start[1];
            point.z = start[2];
            (*holder)->AddWaypoint(point);
            point.x = goal[0];
            point.y = goal[1];
            point.z = goal[2];
            (*holder)->AddWaypoint(point);
            return 1;
        }
        if (!search->valid) {
            search->unk44 = 0;
            int result = Setup(start, goal, reinterpret_cast<PathSearch*>(*holder));
            if (result != 7)
                return result;
        }
    }

    int count = search->unk24;
    if (count == 10 && search->routeCount() > 25)
        return ReplanLongRoute(goal, search);

    if (!NeedsSmoothing(search, holder))
        return RunLeg(search, *static_cast<Path* volatile*>(holder));
    if (!static_cast<unsigned char>(CanCornerPass(search, holder)) && (const int&)smoothingAllowed != 0)
        return SmoothWindow(search, holder);

    if (count % 2 != 0 || search->flag1) {
        _ReadWriteBarrier();
        if ((const unsigned int&)smoothingAllowed != 0u) {
            if (!static_cast<unsigned char>(ShouldCollapseTail(search, holder)))
                return CornerPass(search, holder);
            if (TailCollapsible(search, holder))
                return CollapseTail(search, holder);
        }
    }

    if (!search->flag1)
        return RunLeg(search, *holder);
    return 3;
}
