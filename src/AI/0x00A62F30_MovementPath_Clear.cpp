namespace std {
template<class T> class vector {
public:
    int pad0[4];
    void resize(unsigned int count, T value);
};
}

namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

namespace Pathfinding {
class Path {
public:
    bool active;
    bool done;
    char pad0[2];
    std::vector<void*> firstLevelRoute;
    std::vector<void*> superRoute;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    float tailLength;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    char pad1[0x88 - 0x4C];
    int nextIndex;
    void ClearWaypoints();
    __forceinline void Reset() {
        tailLength = -1.0f;
        active = false;
        done = false;
        unk30 = 0;
        unk34 = 0;
        unk2C = 0;
        unk28 = 0;
        unk40 = 0;
        unk3C = 0;
        unk24 = 0;
        unk48 = 0;
        firstLevelRoute.resize(0, (void*)0);
        superRoute.resize(0, (void*)0);
    }
};
}

class MovementPath {
public:
    char pad0[0x14];
    Pathfinding::Path* path;
    char pad1[0x30 - 0x18];
    Math::Vector4f goalPosition;
    Math::Vector4f goalDirection;
    int goalAreaId;
    char pad2[0x60 - 0x54];
    Math::Vector4f startPosition;
    Math::Vector4f startFacing;
    int startAreaId;
    char pad3[0x9d - 0x84];
    bool found;
    void SetFound(bool found, int unused);
    void ClearWaypoints();
    void Clear();
    void SetNextWaypoint(int index) {
        if (path != 0) {
            path->nextIndex = index;
        }
    }
    static __forceinline void ResetEnd(Math::Vector4f& pos, Math::Vector4f& dir, int& area) {
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        area = -1;
    }
};

// callee body (address 0x00A62810, not this function): keeps ecx across the call
__declspec(noinline) void MovementPath::SetFound(bool found, int unused) {
    this->found = found;
}

// FUNCTION: 0x00A62F30
void MovementPath::Clear()
{
    ResetEnd(goalPosition, goalDirection, goalAreaId);
    ResetEnd(startPosition, startFacing, startAreaId);
    SetFound(false, 0);
    ClearWaypoints();
    if (path != 0) {
        ((Pathfinding::Path* volatile&)path)->nextIndex = 0;
        path->Reset();
    }
}
