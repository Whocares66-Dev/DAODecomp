#include "PCH/AnimationPCH.h"
#include "Quaternion.h"
#include "AnimBase.h"
#include "LookAt.h"

#include <new>

// FUNCTION: 0x007F53C0
float PartLookAtController::NormalizedToClipTime(float u)
{
    return sweepLength * u + 1.0f / 30.0f;
}

static inline const LookAt::PartConfig *PartConfigFor(PartLookAtController *p)
{
    return static_cast<const LookAt::PartConfig *>(p->settings);
}

static inline void AssignIdentity(Quaternion &rotation)
{
    const Quaternion *identity = Quaternion::UnitW();
    rotation.x = identity->x;
    rotation.y = identity->y;
    rotation.z = identity->z;
    rotation.w = identity->w;
}

static inline float TurnLimit(const LookAt::PartConfig *config, const Math::Vector4f &axis, const float *yawAxis)
{
    float blend = fabs(axis.x * yawAxis[0] + axis.y * yawAxis[1] + axis.z * yawAxis[2]);
    return (1.0f - blend) * config->maxAllowedPitch + config->maxAllowedYaw * blend;
}

// FUNCTION: 0x007F53E0
void PartLookAtController::Update(float dt, Quaternion q, bool forceApply)
{
    static __declspec(align(16)) float s_yawAxis[4] = {0.0f, 0.0f, 1.0f, 0.0f};
    if (!hasClips)
    {
        AssignIdentity(rotation);
        return;
    }
    Math::Vector4f inputYAxis;
    Math::Vector4f inputNormal;
    Math::Vector4f identityYAxis;
    const Math::Vector4f *inputDirection = Vector3::Normalized(&inputNormal, q.GetYAxis(&inputYAxis));
    Math::Vector4f identityNormal;
    const Math::Vector4f *identityDirection =
        Vector3::Normalized(&identityNormal, Quaternion::UnitW()->GetYAxis(&identityYAxis));
    Math::Vector4f cross;
    cross.x = identityDirection->y * inputDirection->z - identityDirection->z * inputDirection->y;
    cross.y = identityDirection->z * inputDirection->x - identityDirection->x * inputDirection->z;
    cross.z = identityDirection->x * inputDirection->y - identityDirection->y * inputDirection->x;

    Math::Vector4f limitAxis;
    Vector3::Normalized(&limitAxis, &cross);
    float limit = TurnLimit(PartConfigFor(this), limitAxis, s_yawAxis);
    if (fabs(q.w) < cos(limit * 0.5f))
    {
        Quaternion &tmp = *new (&identityNormal) Quaternion;
        q = *tmp.FromAxisAngle(&limitAxis.x, limit);
        q = tmp.Quaternion::Quaternion(Quaternion::FromYawPitchRoll(Quaternion::Yaw(&q), Quaternion::Pitch(&q), 0.0f));
    }
    float dot = fabs(Math::VectorUA4f::Dot4(&rotation.x, &q.x));
    const LookAt::PartConfig *speedConfig = PartConfigFor(this);
    float frac = 1.0f - (dot - speedConfig->fastCos) / (speedConfig->slowCos - speedConfig->fastCos);
    frac = min(max(frac, 0.0f), 1.0f);
    float newSpeed = (maxSpeed - minSpeed) * frac + minSpeed;
    if (speed > newSpeed)
        newSpeed = speed;
    speed = newSpeed;
    float angle = newSpeed * dt;
    Math::Vector4f stepAxis;
    if (angle > (3.1415927f / 2.0f) || cos(angle * 0.5f) <= dot)
    {
        rotation = q;
        speed = -1.0f;
    }
    else
    {
        Math::Vector4f stepCross;
        Quaternion &tmp = *new (&cross) Quaternion;
        tmp.FromAxisAngle(
            &Vector3::Normalized(
                 &stepAxis,
                 Vector3::Cross(&stepCross, Vector3::Normalized(&inputYAxis, rotation.GetYAxis(&inputNormal)),
                                Vector3::Normalized(&identityYAxis, q.GetYAxis(new (&identityNormal) Math::Vector4f))))
                 ->x,
            angle);
        rotation = *Quaternion::Multiply(new (&stepAxis) Quaternion, tmp, rotation);
        rotation.Normalize();
    }
    const double kRadiansPerDegree = 3.14159f / 180.0f;
    const double kDegreesPerRadian = 180.0f / 3.14159f;
    float yaw = Quaternion::Yaw(&rotation) * kRadiansPerDegree;
    float pitch = Quaternion::Pitch(&rotation) * kRadiansPerDegree;
    const LookAt::PartConfig *limits = PartConfigFor(this);
    yaw = min(max(yaw, limits->minAnimYaw), limits->maxAnimYaw);
    pitch = min(max(pitch, limits->minAnimPitch), limits->maxAnimPitch);
    Quaternion &result = *new (&stepAxis) Quaternion;
    rotation = result.Quaternion::Quaternion(
        Quaternion::FromYawPitchRoll(yaw * kDegreesPerRadian, pitch * kDegreesPerRadian, 0.0f));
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
    if (!forceApply && fabs(lastCentre - centre) < 0.0001 && fabs(lastUp - up) < 0.0001 &&
        fabs(lastDown - down) < 0.0001 && fabs(lastTime - time) < 0.0001)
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

static inline void StopPartClip(PartLookAtController *part, int LookAt::PartConfig::*row)
{
    part->host->StopAnimationById(static_cast<const LookAt::PartConfig *>(part->settings)->*row);
}

static inline void PlayPartClip(PartLookAtController *part, int LookAt::PartConfig::*row, float weight)
{
    part->host->PlayAnimationById(static_cast<const LookAt::PartConfig *>(part->settings)->*row, 0.0f, 0.0f, weight,
                                  -1.0f, 0, true);
}

// FUNCTION: 0x007F5A20
void PartLookAtController::StartClips()
{
    StopPartClip(this, &LookAt::PartConfig::centreRow);
    StopPartClip(this, &LookAt::PartConfig::upRow);
    StopPartClip(this, &LookAt::PartConfig::downRow);
    hasClips = host->HasAnimationById(static_cast<const LookAt::PartConfig *>(settings)->centreRow, L"");
    if (hasClips)
    {
        const int lengthMs = host->GetNodeLengthById(static_cast<const LookAt::PartConfig *>(settings)->centreRow);
        sweepLength = lengthMs * 0.001f - 1.0f / 30.0f;
        PlayPartClip(this, &LookAt::PartConfig::centreRow, 1.0f);
        PlayPartClip(this, &LookAt::PartConfig::upRow, 0.0f);
        PlayPartClip(this, &LookAt::PartConfig::downRow, 0.0f);
        // Update takes the four rotation components as a single x86 stack argument.
        Update(0.0f, rotation, true);
    }
}

// FUNCTION: 0x007F5BC0
PartLookAtController::PartLookAtController(void *partSettings, AnimBase *owner)
    : settings(partSettings), minSpeed(0.0f), maxSpeed(0.0f), speed(-1.0f), host(owner), hasClips(false),
      sweepLength(0.0f), rotation(0.0f, 0.0f, 0.0f, 1.0f)
{
    speedMultiplier = 1.0f;
    lastCentre = 0.0f;
    lastUp = 0.0f;
    lastDown = 0.0f;
    lastTime = 0.0f;
    const LookAt::PartConfig *config = PartConfigFor(this);
    minSpeed = config->minSpeed;
    maxSpeed = config->maxSpeed;
    speed = -1.0f;
    if (host)
    {
        StartClips();
    }
}
