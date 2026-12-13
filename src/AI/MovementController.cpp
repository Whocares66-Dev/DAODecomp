#include "PCH/AIPCH.h"
#include "Math/MathEpsilon.h"
#include <cmath>
#include "Math/Vector3f.h"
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
#include "Angle.h"

extern CRules *g_rules;

// MovementController tuning constants in .rdata (0x00B5969C..0x00B596B8; 0x00B59698 is EPSILON from
// Vector3f.h and 0x00B596AC is DAT_00B596AC in GameConstants.cpp). External linkage keeps the
// non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const float kMovementMinTolerance = 0.01f;       // 0x00B5969C
extern const float kMovementWaypointAdvanceDist = 0.5f; // 0x00B596A0
extern const float kMovementMinTurnSeconds = 0.12f;     // 0x00B596A4
extern const float kMovementMaxTurnSeconds = 0.4f;      // 0x00B596A8
extern const float kMovementSpeedAccelRate = 8.0f;      // 0x00B596B0
extern const float kMovementSlopePenalty = 0.65f;       // 0x00B596B4
extern const float kMovementFacingEpsilon = 1e-6f;      // 0x00B596B8

static inline Pathfinding::World *GetWorld(MovementPath *path)
{
    return path->world;
}

static inline float Dot3(const Math::Vector4f &a, const Math::Vector4f &b)
{
    return a.y * b.y + b.x * a.x + a.z * b.z;
}

// FUNCTION: 0x00A62FD0
Math::Vector4f *MovementController::GetWaypoint(Math::Vector4f *out, int index)
{
    path->GetWaypoint(out, index);
    return out;
}

// FUNCTION: 0x00A62FF0
Math::Vector4f *MovementController::GetNextWaypoint(Math::Vector4f *out)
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
        delete p;
        primaryPath = 0;
    }
    MovementPath *a = alternatePath;
    if (a != 0)
    {
        delete a;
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
    bool moving = stateNotIdle;
    if (animationController != 0 && visible)
    {
        moving |= animationController->data.active;
    }
    return moving;
}

// FUNCTION: 0x00A63100
float MovementController::StepLength(int ms)
{
    const double secondsPerMillisecond = 0.001f;
    return speed * ms * secondsPerMillisecond;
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
    suppressRun = false;
    speedOffset = 0.0f;
    isRunning = false;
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
        float penalty = -d * kMovementSlopePenalty;
        if (penalty > 0.0)
        {
            double t = 1.0f - penalty;
            slopeFactor = t > 0.0 ? t : 0.0;
        }
    }
    return speed * slopeFactor;
}

// FUNCTION: 0x00A63520
void MovementController::PushAnimInput(MoveUpdateFrame *update)
{
    if (!visible)
    {
        return;
    }
    MovementInput in;
    float scale = speed * slopeFactor;
    in.position.v = update->position.v;
    in.movementDirection.v = movementDirection.v;
    in.desiredFacing.v = desiredFacing.v;
    in.facing.v = facing.v;
    in.speed = scale;
    in.targetSpeed = targetSpeed;
    in.remainingDistance = distanceLeft;
    in.state = 0;
    in.groundNormal.v = groundNormal.v;
    animationController->SetInput(&in);
    bool moveTarget = hasMoveTarget;
    MovementAnimController *controller = animationController;
    controller->data.strafing = controller->data.combat ? moveTarget : false;
}

