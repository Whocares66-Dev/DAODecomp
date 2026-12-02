#include <cmath>
#include "MovementController.h"
#include "MovementParameters.h"
#include "MovementAnimController.h"
#include "MovementPath.h"
#include "CCObject.h"
#include "CRules.h"
#include "Quaternion.h"
#include "Math/Float4.h"
#include <math.h>
#include <xmmintrin.h>

extern CRules *g_rules;
extern const double DAT_00b596d8;
extern double g_minTurnAngleDegrees;

namespace Angle
{
float Wrap(float angle, float lo, float hi);
}

static __forceinline void SetVector3(Vector3 &v, float a, float b, float c)
{
    v.x = a;
    v.y = b;
    v.z = c;
}

static __forceinline Pathfinding::World *GetWorld(MovementPath *path)
{
    return path->world;
}

static __forceinline float DotPairUpdateSpeed(const Math::Vector4f *a, const Math::Vector4f *b)
{
    float x = b->x;
    return a->y * b->y + x * a->x + a->z * b->z;
}

static __forceinline float DotPairFacing(const Math::Vector4f *a, const Math::Vector4f *b)
{
    return a->y * b->y + a->x * b->x + a->z * b->z;
}

static inline double MinD(double a, double b)
{
    return a > b ? b : a;
}
static inline double MaxD(double a, double b)
{
    return a < b ? b : a;
}

// FUNCTION: 0x006A95D0
int MovementController::GetPathPointCount()
{
    ECBase::ECDynArray< ::Vector3> *w = &path->path->waypoints;
    if (w->RawFirst() == 0)
    {
        return 0;
    }
    return ((int)w->RawLast() - (int)w->RawFirst()) / 12;
}

// FUNCTION: 0x00742D30
void MovementController::ClearMoveTarget()
{
    moveTargetId = -1;
    aimAtStrikePoint = false;
    SetVector3(moveTargetPoint, 0.0f, 0.0f, 0.0f);
    hasMoveTarget = false;
}

// FUNCTION: 0x007A23A0
int MovementController::HasAlternatePath()
{
    if (alternateInUse && alternatePath != 0)
    {
        return 1;
    }
    return 0;
}

// FUNCTION: 0x007A23C0
void MovementController::SetDesiredDirection(void *vector)
{
    Math::Float4 tmp;
    __m128 *p = (__m128 *)Vector3::Normalized((Vector3 *)&tmp, (const Vector3 *)vector);
    _mm_store_ps((float *)&movementDirection, *p);
}

// FUNCTION: 0x007A3400
void MovementController::SetMoveTarget(int targetId, bool flag)
{
    if (targetId != -1)
    {
        SetVector3(moveTargetPoint, 0.0f, 0.0f, 0.0f);
        moveTargetId = targetId;
        aimAtStrikePoint = flag;
        hasMoveTarget = true;
    }
}

// FUNCTION: 0x00A62FD0
void *MovementController::GetWaypoint(void *out, int index)
{
    path->GetWaypoint(out, index);
    return out;
}

// FUNCTION: 0x00A62FF0
void *MovementController::GetNextWaypoint(void *out)
{
    int index = path->NextWaypoint();
    path->GetWaypoint(out, index);
    return out;
}

// FUNCTION: 0x00A63020
MovementController::~MovementController()
{
    MovementPath *p = primaryPath;
    if (p != 0)
    {
        p->Free();
        ::operator delete(p);
        primaryPath = 0;
    }
    MovementPath *a = alternatePath;
    if (a != 0)
    {
        a->Free();
        ::operator delete(a);
        alternatePath = 0;
    }
    MovementAnimController *c = animationController;
    if (c != 0)
    {
        delete c;
        animationController = 0;
    }
}

// FUNCTION: 0x00A630C0
void MovementController::ReleaseAnimController()
{
    if (animationController != 0)
    {
        delete animationController;
        animationController = 0;
    }
    visible = false;
}

// FUNCTION: 0x00A630E0
unsigned char MovementController::IsMoving()
{
    if (!enabled)
    {
        return 0;
    }
    MovementAnimController *a = animationController;
    unsigned char al = stateNotIdle;
    if (a != 0 && visible)
    {
        al |= a->data.active;
    }
    return al;
}

