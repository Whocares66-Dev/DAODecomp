#pragma once
// OC3Ent::Face::FxActorInstance: plays animations on an actor; 0x48 bytes. Two virtuals of its own (slots 4 and 5).
#include "OC3Ent/Face/FxNamedObject.h"
#include "OC3Ent/Face/FxName.h"

namespace OC3Ent {
namespace Face {
class FxActorInstance : public FxNamedObject {
public:
    FxActorInstance(void* actor);  // 0x00A0C6C0
    virtual ~FxActorInstance();  // 0x00A0C5C0
    virtual void vf10();
    virtual void vf14();
    void SetActor(void* actor);  // 0x00A0C5E0
    bool PlayAnim(const FxName& animation, const FxName& group, bool flag);  // 0x00A0C0A0
    void PlayAnimAt(const FxName& group, const FxName& animation, float time);  // 0x00A0C370
    void StopAnim();  // 0x00A0B990
    int Tick(double time, float position);  // 0x00A0BAF0

    int unk8;  // +0x8
    int unkC;  // +0xC
    // +0x10..+0x37: a 0x28-byte playback record (constructor 0x00A0B820, destructor 0x00A0B930) whose first two words
    // are FxNames (0x00A08BA0 at +0x10 and +0x14). FxActor::UnmountAnimSet 0x00A0B1D0 compares +0x10 with the
    // anim group's name.
    FxName animGroupName;  // +0x10
    FxName name14;  // +0x14
    char pad_0018[0x1C];  // +0x18 unproven
    int state;  // +0x34
    char buf[0xC];  // +0x38 the ActorBuf
    bool unk44;  // +0x44 constructor 0x00A0C6C0 stores byte 0 at 0x00A0C720; passed by address to Update in Tick 0x00A0BAF0
    char pad_0045[3];  // the allocation pushes 0x48 (trace of the constructor's callers)
};
}
}

typedef char FxActorInstance_size[sizeof(OC3Ent::Face::FxActorInstance) == 0x48 ? 1 : -1];
