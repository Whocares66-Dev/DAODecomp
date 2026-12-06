#include "PCH/AIPCH.h"
#include "MovementPath.h"

namespace GameModes
{
float __cdecl DistanceToFocus2D(void *position);
}

__declspec(align(16)) struct AlignedVec4
{
    float x;
    float y;
    float z;
    float w;
};

namespace ECMemory
{
}

void *__cdecl memset(void *dst, int value, unsigned int count);

static inline void ClearLocation(Vector4f &pos, Vector4f &dir, int &area)
{
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    area = -1;
}

__forceinline float GetR(MovementParameters *p)
{
    __declspec(align(16)) float r = p->radius;
    return r;
}

__forceinline float Half(float v)
{
    return v * 0.5;
}

namespace Pathfinding
{
__declspec(align(16)) struct AlignedVec3
{
    float x, y, z, w;
};
} // namespace Pathfinding

__declspec(align(16)) struct WaypointSlot
{
    Vector3 v;
    float w;
};

// From src/AI/0x0073D6E0_MovementPath_HasPathSearch.cpp
// FUNCTION: 0x0073D6E0
int MovementPath::HasPathSearch()
{
    Pathfinding::Path *p = path;
    if (p != 0 && (p->hasValidSearch || p->superRoute.size() != 0))
    {
        return 1;
    }
    return 0;
}

// From src/AI/0x007C4B80_MovementPath_IsGoalFarFromCameraFocus.cpp
// FUNCTION: 0x007C4B80
bool MovementPath::IsGoalFarFromCameraFocus(void *movementPath)
{
    MovementPath *p = (MovementPath *)movementPath;
    if (p->parameters->modelLodLevel > 2)
    {
        AlignedVec4 pos;
        pos.x = p->goalPosition.x;
        pos.y = p->goalPosition.y;
        pos.z = p->goalPosition.z;
        float d = GameModes::DistanceToFocus2D(&pos);
        if (d > 29.0)
        {
            return true;
        }
    }
    return false;
}

// From src/AI/0x00A62590_MovementParameters_MovementParameters.cpp
// FUNCTION: 0x00A62590
MovementParameters::~MovementParameters()
{
    if (stampRecord != 0)
    {
        ::operator delete(stampRecord);
        stampRecord = 0;
    }
}

// From src/AI/0x00A625B0_MovementPath_Free.cpp
// FUNCTION: 0x00A625B0
void MovementPath::Free()
{
    Pathfinding::Path *p = path;
    if (p != 0)
    {
        p->~Path();
        ::operator delete(p);
        path = 0;
    }
}

// From src/AI/0x00A625E0_MovementPath_NextWaypoint.cpp
// FUNCTION: 0x00A625E0
int MovementPath::NextWaypoint()
{
    int result = 0;
    if (path != 0)
    {
        result = path->nextIndex;
    }
    return result;
}

// From src/AI/0x00A625F0_MovementPath_SetNextWaypoint.cpp
// FUNCTION: 0x00A625F0
void MovementPath::SetNextWaypoint(int index)
{
    if (path != 0)
    {
        path->nextIndex = index;
    }
}

// From src/AI/0x00A62610_MovementPath_ClearWaypoints.cpp
// FUNCTION: 0x00A62610
void MovementPath::ClearWaypoints()
{
    if (path != 0)
    {
        path->ClearWaypoints();
    }
}

// From src/AI/0x00A62620_MovementPath_GetWaypoint.cpp
// FUNCTION: 0x00A62620
void *MovementPath::GetWaypoint(void *out, int index)
{
    void *src = path->GetWaypoint(index);
    ((Vector3 *)out)->CopyXYZ(src);
    return out;
}

// From src/AI/0x00A62640_MovementPath_Step.cpp
// FUNCTION: 0x00A62640
int MovementPath::Step(float timeLimit)
{
    int result = 5;
    Pathfinding::Path *local = path;
    if (world != 0)
    {
        local->farGoal = IsGoalFarFromCameraFocus(this);
        local->waypointExtra->moverRadius = parameters->radius;
        if (parameters->GetRadius() > world->GetCellSize(startAreaId))
        {
            local->wide = true;
        }
        unsigned int mover = parameters->moverId;
        result = world->Step(&startPosition, &goalPosition, mover, (void **)&local, timeLimit);
    }
    return result;
}

