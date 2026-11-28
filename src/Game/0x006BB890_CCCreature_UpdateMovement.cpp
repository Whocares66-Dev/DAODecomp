#include "RootMotion.h"

#include "SEffectsHolder.h"
#include "CGameObject.h"
// RootMotion and MovementPath each declare a legacy Vector3 helper.
#include "MovementPath.h"
#include "AnimBase.h"
#include "MovementController.h"
struct CameraMovementState
{
    bool flag;
    float value;
    bool IsFloatAt0x4_NotNegative();
};

struct __declspec(align(16)) MovementUpdate
{

    Math::Vector4f position;
    Math::Vector4f direction;
    Math::Vector4f ground;

    int milliseconds;
    int area;
    int target;

    MovementUpdate()
        : position(0.0f, 0.0f, 0.0f), direction(0.0f, 0.0f, 0.0f), ground(0.0f, 0.0f, 0.0f), area(0), target(0)
    {
    }
};

class CClientExoApp
{
  public:
    void *GetCamera();
    int GetObjectById(unsigned int);
};

extern CClientExoApp *g_clientExoApp;

// RTTI: CCObject's first base is CGameObject (vfptr, then its object-id
// attribute at 4)
class CCObject : public CGameObject
{
  public:
    virtual void slot29();

    virtual void slot30();

    virtual void slot31();

    virtual void slot32();

    virtual void slot33();

    virtual void slot34();

    virtual void slot35();

    virtual void slot36();

    virtual void slot37();

    virtual void slot38();

    virtual void slot39();

    virtual int GetArea();

    virtual void slot41();

    virtual void slot42();

    virtual void slot43();

    virtual void slot44();

    virtual void slot45();

    virtual void slot46();

    virtual void slot47();

    virtual void slot48();

    virtual void slot49();

    virtual void slot50();

    virtual void slot51();

    virtual void slot52();

    virtual void slot53();

    virtual void slot54();

    virtual void slot55();

    virtual void slot56();

    virtual void slot57();

    virtual void slot58();

    virtual void slot59();

    virtual void slot60();

    virtual void slot61();

    virtual void slot62();

    virtual void slot63();

    virtual void slot64();

    virtual void slot65();

    virtual void slot66();

    virtual void slot67();

    virtual void slot68();

    virtual void slot69();

    virtual void slot70();

    virtual void slot71();

    virtual void slot72();

    virtual void slot73();

    virtual void slot74();

    virtual void slot75();

    virtual void slot76();

    virtual void slot77();

    virtual void slot78();

    virtual void slot79();

    virtual void slot80();

    virtual void slot81();

    virtual void slot82();

    virtual void slot83();

    virtual void slot84();

    virtual void slot85();

    virtual void slot86();

    virtual void slot87();

    virtual void slot88();

    virtual void slot89();

    virtual void slot90();

    virtual void slot91();

    virtual void slot92();

    virtual void slot93();

    virtual void slot94();

    virtual void slot95();

    virtual void slot96();

    virtual void slot97();

    virtual void slot98();

    virtual void slot99();

    virtual void slot100();

    virtual void slot101();

    virtual void slot102();

    virtual void slot103();

    virtual void slot104();

    virtual void slot105();

    virtual void slot106();

    virtual void slot107();

    virtual void slot108();

    virtual void slot109();

    virtual void slot110();

    virtual void slot111();

    virtual void slot112();

    virtual void slot113();

    virtual void slot114();

    virtual void slot115();

    virtual int IsDead();

    int pad0[(0x70 - 0x18) / 4];
    int effects;
    int pad1[(0x120 - 0x74) / 4];
    Math::Vector4f position;
    Math::Vector4f orientation;
    int pad2[(0x1b0 - 0x140) / 4];
    Math::Vector4f ground;
    int pad3[(0xa30 - 0x1c0) / 4];

    void RefreshGroundCache();
    unsigned char IsRootMotionClipHeld();
    void SetOrientation(const __m128 *);
    void UpdateMovement(float);
};

class CCCreature : public CCObject
{
  public:
    MovementController movementController;
    void DropWalk();
    bool IsControlled();
    void UpdateController(float, MovementUpdate *);
    void UpdateMovement(float);
};

// FUNCTION: 0x006BB890

void CCCreature::UpdateMovement(float dt)
{

    if (!IsDead())
    {

        int ms = (int)(dt * 1000.0);

        MovementController *mc = &movementController;

        MovementPath *path = mc->path;

        if (path->inTheWayState == 4)
        {

            if (path->inTheWayTimerMs > 0)
            {
                path->inTheWayTimerMs -= ms;
                if (mc->state)
                    DropWalk();
            }

            else
                path->inTheWayState = 2;
        }
        else if (path->inTheWayState == 3)
        {

            if (path->inTheWayTimerMs > 0)
                path->inTheWayTimerMs -= ms;

            else
                path->inTheWayState = 0;
        }

        if (mc->IsMoving())
        {

            MovementUpdate u;
            u.milliseconds = ms;

            u.area = GetArea();
            *(__m128 *)&u.position = *(__m128 *)&position;
            *(__m128 *)&u.direction = *(__m128 *)&orientation;
            u.direction.z = 0.0;

            {
                __declspec(align(16)) Math::Vector4f tmp;
                *(__m128 *)&u.direction = *(__m128 *)Vector3::Normalized((Vector3 *)&tmp, (Vector3 *)&u.direction);
            }

            RefreshGroundCache();
            unsigned targetId = mc->moveTargetId;
            *(__m128 *)&u.ground = *(__m128 *)&ground;
            u.target = g_clientExoApp->GetObjectById(targetId);

            if (mc->Update(&u))
            {

                if (IsControlled() && mc->GetPathPointCount() > 0 && !mc->driven)
                {

                    CameraMovementState *camera = (CameraMovementState *)g_clientExoApp->GetCamera();

                    if (camera && !camera->flag && !camera->IsFloatAt0x4_NotNegative())
                        camera->value = 0.5f;
                }

                if (!IsRootMotionClipHeld())
                {
                    UpdateController(dt, &u);
                    SetOrientation((const __m128 *)&u.direction);
                }

                else if (((SEffectsHolder *)&effects)->GetAnimation())
                {

                    AnimBase *anim = (AnimBase *)((SEffectsHolder *)&effects)->GetAnimation();

                    RootMotion *root = &anim->rootMotion;

                    if (root->clip && !root->clip->HasGobYaw())
                    {

                        __declspec(align(16)) Vector3 v;
                        v.x = orientation.x;
                        v.y = orientation.y;
                        v.z = orientation.z;

                        float a = Vector3::ToAngle(v);
                        float b = Vector3::Elevation(&v);

                        float c = Vector3::ToAngle(*(Vector3 *)&u.direction);
                        float d = Vector3::Elevation((Vector3 *)&u.direction);

                        __declspec(align(16)) Math::Vector4f q;
                        Quaternion::FromYawPitchRoll((Quaternion *)&q, c - a, d - b, 0.0f);
                        root->AddRotation(&q);
                    }
                }
            }
            else if (IsControlled())
            {
                CameraMovementState *camera = (CameraMovementState *)g_clientExoApp->GetCamera();
                if (camera)
                {
                    camera->flag = false;
                    camera->value = -1.0f;
                }
            }
        }
    }

    CCObject::UpdateMovement(dt);
}
