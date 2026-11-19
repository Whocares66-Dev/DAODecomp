void __cdecl operator_delete(void* p);
void* __cdecl operator_new(unsigned int size);
void* __cdecl memset(void* dst, int value, unsigned int count);

namespace Pathfinding {
class World {
public:
    int GetStampRecordSize(int areaId, float radius);
};
}

struct MovementParameters {
    char pad0[4];
    float radius;
    char pad1[0x40 - 0x08];
    bool stamped;
    char pad2[0x48 - 0x41];
    void* stampRecord;
    unsigned char stampRecordSize;
};

class MovementPath {
public:
    char pad0[0xc];
    Pathfinding::World* world;
    MovementParameters* parameters;
    void SetRadius(float r, int areaId);
};

// FUNCTION: 0x00A62730
void MovementPath::SetRadius(float r, int areaId)
{
    parameters->radius = r;
    float t = parameters->radius;
    unsigned int size = world->GetStampRecordSize(areaId, (float)(t + 1.0));
    if ((int)size > (int)(unsigned int)parameters->stampRecordSize) {
        void* p = parameters->stampRecord;
        if (p != 0) {
            operator_delete(p);
            parameters->stampRecord = 0;
        }
        p = operator_new(size);
        parameters->stampRecord = p;
        parameters->stampRecordSize = (unsigned char)size;
        if (parameters->stamped) {
            MovementParameters* mp = parameters;
            memset(mp->stampRecord, 0xffff, (unsigned int)mp->stampRecordSize);
        }
    }
}
