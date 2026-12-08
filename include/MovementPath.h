#pragma once
#include "Math/Vector4f.h"
#include "Pathfinding/Vector4f.h"
#include "Pathfinding/Path.h"
#include "Pathfinding/World.h"
#include "MovementParameters.h"
#include <xmmintrin.h>
#include <string.h>
using Math::Vector4f;
class MovementPath
{
  public:
    int HasPathSearch();
    static bool IsGoalFarFromCameraFocus(MovementPath *movementPath);
    void Free();
    ~MovementPath(); // 0x00A62880
    int NextWaypoint();
    void SetNextWaypoint(int index);
    void ClearWaypoints();
    Math::Vector4f *GetWaypoint(Math::Vector4f *out, int index);

    int Step(float timeLimit);
    bool Direct(int a, int b);
    void SetRadius(float r, int areaId);
    void LiftObstacle();
    void SetFound(bool found, int unused);
    void SetFailed(bool value, int unused);
    void Reset();
    void Cancel();
    bool SetStart(int areaId, const Vector4f &pos, const Vector4f &facing);
    bool SetGoal(int areaId, const Vector4f *position, const Vector4f *direction);
    void SetObstacle(const Vector4f *position, int areaId, unsigned char flagA, unsigned char flagB);
    bool IsFree(const Vector4f *position, int areaId, bool flagA, bool flagB);
    static int RandomWaitMs();
    MovementPath(Pathfinding::World *w, MovementParameters *p);
    void AddWaypoint(const Vector4f &point); // CCAreaPathing passes the Vector4f it gave SetStart
    void HoldAtWaypoint();
    void FinishDirectPath();
    bool LookAheadApproach(float *start, float *target, float budget);
    bool IsLongPath(float limit);
    void Clear();
    // One end of the route: a position, the facing there and the area (0x30 bytes, 16-aligned; the goal at +0x30,
    // the start at +0x60). Clear 0x00A62F30 and Reset 0x00A62890 clear both ends through Clear().
    struct End
    {
        Pathfinding::Vector4f position;  // +0x00
        Pathfinding::Vector4f direction; // +0x10
        int areaId;                      // +0x20

        End() : position(0.0f, 0.0f, 0.0f), direction(0.0f, 0.0f, 0.0f), areaId(-1)
        {
        }
        void Clear()
        {
            SetXYZ(position, 0.0f, 0.0f, 0.0f);
            SetXYZ(direction, 0.0f, 0.0f, 0.0f);
            areaId = -1;
        }
    };
    int inTheWayState;              // +0x0
    int inTheWayTimerMs;            // +0x4
    bool startsAwayFromMover;       // +0x8
    char pad_0009[0x3];             // +0x9 unproven
    Pathfinding::World *world;      // +0xC
    MovementParameters *parameters; // +0x10
    Pathfinding::Path *path;        // +0x14
    int holdState;                  // +0x18
    int p7;                         // +0x1C
    Vector4f heldWaypoint;          // +0x20
    End goal;                       // +0x30
    End start;                      // +0x60
    float stopRadius;               // +0x90, MoveUpdate 0x007A92E8
    int targetId;                   // +0x94
    int unk98;                      // +0x98
    bool failed;                    // +0x9C
    bool found;                     // +0x9D
    char pad_009E[0x2];             // +0x9E to the end, unproven
};
