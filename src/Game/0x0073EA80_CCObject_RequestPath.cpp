#include "Math/Vector4f.h"
// best attempt, score 18 (0 = match), sol, from a run that did not finish
// (error: The float slot now matches, leaving 39 bytes of register differences.
// Iâ€™m using the remaining checks to try source forms)
#define Vector3 Vector3Base
#include <MovementPath.h>
#undef Vector3
class Vector3 : public Vector3Base
{
  public:
    static Vector4f Normalized(const Vector4f &);
};
#include <CWalkHitInfo.h>
#include "CGameObject.h"
#include <math.h>
__forceinline Math::CollisionOutputParameter::~CollisionOutputParameter()
{
}
class CCCreature;
class CClientExoApp
{
  public:
    char pad[0x118];
    struct World *world;
    CCCreature *GetCreatureById(unsigned int);
};
struct World
{
    char pad[0xc4];
    bool moverClass;
    char padc5[3];
    float moverSize;
    __forceinline void SetMoverClass(bool v)
    {
        moverClass = v;
    }
    __forceinline void SetMoverSize(float v)
    {
        moverSize = v;
    }
};
extern CClientExoApp *g_clientExoApp;
extern float g_requestPathStepScale;
class CCArea
{
  public:
    bool FanSearch(Vector4f *, Vector4f *, float, MovementPath *, Vector4f *);
    int NearestFree(const Vector4f *, Vector3 *, float, MovementPath *, int, Vector4f *);
    int WalkLine(const Vector3 &, const Vector3 &, const float &, float, Math::CollisionOutputParameter *);
};
// RTTI: CCObject's first base is CGameObject (vfptr, then its object-id
// attribute at 4)
class CCObject : public CGameObject
{
  public:
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual float PersonalSpace();
    char pad[0x120 - 0x18];
    Math::Vector4f position;
    Math::Vector4f orientation;
    char pad140[0x2b0 - 0x140];
    int aiLevel;
    char pad2B4[0x440 - 0x2b4];
    void SetPosition(const Vector4f *, bool);
    int RequestPath(CCCreature *, const Vector4f *, const Vector4f *);
};
class CCCreature : public CCObject
{
  public:
    char pad440[0xc90 - 0x440];
    int unkC90;
    MovementPath *Movement();
    void PlaceObstacle();
};

class NormalizeHelper
{
  public:
    static Vector3 *Normalized(Vector3 *, const Vector3 *);
};
__forceinline Vector4f FromXYZ(float x, float y, float z)
{
    Vector4f t;
    t.x = x;
    t.y = y;
    t.z = z;
    return t;
}
__forceinline Vector4f Subtract(const Vector4f &a, const Vector4f &b)
{
    Vector4f t = a;
    t.v = _mm_sub_ps(a.v, b.v);
    return t;
}
__forceinline float InitScale(int &level, int value)
{
    level = value;
    return 1.0f;
}
// FUNCTION: 0x0073EA80
int CCObject::RequestPath(CCCreature *creature, const Vector4f *target, const Vector4f *overrideStart)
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
    World *world = g_clientExoApp->world;
    world->SetMoverClass(creature->unkC90 != 0);
    world->SetMoverSize(creature->PersonalSpace());
    Pathfinding::Vector4f start(0.0f, 0.0f, 0.0f), goal(0.0f, 0.0f, 0.0f), direction(0.0f, 0.0f, 0.0f);
    if ((char)path->HasPathSearch())
    {
        Vector4f temp;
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
        start = *(Vector4f *)&creature->position;
        if (overrideStart)
            start = *overrideStart;
        goal = *target;
        direction = Vector3::Normalized(Subtract(goal, start));
        CCArea *a = (CCArea *)this;
        int currentArea = CGameObject_data.Get();
        if (!path->IsFree((void *)target, currentArea, 0, 0))
        {
            Vector4f neg = FromXYZ(-direction.x, -direction.y, -direction.z);
            a->NearestFree(target, (Vector3 *)&neg, 2.0f, path, 0, &goal);
        }
        currentArea = CGameObject_data.Get();
        if (!path->IsFree(&start, currentArea, 0, 0))
        {
            if (a->FanSearch(&start, &direction, 5.0f, path, &start))
                path->startsAwayFromMover = true;
            else if (a->NearestFree(&start, (Vector3 *)&direction, 5.0f, path, 0, &start))
                creature->SetPosition(&start, false);
        }
        path->SetStart(area, start, *(Vector4f *)&creature->orientation);
        path->SetGoal(area, &goal, &direction);
    }
    path->LiftObstacle();
    CCCreature *other = g_clientExoApp->GetCreatureById(path->targetId);
    if (other)
        other->Movement()->LiftObstacle();
    int result;
    if (path->Direct(0, 0))
    {
        const Vector4f *__restrict facing = (const Vector4f *)&creature->orientation;
        path->Clear();
        path->SetStart(area, start, *facing);
        path->SetGoal(area, &goal, &direction);
        path->AddWaypoint(*(Vector3 *)&start);
        path->AddWaypoint(*(Vector3 *)&goal);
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
            bool canWalk = ((CCArea *)this)->WalkLine(*(Vector3 *)&start, *(Vector3 *)&goal, radius, 0.5f, &hit) == 1;
            if (canWalk)
            {
                path->Clear();
                path->SetStart(area, start, *(Vector4f *)&creature->orientation);
                path->SetGoal(area, &goal, &direction);
                path->AddWaypoint(*(Vector3 *)&start);
                path->AddWaypoint(*(Vector3 *)&goal);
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
