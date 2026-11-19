namespace Pathfinding {
class World {
public:
    void StampCreature(bool lift, void* position, float radius, bool ghost, bool soft, void* record);
};
}

struct StampVec4 {
    float x;
    float y;
    float z;
    float w;
};

struct MovementParameters {
    char pad0[0x10];
    StampVec4 stampPosition;
    char pad1[0x40 - 0x20];
    bool stamped;
    float stampedRadius;
    void* stampRecord;
    bool unk4C;
    bool ghost;
    bool soft;
};

class MovementPath {
public:
    char pad0[0xc];
    Pathfinding::World* world;
    MovementParameters* parameters;
    void LiftObstacle();
};

// FUNCTION: 0x00A627D0
void MovementPath::LiftObstacle()
{
    if (world != 0) {
        MovementParameters* p = parameters;
        if (p->stamped && p->stampRecord != 0) {
            p->stamped = false;
            p = parameters;
            world->StampCreature(true, &p->stampPosition, p->stampedRadius, p->ghost, p->soft, p->stampRecord);
        }
    }
}
