#include "AnimBase.h"
#include "PartLookAtController.h"
#include "LookAt.h"
#include "Math/VectorUA4f.h"
#include <math.h>
#include "dao_vc8_intrin.h"

extern const double g_secondsPerAnimationFrame = 0.033333335f;

static __forceinline bool HasClip(PartLookAtController &part, const ECBase::ECString &name)
{
    return part.host->HasAnimationById(static_cast<const LookAt::PartConfig *>(part.settings)->centreRow,
                                       const_cast<ECBase::ECString *>(&name));
}

// From src/Animation/0x0069FC90_PartLookAtController_PartLookAtController.cpp
// FUNCTION: 0x0069FC90 PartLookAtController::~PartLookAtController
#pragma inline_depth(0)
void dao_emit_PartLookAtController_dtor(PartLookAtController *p)
{
    p->PartLookAtController::~PartLookAtController();
}
#pragma inline_depth()

// From src/Animation/0x007F53C0_PartLookAtController_NormalizedToClipTime.cpp
// FUNCTION: 0x007F53C0
float PartLookAtController::NormalizedToClipTime(float u)
{
    return sweepLength * u + g_secondsPerAnimationFrame;
}

// FUNCTION: 0x007F5A20
void PartLookAtController::StartClips()
{
    host->StopAnimationById(static_cast<const LookAt::PartConfig *>(settings)->centreRow);
    host->StopAnimationById(static_cast<const LookAt::PartConfig *>(settings)->upRow);
    host->StopAnimationById(static_cast<const LookAt::PartConfig *>(settings)->downRow);
    {
        hasClips = HasClip(*this, L"");
    }
    if (hasClips)
    {
        int len = host->GetNodeLengthById(static_cast<const LookAt::PartConfig *>(settings)->centreRow);
        sweepLength = len * 0.0010000000474974513 - g_secondsPerAnimationFrame;
        host->PlayAnimationById(static_cast<const LookAt::PartConfig *>(settings)->centreRow, 0.0, 0.0, 1.0, -1.0f, 0,
                                true);
        host->PlayAnimationById(static_cast<const LookAt::PartConfig *>(settings)->upRow, 0.0, 0.0, 0.0, -1.0f, 0,
                                true);
        host->PlayAnimationById(static_cast<const LookAt::PartConfig *>(settings)->downRow, 0.0, 0.0, 0.0, -1.0f, 0,
                                true);
        // Update takes the four rotation components as a single x86 stack argument.
        typedef void (PartLookAtController::*UpdateWithRotation)(float, Quaternion, bool);
        const UpdateWithRotation update = reinterpret_cast<UpdateWithRotation>(&PartLookAtController::Update);
        (this->*update)(0.0f, rotation, true);
    }
}

// FUNCTION: 0x007F5BC0
PartLookAtController::PartLookAtController(void *partSettings, void *owner)
    : settings(partSettings), minSpeed(0.0f), maxSpeed(0.0f), speed(-1.0f), host(static_cast<AnimBase *>(owner)),
      hasClips(false), sweepLength(0.0f), rotation(0.0f, 0.0f, 0.0f, 1.0f)
{
    speedMultiplier = 1.0f;
    lastCentre = 0.0f;
    lastUp = 0.0f;
    lastDown = 0.0f;
    lastTime = 0.0f;
    const LookAt::PartConfig *config = static_cast<const LookAt::PartConfig *>(settings);
    minSpeed = config->minSpeed;
    maxSpeed = config->maxSpeed;
    speed = -1.0f;
    if (host)
    {
        StartClips();
    }
}

static __forceinline const LookAt::PartConfig *PartConfigFor(PartLookAtController *p)
{
    return static_cast<const LookAt::PartConfig *>(p->settings);
}

static __forceinline void AssignIdentity(Quaternion &rotation)
{
    const Math::VectorUA4f *identity = Math::VectorUA4f::UnitW();
    rotation.x = identity->x;
    rotation.y = identity->y;
    rotation.z = identity->z;
    rotation.w = identity->w;
}

