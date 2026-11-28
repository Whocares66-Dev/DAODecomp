#include "AnimBase.h"
#include "PartLookAtController.h"
#include "LookAt.h"

extern double g_secondsPerAnimationFrame;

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