// From src/AI/0x00A626F0_MovementPath_Direct.cpp
// FUNCTION: 0x00A626F0
bool MovementPath::Direct(int a, int b)
{
    bool result = false;
    if (world != 0)
    {
        path->waypointExtra->moverRadius = parameters->radius;
        result = world->CanWalkStraight(&startPosition, &goalPosition, a, b);
    }
    return result;
}

// From src/AI/0x00A62730_MovementPath_SetRadius.cpp
// FUNCTION: 0x00A62730
void MovementPath::SetRadius(float r, int areaId)
{
    parameters->radius = r;
    float t = parameters->radius;
    unsigned int size = world->GetStampRecordSize(areaId, (float)(t + 1.0));
    if ((int)size > (int)(unsigned int)parameters->stampRecordSize)
    {
        void *p = parameters->stampRecord;
        if (p != 0)
        {
            ::operator delete(p);
            parameters->stampRecord = 0;
        }
        p = ::operator new(size);
        parameters->stampRecord = p;
        parameters->stampRecordSize = (unsigned char)size;
        if (parameters->stamped)
        {
            MovementParameters *mp = parameters;
            memset(mp->stampRecord, 0xffff, (unsigned int)mp->stampRecordSize);
        }
    }
}

// From src/AI/0x00A627D0_MovementPath_LiftObstacle.cpp
// FUNCTION: 0x00A627D0
void MovementPath::LiftObstacle()
{
    if (world != 0)
    {
        MovementParameters *p = parameters;
        if (p->stamped && p->stampRecord != 0)
        {
            p->stamped = false;
            p = parameters;
            world->StampCreature(true, &p->stampPosition, p->stampedRadius, p->ghost, p->soft, p->stampRecord);
        }
    }
}

// From src/AI/0x00A62810_MovementPath_SetFound.cpp
// FUNCTION: 0x00A62810
void MovementPath::SetFound(bool found, int unused)
{
    this->found = found;
}

// From src/AI/0x00A62820_MovementPath_SetFailed.cpp
// FUNCTION: 0x00A62820
void MovementPath::SetFailed(bool value, int unused)
{
    failed = value;
}

// From src/AI/0x00A62830_MovementParameters_MovementParameters.cpp
// FUNCTION: 0x00A62830
MovementParameters::MovementParameters()
    : moverId(-1), radius(0.0f), height(0.5f), modelLodLevel(-1), stampAreaId(-1), stampedRadius(0.0f)
{
    stamped = false;
    stampRecord = 0;
    stampRecordSize = 0;
    ghost = false;
    soft = false;
}

// FUNCTION: 0x00A62880
MovementPath::~MovementPath()
{
    Free();
}

// From src/AI/0x00A62890_MovementPath_Reset.cpp
// FUNCTION: 0x00A62890
void MovementPath::Reset()
{
    inTheWayState = 0;
    inTheWayTimerMs = 0;
    startsAwayFromMover = false;
    found = false;
    targetId = 0;
    if (path != 0)
    {
        delete path;
        path = 0;
    }
    path = new Pathfinding::Path();
    ClearLocation(goalPosition, goalDirection, goalAreaId);
    ClearLocation(startPosition, startFacing, startAreaId);
}

// From src/AI/0x00A62960_MovementPath_Cancel.cpp
// FUNCTION: 0x00A62960
void MovementPath::Cancel()
{
    if (holdState == 2 && path->hasValidSearch)
    {
        path->RemoveWaypoints(0, 2);
        SetNextWaypoint(0);
        holdState = 0;
    }
}

// From src/AI/0x00A62990_MovementPath_SetStart.cpp
// FUNCTION: 0x00A62990
bool MovementPath::SetStart(int areaId, const Vector4f &pos, const Vector4f &facing)
{
    startPosition = pos;
    startFacing = facing;
    startAreaId = areaId;
    return true;
}

