#pragma once
#include <xmmintrin.h>
#include <string.h>
struct __declspec(align(16)) Vector4f {
    union { struct { float x, y, z, w; }; __m128 v; };
    Vector4f() : x(0), y(0), z(0) {}
    __forceinline Vector4f& operator=(const Vector4f& o) { v = o.v; return *this; }
};
class MovementParameters {
public:
    int moverId;
    union { float radius; float unk4; };
    float height;
    int unk0C;
    Vector4f stampPosition;
    char pad20[0x10];
    int stampAreaId;
    char pad34[0xc];
    unsigned char stamped;
    float stampedRadius;
    void* stampRecord;
    unsigned char stampRecordSize, ghost, soft;
    __forceinline float GetRadius() const { return radius; }
};
class Vector3 {
public:
    float x, y, z;
    void* CopyXYZ(void* src);
};
namespace std { template<class T> class vector { public: int pad0[4]; void resize(unsigned int count, T value); }; }
namespace Pathfinding {
typedef ::Vector3 Vector3;
struct Vector3List { int unk0; Vector3* first; Vector3* last; };
typedef Vector3List Waypoints;
struct IntVec { int* first; int* last; int size() const { return first == 0 ? 0 : last-first; } };
struct PathFollower { int unk0, unk4; float moverRadius; };
struct PathData { int pad0[2]; float unk8; };
class Path {
public:
    bool active, done; char pad0[2];
    std::vector<void*> firstLevelRoute;
    union { std::vector<void*> superRoute; struct { int padRoute; IntVec route; int padRouteEnd; }; };
    int unk24, unk28, unk2C, unk30, unk34;
    float tailLength;
    int unk3C, unk40, unk44, unk48;
    char pad4C[0x70-0x4c];
    union { Vector3List waypoints; struct { int padWaypoints; Vector3* first; Vector3* last; }; struct { int padWaypoints2; Vector3* waypointsFirst; Vector3* waypointsLast; }; };
    char pad7C[4];
    union { PathFollower* waypointExtra; PathData* data80; };
    int pad84;
    union { int nextIndex; int unk88; };
    unsigned char farGoal, wide;
    char pad8E[2];
    Path(); ~Path();
    void ClearWaypoints(); void* GetWaypoint(int); void AddWaypoint(const Vector3&);
    void RemoveWaypoints(int, int); void SetWaypointAndTruncate(void*, int);
    __forceinline void Reset() {
        tailLength = -1.0f; active = false; done = false; unk30 = 0; unk34 = 0; unk2C = 0; unk28 = 0; unk40 = 0; unk3C = 0; unk24 = 0; unk48 = 0;
        firstLevelRoute.resize(0, (void*)0); superRoute.resize(0, (void*)0);
    }
};
class ITimer { public: virtual void vf0(); virtual float Update(float); virtual void vf8(); virtual void vfC(); virtual float SinceUpdate(); };
class World {
public:
    char pad0[0xe0]; ITimer* timer;
    float GetCellSize(int); int Step(const ::Vector4f&, const ::Vector4f&, unsigned int, Path**, float);
    bool CanWalkStraight(void*, void*, int, int); int GetStampRecordSize(int, float);
    void StampCreature(bool, void*, float, unsigned char, unsigned char, void*);
    bool CircleClear(int, void*, float, int, int); bool CanWalkStraightInArea(int, void*, void*, int, int);
};
}
class MovementPath {
public:
    int HasPathSearch();
    static bool IsGoalFarFromCameraFocus(void* movementPath);
    void Free();
    int NextWaypoint();
    void SetNextWaypoint(int index);
    void ClearWaypoints();
    void* GetWaypoint(void* out, int index);
    
