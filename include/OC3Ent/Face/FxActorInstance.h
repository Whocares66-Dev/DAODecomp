#pragma once
// OC3Ent::Face::FxActorInstance: plays animations on an actor; 0x48 bytes. Two virtuals of its own (slots 4 and 5).
#include "OC3Ent/Face/FxNamedObject.h"
#include "OC3Ent/Face/FxName.h"
#include "OC3Ent/Face/FxArray.h"

namespace OC3Ent {
namespace Face {
class FxActor;
class FxAnim;
struct FxChannelNodeState;

class FxActorInstance : public FxNamedObject {
public:
    FxActorInstance(void* actor);  // 0x00A0C6C0
    virtual FxClass* vf00();  // 0x00A0C060
    virtual void vf04();  // 0x00A0C080
    virtual ~FxActorInstance();  // body 0x00A0BFC0, deleting 0x00A0C5C0
    virtual void vf10();
    virtual void vf14();
    void SetActor(void* actor);  // 0x00A0C5E0
    bool PlayAnim(const FxName& animation, const FxName& group, bool flag);  // 0x00A0C0A0
    void PlayAnimAt(const FxName& group, const FxName& animation, float time);  // 0x00A0C370
    void StopAnim();  // 0x00A0B990
    int Tick(double time, float position);  // 0x00A0BAF0

    FxActor* actor;  // +0x08
    bool unk0C;  // +0x0C
    bool unk0D;  // +0x0D
    FxName animGroupName;  // +0x10
    FxName name14;  // +0x14
    FxAnim* anim;  // +0x18
    double startTime;  // +0x20
    float position;  // +0x28
    float startOffset;  // +0x2C
    bool started;  // +0x30
    bool ignoreNegativeTime;  // +0x31
    int state;  // +0x34
    FxArray<FxChannelNodeState> channels;  // +0x38
    bool unk44;  // +0x44 constructor 0x00A0C6C0 stores byte 0 at 0x00A0C720; passed by address to Update in Tick 0x00A0BAF0
    char pad_0045[3];  // the allocation pushes 0x48 (trace of the constructor's callers)
};
}
}

typedef char FxActorInstance_size[sizeof(OC3Ent::Face::FxActorInstance) == 0x48 ? 1 : -1];