// From src/AI/0x00A629C0_MovementPath_SetGoal.cpp
// FUNCTION: 0x00A629C0
bool MovementPath::SetGoal(int areaId, const Vector4f *position, const Vector4f *direction)
{
    goalPosition = *position;
    goalDirection = *direction;
    goalAreaId = areaId;
    return true;
}

// From src/AI/0x00A629F0_MovementPath_SetObstacle.cpp
// FUNCTION: 0x00A629F0
void MovementPath::SetObstacle(void *position, void *owner, unsigned char flagA, unsigned char flagB)
{
    LiftObstacle();
    parameters->stampAreaId = (int)owner;
    *(__m128 *)&parameters->stampPosition = *(__m128 *)position;
    parameters->stampedRadius = parameters->radius;
    parameters->ghost = flagA;
    parameters->soft = flagB;
    if (world != 0 && parameters->stampRecord != 0)
    {
        memset(parameters->stampRecord, 0, parameters->stampRecordSize);
        parameters->stamped = 1;
        MovementParameters *p = parameters;
        world->StampCreature(false, &p->stampPosition, p->stampedRadius, p->ghost, p->soft, p->stampRecord);
    }
}

// From src/AI/0x00A62A90_MovementPath_IsFree.cpp
// FUNCTION: 0x00A62A90
bool MovementPath::IsFree(void *position, int areaId, bool flagA, bool flagB)
{
    bool result = true;
    if (world != 0)
    {
        float tmp = GetR(parameters);
        result = world->CircleClear(areaId, position, Half(tmp), flagA, flagB);
    }
    return result;
}

// From src/AI/0x00A62AE0_MovementPath_RandomWaitMs.cpp
// FUNCTION: 0x00A62AE0
int MovementPath::RandomWaitMs()
{
    static unsigned int s_seed = 0;
    static int s_randomWaitMinMs = 200;
    static int s_randomWaitMaxMs = 400;
    s_seed = s_seed * 0x343fd + 0x269ec3;
    return (int)(((s_seed >> 0x10) & 0x7fff) % (unsigned int)(s_randomWaitMaxMs - s_randomWaitMinMs)) +
           s_randomWaitMinMs;
}

// From src/AI/0x00A62B20_MovementPath_MovementPath.cpp
// FUNCTION: 0x00A62B20
MovementPath::MovementPath(Pathfinding::World *w, MovementParameters *p)
    : world(w), parameters(p), path(0), holdState(0), heldWaypoint(0.0f, 0.0f, 0.0f), goalPosition(0.0f, 0.0f, 0.0f),
      goalDirection(0.0f, 0.0f, 0.0f), goalAreaId(-1), startPosition(0.0f, 0.0f, 0.0f), startFacing(0.0f, 0.0f, 0.0f),
      startAreaId(-1), unk98(0)
{
    failed = false;
    Reset();
}

// From src/AI/0x00A62B90_MovementPath_AddWaypoint.cpp
// FUNCTION: 0x00A62B90
void MovementPath::AddWaypoint(const ::Vector3 &point)
{
    Pathfinding::Waypoint local;
    local.x = point.x;
    local.y = point.y;
    local.z = point.z;
    path->AddWaypoint(local);
}

// From src/AI/0x00A62BC0_MovementPath_HoldAtWaypoint.cpp
// FUNCTION: 0x00A62BC0
void MovementPath::HoldAtWaypoint()
{
    Pathfinding::Path *p = path;
    if (p->waypoints.RawFirst() != 0 && (p->waypoints.RawLast() - p->waypoints.RawFirst()) > 0)
    {
        int index = p->nextIndex;
        void *src = p->GetWaypoint(index);
        AlignedVec4 local;
        ((::Vector3 *)&local)->CopyXYZ(src);
        *(__m128 *)&heldWaypoint = *(__m128 *)&local;
        holdState = 1;
        return;
    }
    holdState = 0;
}