// FUNCTION: 0x00A63100
float MovementController::StepLength(int steps)
{
    return speed * (float)steps * (double)0.001f;
}

// FUNCTION: 0x00A63120
float MovementController::GetSpeed()
{
    float speed = 5.0f;
    int st = state;
    unsigned int column;
    if (combatSpeed)
    {
        column = (hasMoveTarget ? 0xf55474a2u : 0u) + 0xdc3ebb2u;
    }
    else if (st == 1)
    {
        column = 0x958f23c8u;
    }
    else
    {
        column = 0xa0dcd78cu;
    }
    switch (st)
    {
    case 0:
    case 3:
    case 4:
        speed = 0.0f;
        break;
    case 1:
    case 2:
        g_rules->GetFloat(2, appearanceType, column, &speed);
        speed = speedOffset + speed;
        break;
    }
    return speedMultiplier * speed;
}

// FUNCTION: 0x00A631D0
void MovementController::SetCombatSpeed(bool combat)
{
    combatSpeed = combat;
    if (animationController != 0)
    {
        animationController->SetCombat(combat);
    }
}

// FUNCTION: 0x00A631F0
bool MovementController::OnAnimEvent(AnimEvent *event)
{
    bool handled = false;
    if (visible)
    {
        handled = animationController->OnAnimEvent(event);
    }
    return handled;
}

// FUNCTION: 0x00A63210
void MovementController::AdoptAlternatePath()
{
    path = alternatePath;
    primaryPath->Free();
    primaryPath->Reset();
    alternatePath = primaryPath;
    alternateInUse = false;
    primaryPath = path;
}

// FUNCTION: 0x00A63240
void MovementController::CreateAlternatePath()
{
    if (alternatePath == 0)
    {
        alternatePath = new MovementPath(GetWorld(primaryPath), &parameters);
    }
    path = alternatePath;
    alternateInUse = true;
}

// FUNCTION: 0x00A632C0
void MovementController::SelectPrimaryPath()
{
    path = primaryPath;
}

// FUNCTION: 0x00A632D0
MovementController::MovementController()
    : path(0), primaryPath(0), alternatePath(0), alternateInUse(false), animationController(0), visible(false),
      enabled(true), stateNotIdle(false), movementDirection(0.0f, 0.0f, 0.0f), desiredFacing(0.0f, 0.0f, 0.0f),
      facing(0.0f, 0.0f, 0.0f), groundNormal(0.0f, 0.0f, 1.0f), moveTargetPoint(0.0f, 0.0f, 0.0f), moveTargetId(-1),
      speedMultiplier(1.0f)
{
    appearanceType = 0;
    slopeFactor = 1.0f;
    state = 0;
    driven = false;
    unkF5 = false;
    speedOffset = 0.0f;
    unkF6 = false;
    speed = 0.0f;
    aimAtStrikePoint = false;
    targetSpeed = 0.0f;
    hasMoveTarget = false;
    distanceLeft = 0.0f;
    combatSpeed = false;
    primaryPath = new MovementPath(0, &parameters);
    path = primaryPath;
}

// FUNCTION: 0x00A63450
float MovementController::SlopeFactor(float speed, float *dir)
{
    slopeFactor = 1.0f;
    if (state == 2 && !combatSpeed)
    {
        float d = groundNormal.y * dir[1] + groundNormal.x * dir[0] + groundNormal.z * dir[2];
        float fVar1 = -d * DAT_00b596d8;
        if (fVar1 > 0.0)
        {
            double t = 1.0f - fVar1;
            slopeFactor = t > 0.0 ? t : 0.0;
        }
    }
    return speed * slopeFactor;
}

