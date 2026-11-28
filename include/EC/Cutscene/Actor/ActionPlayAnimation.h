#pragma once
// EC::Cutscene::Actor::ActionPlayAnimation: a cutscene action that plays a clip
// on the actor's model and applies the clip's root motion (GAD) step by step.
// Members from the matched methods; the rest is padding.
#include "EC/Cutscene/Actor/Action.h"
#include "FixedArray.h"
#include "WStringArray.h"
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
    std::wstring name44;     // +0x44
    float unk60;
    float unk64;
    unsigned char unk68;
    char pad69[3];
    float unk6C;
    FixedArray<double> arr70; // +0x70 emitter times (freed inline by the destructor 0x007D95C0)
    WStringArray arr78;       // +0x78 emitter names
    unsigned char flag80;     // +0x80
    unsigned char flag81;     // +0x81
    unsigned char flag82;     // +0x82
    unsigned char flag83;     // +0x83
    bool unk84;               // +0x84 set after applying extended root motion
    char pad85[11];
    __m128 gad;         // +0x90
    float unkA0;        // +0xA0
    float unkA4;        // +0xA4
    float unkA8;        // +0xA8
    float unkAC;        // +0xAC
    char pad_00B0[0x4]; // +0xB0 unproven
    unsigned int unkB4; // +0xB4
    unsigned int unkB8; // +0xB8
    unsigned int unkBC; // +0xBC
    unsigned int unkC0; // +0xC0
    void *unkC4;        // sample data read by Gff4::ReadFloat
    int unkC8;          // byte offset of the sample list
};
} // namespace Cutscene
} // namespace EC
typedef char
    EC__Cutscene__ActionPlayAnimation_gad[offsetof(EC::Cutscene::Actor::ActionPlayAnimation, gad) == 0x90 ? 1 : -1];
typedef char
    ActionPlayAnimation_sampleOffset[offsetof(EC::Cutscene::Actor::ActionPlayAnimation, unkC8) == 0xC8 ? 1 : -1];
