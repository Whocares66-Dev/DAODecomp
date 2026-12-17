#pragma once
#include "Math/Vector4f.h"
#include "Pathfinding/PathEnd.h"
#include "Pathfinding/Path.h"
#include "Pathfinding/World.h"
#include "MovementParameters.h"
#include <xmmintrin.h>
#include <string.h>
using Math::Vector4f;
class MovementPath
{
  public:
    bool HasPathSearch();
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
    bool SetStart(int areaId, const Vector4f &pos, const __m128 &facing);
    bool SetGoal(int areaId, const Vector4f *position, const __m128 *direction);
    void SetObstacle(const Vector4f *position, int areaId, unsigned char flagA, unsigned char flagB);
    bool IsFree(const Vector4f *position, int areaId, bool flagA, bool flagB);
    static int RandomWaitMs();
    MovementPath(Pathfinding::World *w, MovementParameters *p);
    void AddWaypoint(const Vector4f &point); // CCAreaPathing passes the Vector4f it gave SetStart
    void HoldAtWaypoint();
    void FinishDirectPath();
    bool LookAheadApproach(const Math::Vector4f &start, const Math::Vector4f &target, float budget);
    bool IsLongPath(float limit);
    void Clear();
    int inTheWayState;                  // +0x0
    int inTheWayTimerMs;                // +0x4
    bool startsAwayFromMover;           // +0x8
    Pathfinding::World *world;          // +0xC
    MovementParameters *parameters;     // +0x10
    Pathfinding::Path *path;            // +0x14
    int holdState;                      // +0x18
    Pathfinding::Vector4f heldWaypoint; // +0x20
    Pathfinding::PathEnd goal;          // +0x30
    Pathfinding::PathEnd start;         // +0x60
    float stopRadius;                   // +0x90, MoveUpdate 0x007A92E8
    int targetId;                       // +0x94
    int unk98;                          // +0x98
    bool failed;                        // +0x9C
    bool found;                         // +0x9D
};