// FUNCTION: 0x00A63520
void MovementController::PushAnimInput(void *position)
{
    if (!visible)
    {
        return;
    }
    __declspec(align(16)) int inputStorage[sizeof(MovementInput) / sizeof(int)];
    MovementInput &in = *(MovementInput *)inputStorage;
    float scale = speed * slopeFactor;
    *(__m128 *)&in.vecs[0] = *(__m128 *)position;
    *(__m128 *)&in.vecs[1] = *(__m128 *)&movementDirection;
    *(__m128 *)&in.vecs[2] = *(__m128 *)&desiredFacing;
    *(__m128 *)&in.vecs[3] = *(__m128 *)&facing;
    in.speed = scale;
    in.targetSpeed = targetSpeed;
    in.remainingDistance = distanceLeft;
    *(int *)((char *)&in + 0x5c) = 0;
    *(__m128 *)&in.vecs[4] = *(__m128 *)&groundNormal;
    animationController->SetInput(&in);
    bool moveTarget = hasMoveTarget;
    MovementAnimController *controller = animationController;
    controller->data.strafing = controller->data.combat ? moveTarget : false;
}

// FUNCTION: 0x00A635D0
void MovementController::UpdateSpeed(int dt, float unused)
{
    float step = (float)(dt * 0.0010000000474974513);
    float target = GetSpeed();
    targetSpeed = target;
    if (visible && 4 == animationController->data.mode)
    {
        speed = target;
    }
    else if (target > speed)
    {
        double tmp4827 = speed + 8.0 * step;
        speed = (float)MinD(tmp4827, (double)target);
    }
    else
    {
        const Math::Vector4f *tmp4837 = &movementDirection;
        if (DotPairUpdateSpeed(&desiredFacing, tmp4837) < 0.0f)
        {
            speed = target;
        }
        else
        {
            double tmp4804 = speed - 8.0 * step;
            double tmp4734 = (double)target;
            speed = (float)MaxD(tmp4804, tmp4734);
        }
    }
}

// FUNCTION: 0x00A636B0
float MovementController::StopClipTravelLeft()
{
    float result = 0.0f;
    if (visible && speed > result)
    {
        MovementAnimController *anim = animationController;
        AnimBase *base = anim->data.animBase;
        if (base != 0)
        {
            int timeMs = 0;
            int id = anim->GetTransitionClipId(0);
            AnimClip *clip = 0;
            if (id != 0)
            {
                clip = (AnimClip *)base->GetNodeById(id);
            }
            else if (state == 3)
            {
                clip = base->rootMotion.clip;
                timeMs = base->rootMotion.clipTimeMs;
            }
            if (clip != 0)
            {
                __declspec(align(16)) Vector3 v(0.0f, 0.0f, 0.0f);
                if (clip->GetGobTranslation(timeMs, &v))
                {
                    result = Math::Vector4f::Distance(*(const Math::Vector4f *)&v,
                                                      *(const Math::Vector4f *)&clip->endTranslation);
                }
            }
        }
    }
    return result;
}

// FUNCTION: 0x00A63770
void *MovementController::DirectionToTarget(void *out, MovementUpdate *input)
{
    Math::Vector4f t;
    t.x = moveTargetPoint.x;
    t.y = moveTargetPoint.y;
    t.z = moveTargetPoint.z;
    CCObject *obj = input->target;
    __m128 v;
    if (obj != 0)
    {
        if (aimAtStrikePoint)
        {
            Math::Vector4f *p = obj->GetStrikePoint(&t, (int)input);
            v = *(__m128 *)p;
        }
        else
        {
            v = *(__m128 *)&obj->position;
        }
    }
    else
    {
        v = *(__m128 *)&t;
    }
    *(__m128 *)&t = _mm_sub_ps(v, *(__m128 *)&input->position);
    Vector3::Normalized((Vector3 *)out, (const Vector3 *)&t);
    return out;
}

// FUNCTION: 0x00A63800
void MovementController::SetState(int state)
{
    if (state != this->state)
    {
        MovementAnimController *a = animationController;
        this->state = state;
        if (a != 0)
        {
            a->SetState(state);
        }
        int s = this->state;
        stateNotIdle = s != 0;
        switch (s)
        {
        case 0:
            ClearMoveTarget();
            unkF6 = false;
            speed = 0.0f;
            driven = false;
            targetSpeed = 0.0f;
            return;
        case 3:
            unkF6 = false;
            targetSpeed = 0.0f;
            return;
        case 1:
        case 4:
            unkF6 = false;
            return;
        case 2:
            unkF6 = true;
            break;
        }
    }
}