// FUNCTION: 0x00A635D0
void MovementController::UpdateSpeed(int dt, float unused)
{
    const float elapsedSeconds = static_cast<float>(dt * static_cast<double>(0.001f));
    float target = GetSpeed();
    targetSpeed = target;
    if (visible && 4 == animationController->data.mode)
    {
        speed = target;
    }
    else if (target > speed)
    {
        const double accelerated = speed + static_cast<double>(kMovementSpeedAccelRate) * elapsedSeconds;
        speed = static_cast<float>(accelerated > target ? target : accelerated);
    }
    else
    {
        const Math::Vector4f &direction = movementDirection;
        if (Dot3(desiredFacing, direction) < 0.0f)
        {
            speed = target;
        }
        else
        {
            const double decelerated = speed - static_cast<double>(kMovementSpeedAccelRate) * elapsedSeconds;
            speed = static_cast<float>(decelerated < target ? target : decelerated);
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
                clip = base->GetNodeById(id);
            }
            else if (state == 3)
            {
                clip = base->rootMotion.clip;
                timeMs = base->rootMotion.clipTimeMs;
            }
            if (clip != 0)
            {
                Math::Vector4f v(0.0f, 0.0f, 0.0f);
                if (clip->GetGobTranslation(timeMs, &v))
                {
                    result = Math::Vector4f::Distance(v, clip->endTranslation);
                }
            }
        }
    }
    return result;
}

// FUNCTION: 0x00A63770
Math::Vector4f *MovementController::DirectionToTarget(Math::Vector4f *out, MoveUpdateFrame *input)
{
    Math::Vector4f target(moveTargetPoint.x, moveTargetPoint.y, moveTargetPoint.z);
    CCObject *object = input->target;
    __m128 targetPosition;
    if (object != 0)
    {
        if (aimAtStrikePoint)
        {
            Math::Vector4f *strikePoint = object->GetStrikePoint(&target, &input->position);
            targetPosition = strikePoint->v;
        }
        else
        {
            targetPosition = object->position.v;
        }
    }
    else
    {
        targetPosition = target.v;
    }
    target.v = _mm_sub_ps(targetPosition, input->position.v);
    Vector3::Normalized(out, &target);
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
            isRunning = false;
            speed = 0.0f;
            driven = false;
            targetSpeed = 0.0f;
            return;
        case 3:
            isRunning = false;
            targetSpeed = 0.0f;
            return;
        case 1:
        case 4:
            isRunning = false;
            return;
        case 2:
            isRunning = true;
            break;
        }
    }
}

