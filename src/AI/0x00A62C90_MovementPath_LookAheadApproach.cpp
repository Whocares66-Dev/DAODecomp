namespace Pathfinding {
struct Vector3 {
    float x, y, z;
};

__declspec(align(16)) struct AlignedVec3 {
    float x, y, z, w;
};

struct Vector3List {
    int unk0;
    Vector3* first;
    Vector3* last;
};

class Path {
public:
    char pad0[0x70];
    Vector3List waypoints;
    void SetWaypointAndTruncate(void* value, int index);
};

class ITimer {
public:
    virtual void vf0();
    virtual float Update(float dt);
    virtual void vf8();
    virtual void vfC();
    virtual float SinceUpdate();
};

class World {
public:
    char pad0[0xe0];
    ITimer* timer;
    bool CanWalkStraightInArea(int areaId, void* from, void* to, int flagA, int flagB);
};
}

class MovementPath {
public:
    char pad0[0xc];
    Pathfinding::World* world;
    char pad1[0x14 - 0x10];
    Pathfinding::Path* path;
    int holdState;
    char pad2[0x80 - 0x1c];
    int startAreaId;
    int NextWaypoint();
    void* GetWaypoint(void* out, int index);
    bool LookAheadApproach(void* start, void* target, float budget);
};

// FUNCTION: 0x00A62C90
bool MovementPath::LookAheadApproach(void* start, void* target, float budget)
{
    if (holdState != 2) {
        Pathfinding::ITimer* timer = world->timer;
        timer->Update(0.0f);
        int index = NextWaypoint();
        Pathfinding::Vector3List* wl = &path->waypoints;
        Pathfinding::Vector3* first = wl->first;
        int stopIdx = -1;
        int count = first == 0 ? 0 : (int)(wl->last - first);
        int i = count - 1;
        if (i >= index) {
            Pathfinding::AlignedVec3 wp;
            do {
                GetWaypoint(&wp, i);
                bool ok = world->CanWalkStraightInArea(startAreaId, &wp, target, 1, 1);
                if (!ok) {
                    break;
                }
                stopIdx = i;
                if (timer->SinceUpdate() >= budget) {
                    break;
                }
                i = i - 1;
            } while (i >= index);

            if (stopIdx >= 0) {
                if (stopIdx == index && world->CanWalkStraightInArea(startAreaId, start, target, 1, 1)) {
                    Pathfinding::Vector3* t = (Pathfinding::Vector3*)target;
                    wp.x = t->x;
                    wp.y = t->y;
                    wp.z = t->z;
                    path->SetWaypointAndTruncate(&wp, index);
                    return true;
                }
                Pathfinding::Vector3* t = (Pathfinding::Vector3*)target;
                wp.x = t->x;
                wp.y = t->y;
                wp.z = t->z;
                path->SetWaypointAndTruncate(&wp, stopIdx + 1);
                return true;
            }
        }
    }
    return false;
}