// FUNCTION: 0x00A638B0
void MovementController::SetDesiredFacing(float *dir)
{
    float len2 = dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2];
    if (len2 > 1e-6f)
    {
        __declspec(align(16)) Math::Vector4f n;
        Math::Vector4f v;
        v.x = dir[0];
        v.y = dir[1];
        v.z = 0.0f;
        *(__m128 *)&desiredFacing = *(__m128 *)Vector3::Normalized((Vector3 *)&n, (const Vector3 *)&v);
        float dot = DotPairFacing(&facing, &facing);
        if (dot <= 1e-6f ||
            Vector3::AngleBetween((const Vector3 *)&desiredFacing, (const Vector3 *)&facing) > g_minTurnAngleDegrees)
        {
            if (state == 0 && (!visible || animationController->data.animBase->rootMotion.clip == 0))
            {
                SetState(4);
            }
        }
        return;
    }
    desiredFacing.x = 0.0f;
    desiredFacing.y = 0.0f;
    desiredFacing.z = 0.0f;
}

// FUNCTION: 0x00A639C0
void MovementController::SetMoving(bool moving)
{
    if (moving)
    {
        SetState(2);
        return;
    }
    SetState(1);
}

// FUNCTION: 0x00A639F0
void MovementController::CreateAnimController(MovementUpdate *update, AnimBase *anim, unsigned char gender)
{
    if (animationController == 0)
    {
        animationController = new MovementAnimController(anim);
    }
    if (g_rules->FindRow(2, appearanceType) != -1)
    {
        animationController->LoadAppearance(appearanceType, gender);
        animationController->SetState(state);
        animationController->SetCombat(combatSpeed);
    }
    PushAnimInput(update);
}

// FUNCTION: 0x00A63AC0
void MovementController::RequestStop()
{
    int s = state;
    if (s == 1 || s == 2)
    {
        SetState(3);
    }
    else if (s == 4)
    {
        SetState(0);
    }
}

// FUNCTION: 0x00A63AF0
void MovementController::HardStop()
{
    if (state != 0)
    {
        SetState(0);
    }
    if (animationController != 0)
    {
        animationController->HardStop();
    }
}

// FUNCTION: 0x00A63B20
void MovementController::TurnTowardMovement(MovementUpdate *param_1)
{
    Math::Vector4f desiredDirection;
    Math::Vector4f rotatedDirection;
    desiredDirection.x = desiredFacing.x;
    desiredDirection.y = desiredFacing.y;
    desiredDirection.z = desiredFacing.z;
    if (hasMoveTarget)
    {
        *(__m128 *)&desiredDirection = *(__m128 *)DirectionToTarget(&rotatedDirection, param_1);
    }
    if ((desiredDirection.x == 0.0f && desiredDirection.y == 0.0f && desiredDirection.z == 0.0f) || state == 0)
    {
        return;
    }
    Math::Vector4f *v = &param_1->direction;
    float a = Vector3::ToAngle(*(const Vector3 *)v);
    float b = Vector3::ToAngle(*(const Vector3 *)&desiredDirection);
    float d = Angle::Wrap(b - a, -180.0f, 180.0f);
    float absoluteDelta = fabsf(d);
    float magnitude = absoluteDelta;
    if (magnitude > 1e-06f)
    {
        float elapsedSeconds = (float)param_1->milliseconds * 0.001f;
        float turnSeconds = (float)(0.4f - (magnitude / 180.0) * 0.2800000086426735);
        double t;
        if (d > 0.0f)
        {
            t = (elapsedSeconds / turnSeconds) * 180.0;
            if (d < t)
                t = d;
        }
        else
        {
            t = (-elapsedSeconds / turnSeconds) * 180.0;
            if (d > t)
                t = d;
        }
        volatile float yaw = (float)t;
        // The quaternion and normalized direction share the temporary buffer.
        Math::Vector4f scratch;
        Quaternion::RotateVector((Vector3 *)&rotatedDirection,
                                 Quaternion::FromYawPitchRoll((Quaternion *)&scratch, yaw, 0.0f, 0.0f), (Vector3 *)v);
        *(__m128 *)v = *(__m128 *)Vector3::Normalized((Vector3 *)&scratch, (Vector3 *)&rotatedDirection);
    }
}