// FUNCTION: 0x007F53E0
void PartLookAtController::Update(float dt, Quaternion q, bool forceApply)
{
    static float s_yawAxis[3] = {0.0f, 0.0f, 1.0f};
    if (!hasClips)
    {
        AssignIdentity(rotation);
        return;
    }
    struct
    {
        __declspec(align(16)) Vector3 cross;
        __declspec(align(16)) Vector3 axis;
        __declspec(align(16)) Vector3 identityNormal;
        __declspec(align(16)) Vector3 stepAxis;
        __declspec(align(16)) Vector3 identityYAxis;
        __declspec(align(16)) Vector3 inputYAxis;
        __declspec(align(16)) Vector3 inputNormal;
        __declspec(align(16)) Vector3 stepCross;
    } work;
    {
        typedef Vector3 *(Quaternion::*GetYAxisRetFn)(Vector3 *);
        Vector3 &axis = work.axis;
        Vector3 *inputDirection = Vector3::Normalized(
            &work.inputNormal, (q.*reinterpret_cast<GetYAxisRetFn>(static_cast<void (Quaternion::*)(float *)>(
                                       &Quaternion::GetYAxis)))(&work.inputYAxis));
        Vector3 *identityDirection = Vector3::Normalized(
            &work.identityNormal, (((Quaternion *)Math::VectorUA4f::UnitW())
                                       ->*reinterpret_cast<GetYAxisRetFn>(static_cast<void (Quaternion::*)(float *)>(
                                              &Quaternion::GetYAxis)))(&work.identityYAxis));
        Vector3 &cross = work.cross;
        cross.x = identityDirection->y * inputDirection->z - identityDirection->z * inputDirection->y;
        cross.y = identityDirection->z * inputDirection->x - identityDirection->x * inputDirection->z;
        cross.z = identityDirection->x * inputDirection->y - identityDirection->y * inputDirection->x;
        Vector3::Normalized(&axis, &cross);
        float blend = (float)fabs(axis.x * s_yawAxis[0] + axis.y * s_yawAxis[1] + axis.z * s_yawAxis[2]);
        float limit =
            (1.0f - blend) * PartConfigFor(this)->maxAllowedPitch + PartConfigFor(this)->maxAllowedYaw * blend;
        if ((float)fabs(q.w) < (float)cos((float)(limit * 0.5)))
        {
            Quaternion &tmp = *(Quaternion *)&work.identityNormal;
            q = *tmp.FromAxisAngle(&axis.x, limit);
            q = *Quaternion::FromYawPitchRoll(&tmp, Quaternion::Yaw(&q), Quaternion::Pitch(&q), 0.0f);
        }
    }
    float dot = (float)fabs(Math::VectorUA4f::Dot4(&rotation.x, &q.x));
    float frac =
        1.0f - (dot - PartConfigFor(this)->fastCos) / (PartConfigFor(this)->slowCos - PartConfigFor(this)->fastCos);
    if (frac > 0.0f)
    {
        if (frac < 1.0f)
        {
            _ReadWriteBarrier();
        }
        else
        {
            frac = 1.0f;
        }
    }
    else
    {
        frac = 0.0f;
    }
    float newSpeed = (maxSpeed - minSpeed) * frac + minSpeed;
    if (speed > newSpeed)
        newSpeed = speed;
    speed = newSpeed;
    float angle = newSpeed * dt;
    if (angle > 1.5707963705062866 || (float)cos((float)(angle * 0.5)) <= dot)
    {
        rotation = q;
        speed = -1.0f;
    }
    else
    {
        typedef Vector3 *(Quaternion::*GetYAxisRetFn)(Vector3 *);
        Quaternion &tmp = *(Quaternion *)&work.cross;
        tmp.FromAxisAngle(
            &Vector3::Normalized(
                 &work.stepAxis,
                 Vector3::Cross(
                     &work.stepCross,
                     Vector3::Normalized(
                         &work.inputYAxis,
                         (rotation.*reinterpret_cast<GetYAxisRetFn>(static_cast<void (Quaternion::*)(float *)>(
                                        &Quaternion::GetYAxis)))(&work.inputNormal)),
                     Vector3::Normalized(&work.identityYAxis,
                                         (q.*reinterpret_cast<GetYAxisRetFn>(static_cast<void (Quaternion::*)(float *)>(
                                                 &Quaternion::GetYAxis)))(&work.identityNormal))))
                 ->x,
            angle);
        rotation = *Quaternion::Multiply((Quaternion *)&work.stepAxis, tmp, rotation);
        rotation.Normalize();
    }
    float yaw = (float)(Quaternion::Yaw(&rotation) * 0.017453279346227646);
    float pitch = (float)(Quaternion::Pitch(&rotation) * 0.017453279346227646);
    yaw = (yaw > PartConfigFor(this)->minAnimYaw ? yaw : PartConfigFor(this)->minAnimYaw) <
                  PartConfigFor(this)->maxAnimYaw
              ? (yaw > PartConfigFor(this)->minAnimYaw ? yaw : PartConfigFor(this)->minAnimYaw)
              : PartConfigFor(this)->maxAnimYaw;
    pitch = (pitch > PartConfigFor(this)->minAnimPitch ? pitch : PartConfigFor(this)->minAnimPitch) <
                    PartConfigFor(this)->maxAnimPitch
                ? (pitch > PartConfigFor(this)->minAnimPitch ? pitch : PartConfigFor(this)->minAnimPitch)
                : PartConfigFor(this)->maxAnimPitch;
    rotation = *Quaternion::FromYawPitchRoll((Quaternion *)&work.stepAxis, (float)(yaw * 57.29582595825195),
                                             (float)(pitch * 57.29582595825195), 0.0f);
    const LookAt::PartConfig *config = PartConfigFor(this);
    float up = 0;
    float centre;
    float down = 0;
    if (pitch > 0)
    {
        up = pitch / config->maxAnimPitch;
        centre = 1.0f - up;
    }
    else
    {
        down = pitch / config->minAnimPitch;
        centre = 1.0f - down;
    }
    float time = NormalizedToClipTime((yaw - config->minAnimYaw) / (config->maxAnimYaw - config->minAnimYaw));
    if (!forceApply && (float)fabs((float)(lastCentre - centre)) < 0.0001 &&
        (float)fabs((float)(lastUp - up)) < 0.0001 && (float)fabs((float)(lastDown - down)) < 0.0001 &&
        (float)fabs((float)(lastTime - time)) < 0.0001)
        return;
    lastCentre = centre;
    lastUp = up;
    lastDown = down;
    lastTime = time;
    host->SetWeightById(config->centreRow, centre, -1.0f, 0);
    host->SetWeightById(PartConfigFor(this)->upRow, up, -1.0f, 0);
    host->SetWeightById(PartConfigFor(this)->downRow, down, -1.0f, 0);
    host->SetAnimationTimeById(PartConfigFor(this)->centreRow, time);
    host->SetAnimationTimeById(PartConfigFor(this)->upRow, time);
    host->SetAnimationTimeById(PartConfigFor(this)->downRow, time);
}
