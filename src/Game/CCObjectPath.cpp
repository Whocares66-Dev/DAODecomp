#include "CCObject.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "CCArea.h"
#include "MovementPath.h"
#include "CWalkHitInfo.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "CGameObject.h"
#include <math.h>

static __forceinline Math::Vector4f Subtract(const Math::Vector4f &a, const Math::Vector4f &b)
{
    Math::Vector4f t = a;
    t.v = _mm_sub_ps(a.v, b.v);
    return t;
}
static __forceinline Math::Vector4f FromXYZ(float x, float y, float z)
{
    Math::Vector4f t;
    t.x = x;
    t.y = y;
    t.z = z;
    return t;
}
static __forceinline float InitScale(int &level, int value)
{
    level = value;
    return 1.0f;
}
// inline here, as in the exe (see CCCreature.cpp)
inline Math::CollisionOutputParameter::~CollisionOutputParameter()
{
}
static __forceinline const ::Vector3 *AsVector3(const Math::Vector4f &v)
{
    return (const ::Vector3 *)&v;
}
struct MoverAccess
{
    Pathfinding::World *w;
    __forceinline void SetMoverClass(bool v)
    {
        w->pathfinder.flag0C0 = v;
    }
    __forceinline void SetMoverSize(float v)
    {
        w->pathfinder.moverSize = v;
    }
};
float g_requestPathStepScale = 1.0f;

// FUNCTION: 0x0073EA80
int CCObject::RequestPath(CCCreature *creature, const Math::Vector4f *target, const Math::Vector4f *overrideStart)
{
    int area = CGameObject_data.Get();
    if (!creature)
        return 8;
    MovementPath *path = creature->Movement();
    if (!path)
        return 8;
    unsigned char found = (unsigned char &)path->found;
    if (found == 1)
        return found;
    MoverAccess world = {g_clientExoApp->pathfindingWorld};
    world.SetMoverClass(creature->ghost != 0);
    world.SetMoverSize(creature->PersonalSpace());
    Pathfinding::Vector4f start(0.0f, 0.0f, 0.0f), goal(0.0f, 0.0f, 0.0f), direction(0.0f, 0.0f, 0.0f);
    if ((char)path->HasPathSearch())
    {
        Math::Vector4f temp;
        temp.x = path->startPosition.x;
        temp.y = path->startPosition.y;
        temp.z = path->startPosition.z;
        start = temp;
        temp.x = path->goalPosition.x;
        temp.y = path->goalPosition.y;
        temp.z = path->goalPosition.z;
        goal = temp;
        temp.x = path->goalDirection.x;
        temp.y = path->goalDirection.y;
        temp.z = path->goalDirection.z;
        direction = temp;
    }
    else
    {
        start = creature->position;
        if (overrideStart)
            start = *overrideStart;
        goal = *target;
        Math::Vector4f unit;
        direction = *(Math::Vector4f *)::Vector3::Normalized((::Vector3 *)&unit, AsVector3(Subtract(goal, start)));
        CCArea *a = (CCArea *)this;
        int currentArea = CGameObject_data.Get();
        if (!path->IsFree((void *)target, currentArea, 0, 0))
        {
            Math::Vector4f neg = FromXYZ(-direction.x, -direction.y, -direction.z);
            a->NearestFree(target, &neg, 2.0f, path, 0, &goal);
        }
        currentArea = CGameObject_data.Get();
        if (!path->IsFree(&start, currentArea, 0, 0))
        {
            if (a->FanSearch(&start, (::Vector3 *)&direction, 5.0f, path, &start))
                path->startsAwayFromMover = true;
            else if (a->NearestFree(&start, &direction, 5.0f, path, 0, &start))
                creature->SetPosition(&start, false);
        }
        path->SetStart(area, start, creature->orientation);
        path->SetGoal(area, &goal, &direction);
    }
    path->LiftObstacle();
    CCCreature *other = g_clientExoApp->GetCreatureById(path->targetId);
    if (other)
        other->Movement()->LiftObstacle();
    int result;
    if (path->Direct(0, 0))
    {
        const Math::Vector4f *__restrict facing = &creature->orientation;
        path->Clear();
        path->SetStart(area, start, *facing);
        path->SetGoal(area, &goal, &direction);
        path->AddWaypoint(*(::Vector3 *)&start);
        path->AddWaypoint(*(::Vector3 *)&goal);
        result = 1;
    }
    else
    {
        int level;
        float scale = InitScale(level, creature->aiLevel);
        if (level > 3)
        {
            double factor = (float)(level - 3) + 1.0;
            if (factor > 2.0)
                factor = 2.0;
            scale = (float)factor;
        }
        scale = g_requestPathStepScale * scale;
        result = path->Step((float)(scale * 0.003000000026077032));
        if (result != 1 && result != 2 && result != 4 && result != 3 && result != 6 && result != 7 &&
            fabs(start.z - goal.z) <= 0.5f)
        {
            CWalkHitInfo hit;
            float radius = path->parameters->radius;
            bool canWalk =
                ((CCArea *)this)->WalkLine(*(::Vector3 *)&start, *(::Vector3 *)&goal, radius, 0.5f, &hit) == 1;
            if (canWalk)
            {
                path->Clear();
                path->SetStart(area, start, creature->orientation);
                path->SetGoal(area, &goal, &direction);
                path->AddWaypoint(*(::Vector3 *)&start);
                path->AddWaypoint(*(::Vector3 *)&goal);
                result = 1;
            }
            else
                result = 5;
        }
    }
    creature->PlaceObstacle();
    unsigned targetId = path->targetId;
    other = g_clientExoApp->GetCreatureById(targetId);
    if (other)
        other->PlaceObstacle();
    if (result == 1)
        path->SetFound(true, 0);
    else if (result == 5)
        path->SetFailed(true, 0);
    return result;
}