// FUNCTION: 0x00A63CE0
void MovementController::UpdateAnimController(MovementUpdate *param)
{
    PushAnimInput(param);
    if (visible)
    {
        animationController->Update(param->milliseconds);
    }
}

// FUNCTION: 0x00A63D10
void MovementController::SetAppearanceType(unsigned short appearanceType, unsigned char gender)
{
    if (appearanceType != this->appearanceType)
    {
        this->appearanceType = appearanceType;
        HardStop();
        if (visible != false)
        {
            MovementAnimController *anim = animationController;
            if (anim != 0)
            {
                anim->LoadAppearance(this->appearanceType, gender);
            }
        }
    }
}

// FUNCTION: 0x00A63D50
void MovementController::StepPosition(MovementUpdate *frame)
{
    Math::Vector4f *dir = &movementDirection;
    Math::Vector4f delta;
    UpdateSpeed(frame->milliseconds, -1.0f);
    float steps = StepLength(frame->milliseconds);
    _mm_store_ps((float *)&groundNormal, _mm_load_ps((float *)&frame->ground));
    float factor = SlopeFactor(steps, &dir->x);
    __m128 pos = *(__m128 *)&frame->position;
    delta.x = dir->x * factor;
    delta.y = dir->y * factor;
    delta.z = dir->z * factor;
    *(__m128 *)&frame->position = _mm_add_ps(pos, *(__m128 *)&delta);
    if (hasMoveTarget)
    {
        DirectionToTarget(&delta, frame);
        SetDesiredFacing(&delta.x);
    }
    TurnTowardMovement(frame);
}

// FUNCTION: 0x00A63E10
bool MovementController::AdvanceWaypoint()
{
    ECBase::ECDynArray< ::Vector3> *w = &path->path->waypoints;
    int first = (int)w->RawFirst();
    int count;
    if (first == 0)
    {
        count = first;
    }
    else
    {
        count = ((int)w->RawLast() - first) / 12;
    }
    bool result = true;
    if (count <= 0)
    {
        result = false;
    }
    else if (path->NextWaypoint() < count - 1)
    {
        path->SetNextWaypoint(path->NextWaypoint() + 1);
    }
    else
    {
        result = false;
    }
    if (path->inTheWayState == 1)
    {
        path->inTheWayState = 2;
    }
    return result;
}

static __forceinline float Distance2DInline(const Math::Vector4f &a, const Math::Vector4f &b)
{
    __m128 d = _mm_sub_ps(a.v, b.v);
    float zero = 0.0f;
    float s = (d.m128_f32[1] * d.m128_f32[1] + d.m128_f32[0] * d.m128_f32[0]) + zero * zero;
    return sqrtf(s);
}

// FUNCTION: 0x00A63E80
float MovementController::DistanceToEnd(MovementUpdate *frame)
{
    float result = 0.0f;
    MovementPath *p = path;
    ECBase::ECDynArray< ::Vector3> *w = &p->path->waypoints;
    ::Vector3 *first = w->RawFirst();
    MovementUpdate *f = (MovementUpdate *volatile &)frame;
    if ((first == 0 ? 0 : (int)(w->RawLast() - first)) > 0)
    {
        Math::Vector4f wp;
        p->GetWaypoint(&wp, (int)p->path->waypoints.size() - 1);
        result = Distance2DInline(f->position, wp);
    }
    return result;
}

typedef Math::Vector4f Vec;

static __forceinline void ScaleXYZ(Vec *result, const Vec *vector, float scale)
{
    result->x = scale * vector->x;
    result->y = vector->y * scale;
    result->z = scale * vector->z;
}

