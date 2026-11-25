#pragma once
// OC3Ent::Face::FxActorInstance: plays animations on an actor; 0x44 bytes. Two virtuals of its own (slots 4 and 5).
#include "OC3Ent/Face/FxNamedObject.h"

namespace OC3Ent {
namespace Face {
class FxName;
class FxActorInstance : public FxNamedObject {
public:
    FxActorInstance(void* actor);  // 0x00A0C6C0
    virtual ~FxActorInstance();  // 0x00A0C5C0
    virtual void vf10();
    virtual void vf14();
    bool PlayAnim(const FxName& animation, const FxName& group, bool flag);  // 0x00A0C0A0
    void PlayAnimAt(const FxName& group, const FxName& animation, float time);  // 0x00A0C370
    void StopAnim();  // 0x00A0B990
    int Tick(double time, float position);  // 0x00A0BAF0

    int unk8;  // +0x8
    int unkC;  // +0xC
    char names[8];  // +0x10 an FxNameOwner
    char pad_0018[0x1C];  // +0x18 unproven
    int state;  // +0x34
    char buf[0xC];  // +0x38 the ActorBuf
};
}
}