// FUNCTION: 0x00A638B0
void MovementController::SetDesiredFacing(float *dir)
{
    float len2 = dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2];
    if (len2 > kMovementFacingEpsilon)
    {
        Math::Vector4f normalized;
        Math::Vector4f horizontal(dir[0], dir[1], 0.0f);
        desiredFacing.v = Vector3::Normalized(&normalized, &horizontal)->v;
        float dot = Dot3(facing, facing);
        if (dot <= kMovementFacingEpsilon || Vector3::AngleBetween(&desiredFacing, &facing) > 0.999999f)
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
void MovementController::CreateAnimController(MoveUpdateFrame *update, AnimBase *anim, unsigned char gender)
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
void MovementController::TurnTowardMovement(MoveUpdateFrame *frame)
{
    Math::Vector4f desiredDirection(desiredFacing.x, desiredFacing.y, desiredFacing.z);
    Math::Vector4f rotatedDirection;
    if (hasMoveTarget)
    {
        desiredDirection.v = DirectionToTarget(&rotatedDirection, frame)->v;
    }
    if ((desiredDirection.x == 0.0f && desiredDirection.y == 0.0f && desiredDirection.z == 0.0f) || state == 0)
    {
        return;
    }
    Math::Vector4f &direction = frame->direction;
    float currentAngle = Vector3::ToAngle(direction);
    float desiredAngle = Vector3::ToAngle(desiredDirection);
    float d = Angle::Wrap(desiredAngle - currentAngle, -180.0f, 180.0f);
    const float magnitude = fabsf(d);
    if (magnitude > kMovementFacingEpsilon)
    {
        float elapsedSeconds = frame->milliseconds * 0.001f;
        float turnSeconds =
            kMovementMaxTurnSeconds - (magnitude / 180.0) * (kMovementMaxTurnSeconds - kMovementMinTurnSeconds);
        float yaw;
        if (d > 0.0f)
        {
            double t = (elapsedSeconds / turnSeconds) * 180.0;
            if (d < t)
                t = d;
            yaw = t;
        }
        else
        {
            double t = (-elapsedSeconds / turnSeconds) * 180.0;
            if (d > t)
                t = d;
            yaw = t;
        }
        Quaternion::RotateVector(&rotatedDirection, &Quaternion::FromYawPitchRoll(yaw, 0.0f, 0.0f), &direction);
        {
            Math::Vector4f normalized;
            direction.v = Vector3::Normalized(&normalized, &rotatedDirection)->v;
        }
    }
}

// FUNCTION: 0x00A63CE0
void MovementController::UpdateAnimController(MoveUpdateFrame *param)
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
void MovementController::StepPosition(MoveUpdateFrame *frame)
{
    Math::Vector4f *dir = &movementDirection;
    Math::Vector4f delta;
    UpdateSpeed(frame->milliseconds, -1.0f);
    float steps = StepLength(frame->milliseconds);
    groundNormal.v = frame->ground.v;
    float factor = SlopeFactor(steps, &dir->x);
    __m128 pos = frame->position.v;
    delta.x = dir->x * factor;
    delta.y = dir->y * factor;
    delta.z = dir->z * factor;
    frame->position.v = _mm_add_ps(pos, delta.v);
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
    int count = path->path->waypoints.size();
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

static inline float Distance2DInline(const Math::Vector4f &a, const Math::Vector4f &b)
{
    __m128 d = _mm_sub_ps(a.v, b.v);
    float zero = 0.0f;
    float s = (d.m128_f32[1] * d.m128_f32[1] + d.m128_f32[0] * d.m128_f32[0]) + zero * zero;
    return sqrtf(s);
}

// FUNCTION: 0x00A63E80
float MovementController::DistanceToEnd(MoveUpdateFrame *frame)
{
    float result = 0.0f;
    MovementPath *p = path;
    ECBase::ECDynArray<Pathfinding::Waypoint> *w = &p->path->waypoints;
    ::Vector3 *first = w->RawFirst();
    MoveUpdateFrame *f = (MoveUpdateFrame *volatile &)frame;
    if ((first == 0 ? 0 : (w->RawLast() - first)) > 0)
    {
        Math::Vector4f wp;
        p->GetWaypoint(&wp, p->path->waypoints.size() - 1);
        result = Distance2DInline(f->position, wp);
    }
    return result;
}

typedef Math::Vector4f Vec;

static inline void ScaleXYZ(Vec *result, const Vec *vector, float scale)
{
    result->x = scale * vector->x;
    result->y = vector->y * scale;
    result->z = scale * vector->z;
}

// FUNCTION: 0x00A63F40
bool MovementController::AdvanceAlongPath(CCArea *, float step, Vec *position, Vec *direction)
{
    static bool s_blendAdvanceStep = true;
    MovementPath *movementPath = path;
    int count = movementPath->path->waypoints.size();
    if (count <= 0)
        return true;

    // The completion flag is stored at each waypoint decision.
    bool finished = false;
    if (movementPath->NextWaypoint() == count)
        finished = true;

    Vec currentPosition, currentDirection, waypoint, delta, result;
    currentPosition.x = position->x;
    currentPosition.y = position->y;
    currentPosition.z = position->z;
    currentDirection.x = movementDirection.x;
    currentDirection.y = movementDirection.y;
    currentDirection.z = movementDirection.z;

    const double blendInterval = 0.075f;
    float blendSteps = step / blendInterval;
    blendSteps = ceil(static_cast<double>(blendSteps));
    float blend = 1.0f - std::pow(0.9f, static_cast<int>(blendSteps));
    if (!s_blendAdvanceStep)
        blend = 1.0f;

    __m128 heading = currentDirection.v;
    if (path->NextWaypoint() < count && !finished)
    {
        if (!path->startsAwayFromMover && path->NextWaypoint() == 0)
        {
            path->startsAwayFromMover = false;
            AdvanceWaypoint();
            Vec *point = GetNextWaypoint(&delta);
            // Exe quirk: subtracts currentDirection rather than currentPosition on the first-waypoint branch.
            waypoint.v = _mm_sub_ps(point->v, _mm_load_ps(&currentDirection.x));
            currentDirection.v = Vector3::Normalized(&result, &waypoint)->v;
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
            finished = true;
            AdvanceWaypoint();
            goto useCurrentDirection;
        }
        else if (step < distance)
        {
            if (distance > 0.0f)
            {
                Vec *displacement = static_cast<Vec *>(
                    Vector3::Scale3(&delta, &Vector3::Normalized(&result, &delta)->x, travelDistance));
                currentPosition.v = _mm_add_ps(displacement->v, currentPosition.v);
                if (distance < kMovementWaypointAdvanceDist && path->NextWaypoint() < count - 1)
                {
                    Vec *point = GetWaypoint(&result, path->NextWaypoint() + 1);
                    waypoint.v = _mm_sub_ps(point->v, _mm_load_ps(&position->x));
                    heading = Vector3::Normalized(&delta, &waypoint)->v;
                    finished = false;
                }
                else
                {
                    // Both operands are read before the store (as in CCCreature::IsWithinCombatApproachRange):
                    // *position into xmm1 first, the waypoint into xmm0, subps xmm0, xmm1.
                    heading = position->v;
                    __m128 current = waypoint.v;
                    _ReadBarrier();
                    waypoint.v = _mm_sub_ps(current, heading);
                    heading = Vector3::Normalized(&result, &waypoint)->v;
                    finished = false;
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
                finished = true;
            Vec *point = GetNextWaypoint(&result);
            currentDirection.v = _mm_sub_ps(point->v, position->v);
            currentDirection.z = 0.0f;
            heading = Vector3::Normalized(&result, &currentDirection)->v;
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
    direction->v = waypoint.v;
    waypoint.v = _mm_add_ps(_mm_load_ps(&waypoint.x), blendedHeading);
    direction->v = Vector3::Normalized(&result, &waypoint)->v;
    return static_cast<volatile bool &>(finished);
}

// FUNCTION: 0x00A64350
void MovementController::FollowPath(MoveUpdateFrame *p)
{
    distanceLeft = DistanceToEnd(p);
    float stop = 0.0f;
    if (visible)
    {
        const double distance = distanceLeft;
        if (animationController->StopTriggerGuard() < distance)
        {
            stop = StopClipTravelLeft();
        }
    }
    UpdateSpeed(p->milliseconds, distanceLeft);
    float step = StepLength(p->milliseconds);
    if (distanceLeft < stop + static_cast<double>(Math::EPSILON))
    {
        SetState(3);
    }
    if (distanceLeft > 0.0f)
    {
        struct
        {
            Math::Vector4f direction, position;
        } movement;
        SetXYZ(movement.position, p->position.x, p->position.y, p->position.z);
        SetXYZ(movement.direction, p->direction.x, p->direction.y, p->direction.z);
        groundNormal.v = p->ground.v;
        step = SlopeFactor(step, &movement.direction.x);
        bool finished = AdvanceAlongPath(p->area, step, &movement.position, &movement.direction);
        p->position.v = movement.position.v;
        _mm_store_ps(&movementDirection.x, Vector3::Normalized(&movement.position, &movement.direction)->v);
        if (hasMoveTarget)
        {
            DirectionToTarget(&movement.position, p);
            SetDesiredFacing(&movement.position.x);
        }
        else
        {
            SetDesiredFacing(&movement.direction.x);
        }
        if (finished)
        {
            SetState(3);
        }
    }
    TurnTowardMovement(p);
}

// FUNCTION: 0x00A644E0
bool MovementController::Update(MoveUpdateFrame *p)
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
        bool turning = !((const Vector3 *)&desiredFacing)->IsZeroXYZ() &&
                       !(Vector3::AngleBetween(&p->direction, &desiredFacing) < 0.999999f);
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