// FUNCTION: 0x00A63F40
bool MovementController::AdvanceAlongPath(CCArea *, float step, Vec *position, Vec *direction)
{
    static bool s_blendAdvanceStep = true;
    Vec *outputDirection = direction;
    MovementPath *movementPath = path;
    int count = movementPath->path->waypoints.size();
    if (count <= 0)
        return true;

    // The completion flag is stored at each waypoint decision.
    bool finished;
    static_cast<volatile bool &>(finished) = false;
    if (movementPath->NextWaypoint() == count)
        static_cast<volatile bool &>(finished) = true;

    Vec currentPosition, currentDirection, waypoint, delta, result;
    currentPosition.x = position->x;
    currentPosition.y = position->y;
    currentPosition.z = position->z;
    currentDirection.x = movementDirection.x;
    currentDirection.y = movementDirection.y;
    currentDirection.z = movementDirection.z;

    float blendSteps = (float)(step / 0.07500000298023224);
    blendSteps = (float)ceil((double)blendSteps);
    float blend = 1.0f - std::pow(0.9f, (int)blendSteps);
    if (!s_blendAdvanceStep)
        blend = 1.0f;

    __m128 heading = currentDirection.v;
    if (path->NextWaypoint() < count && !finished)
    {
        if (!path->startsAwayFromMover && path->NextWaypoint() == 0)
        {
            path->startsAwayFromMover = false;
            AdvanceWaypoint();
            Vec *point = (Vec *)GetNextWaypoint(&delta);
            waypoint.v = _mm_sub_ps(point->v, _mm_load_ps(&currentDirection.x));
            currentDirection.v = ((Vec *)Vector3::Normalized((Vector3 *)&result, (Vector3 *)&waypoint))->v;
            blend = 1.0f;
        }

        path->GetWaypoint(&waypoint, path->NextWaypoint());
        delta.v = _mm_sub_ps(waypoint.v, currentPosition.v);
        delta.z = 0.0f;
        float lengthSquared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        float distance = sqrtf(lengthSquared);
        float travelDistance = (step > distance) ? distance : step;
        if (path->NextWaypoint() == count - 1 && distance < path->stopRadius)
        {
            currentPosition.v = waypoint.v;
            static_cast<volatile bool &>(finished) = true;
            AdvanceWaypoint();
            goto useCurrentDirection;
        }
        else if (step < distance)
        {
            if (distance > 0.0f)
            {
                Vec *displacement = (Vec *)Vector3::Scale3(
                    &delta, (float *)Vector3::Normalized((Vector3 *)&result, (Vector3 *)&delta), travelDistance);
                currentPosition.v = _mm_add_ps(displacement->v, currentPosition.v);
                if (distance < 0.5f && path->NextWaypoint() < count - 1)
                {
                    Vec *point = (Vec *)GetWaypoint(&result, path->NextWaypoint() + 1);
                    waypoint.v = _mm_sub_ps(point->v, _mm_load_ps(&position->x));
                    heading = ((Vec *)Vector3::Normalized((Vector3 *)&delta, (Vector3 *)&waypoint))->v;
                    static_cast<volatile bool &>(finished) = false;
                }
                else
                {
                    // Both operands are read before the store (as in CCCreature::IsWithinCombatApproachRange):
                    // *position into xmm1 first, the waypoint into xmm0, subps xmm0, xmm1.
                    heading = position->v;
                    __m128 current = waypoint.v;
                    _ReadBarrier();
                    waypoint.v = _mm_sub_ps(current, heading);
                    heading = ((Vec *)Vector3::Normalized((Vector3 *)&result, (Vector3 *)&waypoint))->v;
                    static_cast<volatile bool &>(finished) = false;
                }
            }
            else
            {
                heading = currentDirection.v;
                static_cast<volatile bool &>(finished) = false;
            }
        }
        else
        {
            currentPosition.v = waypoint.v;
            if (!AdvanceWaypoint())
                static_cast<volatile bool &>(finished) = true;
            Vec *point = (Vec *)GetNextWaypoint(&result);
            currentDirection.v = _mm_sub_ps(point->v, position->v);
            currentDirection.z = 0.0f;
            heading = ((Vec *)Vector3::Normalized((Vector3 *)&result, (Vector3 *)&currentDirection))->v;
        }
    }
    else
    {
    useCurrentDirection:
        heading = currentDirection.v;
    }

    position->v = currentPosition.v;
    waypoint.x = blend;
    waypoint.y = blend;
    waypoint.z = blend;
    __m128 blendedHeading = _mm_mul_ps(heading, waypoint.v);
    ScaleXYZ(&waypoint, &movementDirection, 1.0f - blend);
    outputDirection->v = waypoint.v;
    waypoint.v = _mm_add_ps(_mm_load_ps(&waypoint.x), blendedHeading);
    outputDirection->v = ((Vec *)Vector3::Normalized((Vector3 *)&result, (Vector3 *)&waypoint))->v;
    return static_cast<volatile bool &>(finished);
}

