#pragma once
// EC::Cutscene::Actor::ActionPlayAnimation: a cutscene action that plays a clip
// on the actor's model and applies the clip's root motion (GAD) step by step.
// Members from the matched methods; the rest is padding.
#include "EC/Cutscene/Actor/Action.h"
#include "FixedArray.h"
#include "Quaternion.h"
#include "WStringArray.h"
#include "Math/Vector4f.h"
#include <xmmintrin.h>
#include <stddef.h>

namespace EC
{
namespace Cutscene
{
class __declspec(align(16)) Actor::ActionPlayAnimation : public Actor::Action
{
  public:
    ActionPlayAnimation(Gff4::StructReader *reader, Actor *actor); // 0x007DAD20
    virtual ~ActionPlayAnimation();                                // 0x007D95C0
    virtual void Update(float dt, float tLocal);                   // 0x007DB400
    virtual void Reset();
    void ApplyGadStep(float tLocal, float weight); // 0x007D92E0
    void AddExtendedGadAtEnd(float time);          // 0x007D9450
    void ResetAppliedGad();                        // 0x007CD360
    void RotateGadDelta(void *vec);                // 0x007D3C80
    void UndoAppliedGad();                         // 0x007D10B0

    ECBase::ECString name28; // +0x28
    ECBase::ECString name44; // +0x44
    float clipTimeScale;
    float clipTimeOffset;
    unsigned char isOverrideOrAdditive;
    char pad69[3];
    float sampledTimeScale;
    FixedArray<double> arr70;                      // +0x70 emitter times (freed inline by the destructor 0x007D95C0)
    WStringArray arr78;                            // +0x78 emitter names
    unsigned char appliesGad;                      // +0x80
    unsigned char blendsGad;                       // +0x81
    unsigned char extendsGadAtEnd;                 // +0x82
    unsigned char includeInExtendedGadOrientation; // +0x83
    bool extendedGadApplied;                       // +0x84
    char pad85[11];
    Math::Vector4f gad;                 // +0x90
    Quaternion appliedGadRotation;      // +0xA0
    char pad_00B0[0x4];                 // +0xB0 unproven
    char *gadPositionData;              // +0xB4
    unsigned int gadPositionListOffset; // +0xB8
    char *gadRotationData;              // +0xBC
    unsigned int gadRotationListOffset; // +0xC0
    void *clipTimeSampleData;           // +0xC4
    int clipTimeSampleListOffset;       // +0xC8
};
} // namespace Cutscene
} // namespace EC
typedef char
    EC__Cutscene__ActionPlayAnimation_gad[offsetof(EC::Cutscene::Actor::ActionPlayAnimation, gad) == 0x90 ? 1 : -1];
typedef char ActionPlayAnimation_sampleOffset
    [offsetof(EC::Cutscene::Actor::ActionPlayAnimation, clipTimeSampleListOffset) == 0xC8 ? 1 : -1];