    int Step(float timeLimit);
    bool Direct(int a, int b);
    void SetRadius(float r, int areaId);
    void LiftObstacle();
    void SetFound(bool found, int unused);
    void SetFailed(bool value, int unused);
    void Reset();
    void Cancel();
    bool SetStart(int areaId, const Vector4f& pos, const Vector4f& facing);
    bool SetGoal(int areaId, const Vector4f* position, const Vector4f* direction);
    void SetObstacle(void* position, void* owner, unsigned char flagA, unsigned char flagB);
    bool IsFree(void* position, int areaId, int flagA, int flagB);
    static int RandomWaitMs();
    MovementPath(Pathfinding::World* w, MovementParameters* p);
    void AddWaypoint(const Pathfinding::Vector3& point);
    void HoldAtWaypoint();
    void FinishDirectPath();
    bool LookAheadApproach(void* start, void* target, float budget);
    bool IsLongPath(float param_1);
    void Clear();
    static __forceinline void ResetEnd(Vector4f& pos, Vector4f& dir, int& area) {
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        area = -1;
    }
    int inTheWayState;  // +0x0 own, 1 files; also: ? inTheWayState (own, 1 files), ? state (used, 1 files), ? vtable (used, 1 files)
    int inTheWayTimerMs;  // +0x4 own, 2 files; also: ? p1 (used, 1 files), ? unk4 (used, 1 files)
    bool startsAwayFromMover;  // +0x8 own, 2 files; also: ? ops (used, 1 files), ? p2 (used, 1 files)
    char pad_0009[0x3];  // +0x9 unproven
    Pathfinding::World* world;  // +0xC own, 9 files; also: void* world (own, 2 files), ? p3 (used, 1 files)
    MovementParameters* parameters;  // +0x10 decided (dev/member-type-decisions.tsv); also: MovementParams* parameters (used, 1 files), MovementSub* sub (used, 1 files), MovementPathParams* parameters (used, 1 files)
    Pathfinding::Path* path;  // +0x14 decided (dev/member-type-decisions.tsv); also: MovementPathPlan* primaryPath (used, 1 files), ? p5 (used, 1 files)
    int holdState;  // +0x18 own, 6 files; also: ? p6 (used, 1 files)
    int p7;  // +0x1C used, 1 files [type?] [thin]
    Vector4f heldWaypoint;  // +0x20 own, 2 files; also: Vec4 heldWaypoint (own, 1 files), Pathfinding::Vector4f heldWaypoint (own, 1 files), ? p8 (used, 1 files); overlapped by weaker: ? p9 +0x24, ? p10 +0x28, ? p11 +0x2C
    Vector4f goalPosition;  // +0x30 own, 4 files; also: AlignedVec4 goalPosition (own, 2 files), Math::Vector4f goalPosition (own, 2 files), ? p12 (used, 1 files); overlapped by weaker: int p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15 +0x3C, ? p13 +0x34, ? p14 +0x38
    Vector4f goalDirection;  // +0x40 own, 3 files; also: Math::Vector4f goalDirection (own, 1 files), ? p16 (used, 1 files); overlapped by weaker: ? p17 +0x44, ? p18 +0x48, ? p19 +0x4C
    int goalAreaId;  // +0x50 own, 4 files; also: ? p20 (used, 1 files)
    int p21;  // +0x54 used, 1 files [type?] [thin]
    int p22;  // +0x58 used, 1 files [type?] [thin]
    int p23;  // +0x5C used, 1 files [type?] [thin]
    Vector4f startPosition;  // +0x60 own, 4 files; also: Math::Vector4f startPosition (own, 2 files), AlignedVec4 startPosition (own, 1 files), ? p24 (used, 1 files); overlapped by weaker: ? p25 +0x64, ? p26 +0x68, ? p27 +0x6C
    Vector4f startFacing;  // +0x70 own, 3 files; also: Math::Vector4f startFacing (own, 1 files), ? p28 (used, 1 files); overlapped by weaker: int p16, p17, p18, p19, p20, p21, p22, p23, p24, p25, p26, p27, p28, p29, p30, p31 +0x7C, ? p29 +0x74, ? p30 +0x78
    int startAreaId;  // +0x80 own, 6 files; also: ? p32 (used, 1 files)
    int p33;  // +0x84 used, 1 files [type?] [thin]
    int p34;  // +0x88 used, 1 files [type?] [thin]
    int p35;  // +0x8C used, 1 files [type?] [thin]
    int p36;  // +0x90 used, 1 files [type?] [thin]; also: float stopRadius (structs.csv, 1 files)
    int targetId;  // +0x94 own, 1 files; also: ? p37 (used, 1 files)
    int unk98;  // +0x98 own, 1 files; also: ? p38 (used, 1 files)
    bool failed;  // +0x9C own, 2 files; also: int p32, p33, p34, p35, p36, p37, p38, p39 (used, 1 files)
    bool found;  // +0x9D own, 4 files
    char pad_009E[0x2];  // +0x9E to the end, unproven
};