// FUNCTION: 0x00A64350
void MovementController::FollowPath(MovementUpdate *p)
{
    struct __declspec(align(16))
    {
        union {
            double dd;
            float step;
        };
        int unused;
        float stop;
        Math::Vector4f b, a;
    } frame;
    (volatile float &)frame.stop = DistanceToEnd(p);
    double distance = frame.stop;
    distanceLeft = (float)distance;
    frame.stop = 0.0f;
    if (visible)
    {
        frame.dd = distance;
        if (animationController->StopTriggerGuard() < frame.dd)
        {
            frame.stop = StopClipTravelLeft();
        }
    }
    UpdateSpeed(p->milliseconds, distanceLeft);
    frame.step = StepLength(p->milliseconds);
    if (distanceLeft < frame.stop + 9.999999974752427e-07)
    {
        SetState(3);
    }
    if (distanceLeft > 0.0f)
    {
        ((float &)frame.a.x) = ((float &)p->position.x);
        ((float &)frame.a.y) = ((float &)p->position.y);
        frame.a.z = p->position.z;
        ((float &)frame.b.x) = ((float &)p->direction.x);
        ((float &)frame.b.y) = ((float &)p->direction.y);
        frame.b.z = p->direction.z;
        *(__m128 *)&groundNormal = *(__m128 *)&p->ground;
        frame.step = SlopeFactor(frame.step, &((float &)frame.b.x));
        bool moving = AdvanceAlongPath(p->area, frame.step, &frame.a, &frame.b);
        *(__m128 *)&p->position = *(__m128 *)&frame.a;
        _mm_store_ps((float *)&movementDirection,
                     _mm_load_ps((float *)Vector3::Normalized((Vector3 *)&frame.a, (const Vector3 *)&frame.b)));
        if (hasMoveTarget)
        {
            DirectionToTarget(&frame.a, p);
            SetDesiredFacing((float *)&frame.a);
        }
        else
        {
            SetDesiredFacing((float *)&frame.b);
        }
        if (moving)
        {
            SetState(3);
        }
    }
    TurnTowardMovement(p);
}

// FUNCTION: 0x00A644E0
bool MovementController::Update(MovementUpdate *p)
{
    if (!enabled || !p->area)
    {
        return false;
    }
    _mm_store_ps(&facing.x, p->direction.v);
    distanceLeft = -1.0f;
    bool moving = false;
    if (state != 0)
    {
        int st = state;
        moving = true;
        if (st == 4 || st == 3)
        {
            TurnTowardMovement(p);
            speed = 0.0f;
        }
        else if (driven)
        {
            StepPosition(p);
        }
        else
        {
            if (GetPathPointCount() > 0)
            {
                FollowPath(p);
            }
        }
    }
    UpdateAnimController(p);
    int st2 = state;
    if (st2 == 3)
    {
        if (!visible || (animationController->data.mode & 0x1c) == 0)
        {
            SetState(0);
            SetDesiredFacing(&desiredFacing.x);
            return moving;
        }
    }
    else if (st2 == 4)
    {
        bool turning =
            !((const Vector3 *)&desiredFacing)->IsZeroXYZ() &&
            !(Vector3::AngleBetween((Vector3 *)&p->direction, (Vector3 *)&desiredFacing) < g_minTurnAngleDegrees);
        if (!turning)
        {
            if (!visible || animationController->data.animBase == 0 ||
                animationController->data.animBase->rootMotion.clip == 0)
            {
                SetState(0);
            }
        }
    }
    return moving;
}
