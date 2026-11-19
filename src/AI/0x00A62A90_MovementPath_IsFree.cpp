namespace Pathfinding {
class World {
public:
    bool CircleClear(int areaId, void* position, float radius, int flagA, int flagB);
};
}

class MovementParameters {
public:
    int unk0;
    float radius;
};

class MovementPath {
public:
    char pad0[0xc];
    Pathfinding::World* world;
    MovementParameters* parameters;
    bool IsFree(void* position, int areaId, int flagA, int flagB);
};

__forceinline float GetR(MovementParameters* p) { __declspec(align(16)) float r = p->radius; return r; }
__forceinline float Half(float v) { return v * 0.5; }

// FUNCTION: 0x00A62A90
bool MovementPath::IsFree(void* position, int areaId, int flagA, int flagB)
{
    bool result = true;
    if (world != 0) {
        float tmp = GetR(parameters);
        result = world->CircleClear(areaId, position, Half(tmp), flagA, flagB);
    }
    return result;
}
