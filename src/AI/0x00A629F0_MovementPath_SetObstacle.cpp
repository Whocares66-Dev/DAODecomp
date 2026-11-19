#include <string.h>
#include <xmmintrin.h>

namespace Pathfinding {
class World {
public:
    void StampCreature(bool lift, void* position, float radius, unsigned char ghost, unsigned char soft, void* record);
};
}

__declspec(align(16)) struct AlignedVec4 {
    float x;
    float y;
    float z;
    float w;
};

struct MovementParameters {
    int unk0;
    float radius;
    char pad1[0x10 - 0x8];
    AlignedVec4 stampPosition;
    char pad2[0x30 - 0x20];
    int stampAreaId;
    char pad3[0x40 - 0x34];
    unsigned char stamped;
    float stampedRadius;
    void* stampRecord;
    unsigned char stampRecordSize;
    unsigned char ghost;
    unsigned char soft;
};

class MovementPath {
public:
    char pad0[0xc];
    Pathfinding::World* world;
    MovementParameters* parameters;
    void LiftObstacle();
    void SetObstacle(void* position, void* owner, unsigned char flagA, unsigned char flagB);
};

// FUNCTION: 0x00A629F0
void MovementPath::SetObstacle(void* position, void* owner, unsigned char flagA, unsigned char flagB)
{
    LiftObstacle();
    parameters->stampAreaId = (int)owner;
    *(__m128*)&parameters->stampPosition = *(__m128*)position;
    parameters->stampedRadius = parameters->radius;
    parameters->ghost = flagA;
    parameters->soft = flagB;
    if (world != 0 && parameters->stampRecord != 0) {
        memset(parameters->stampRecord, 0, parameters->stampRecordSize);
        parameters->stamped = 1;
        MovementParameters* p = parameters;
        world->StampCreature(false, &p->stampPosition, p->stampedRadius, p->ghost, p->soft, p->stampRecord);
    }
}