// From src/AI/0x00A62C30_MovementPath_FinishDirectPath.cpp
// FUNCTION: 0x00A62C30
void MovementPath::FinishDirectPath()
{
    if (holdState == 1)
    {
        Pathfinding::Path *p = path;
        ::Vector3 *f = p->waypoints.RawFirst();
        int count = (int)f;
        if (f != 0)
        {
            count = ((int)p->waypoints.RawLast() - (int)f) / 12;
        }
        p->RemoveWaypoints(0, count);
        AddWaypoint(reinterpret_cast<const ::Vector3 &>(heldWaypoint));
        AddWaypoint(reinterpret_cast<const ::Vector3 &>(heldWaypoint));
        SetNextWaypoint(1);
        holdState = 2;
    }
}

// From src/AI/0x00A62C90_MovementPath_LookAheadApproach.cpp
// FUNCTION: 0x00A62C90
bool MovementPath::LookAheadApproach(void *start, void *target, float budget)
{
    if (holdState != 2)
    {
        EC::ITimer *timer = world->timer;
        timer->Update(0.0f);
        int index = NextWaypoint();
        ECBase::ECDynArray<Pathfinding::Waypoint> *wl = &path->waypoints;
        ::Vector3 *first = wl->RawFirst();
        int stopIdx = -1;
        int count = first == 0 ? 0 : (int)(wl->RawLast() - first);
        int i = count - 1;
        if (i >= index)
        {
            Pathfinding::AlignedVec3 wp;
            do
            {
                GetWaypoint(&wp, i);
                bool ok = world->CanWalkStraightInArea(startAreaId, &wp, target, 1, 1);
                if (!ok)
                {
                    break;
                }
                stopIdx = i;
                if (timer->SinceUpdate() >= budget)
                {
                    break;
                }
                i = i - 1;
            } while (i >= index);

            if (stopIdx >= 0)
            {
                if (stopIdx == index && world->CanWalkStraightInArea(startAreaId, start, target, 1, 1))
                {
                    ::Vector3 *t = (::Vector3 *)target;
                    wp.x = t->x;
                    wp.y = t->y;
                    wp.z = t->z;
                    path->SetWaypointAndTruncate((float *)&wp, index);
                    return true;
                }
                ::Vector3 *t = (::Vector3 *)target;
                wp.x = t->x;
                wp.y = t->y;
                wp.z = t->z;
                path->SetWaypointAndTruncate((float *)&wp, stopIdx + 1);
                return true;
            }
        }
    }
    return false;
}

// From src/AI/0x00A62E00_MovementPath_IsLongPath.cpp
// FUNCTION: 0x00A62E00
bool MovementPath::IsLongPath(float limit)
{
    ECBase::ECDynArray<Pathfinding::Waypoint> *wp = &path->waypoints;
    Vector3 *first = wp->RawFirst();
    if (first == 0)
    {
        return false;
    }
    int count = wp->RawLast() - first;
    if (count >= 5)
    {
        return true;
    }
    if (count >= 2)
    {
        float r2 = limit * limit;
        AlignedVec4 d;
        _mm_store_ps(&d.x, _mm_sub_ps(_mm_load_ps(&startPosition.x), _mm_load_ps(&goalPosition.x)));
        float zero = 0.0f;
        float d2 = d.x * d.x + d.y * d.y + zero * zero;
        if (d2 > r2)
        {
            return true;
        }
        float acc = 0.0f;
        for (int index = 1; index < count; ++index)
        {
            WaypointSlot a;
            WaypointSlot b;
            a.v.CopyXYZ(path->GetWaypoint(index - 1));
            b.v.CopyXYZ(path->GetWaypoint(index));
            AlignedVec4 e;
            _mm_store_ps(&e.x, _mm_sub_ps(_mm_load_ps(&b.v.x), _mm_load_ps(&a.v.x)));
            float t = e.x * e.x + e.y * e.y + zero * zero;
            acc = t + acc;
            if (acc > r2)
            {
                return true;
            }
        }
    }
    return false;
}

// From src/AI/0x00A62F30_MovementPath_Clear.cpp
// FUNCTION: 0x00A62F30
void MovementPath::Clear()
{
    ResetEnd(goalPosition, goalDirection, goalAreaId);
    ResetEnd(startPosition, startFacing, startAreaId);
    SetFound(false, 0);
    ClearWaypoints();
    if (path != 0)
    {
        ((Pathfinding::Path *volatile &)path)->nextIndex = 0;
        path->Reset();
    }
}
