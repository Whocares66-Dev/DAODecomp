#pragma once
// OC3Ent::Face::FxActorInstance: plays animations on an actor; 0x48 bytes. Two
// virtuals of its own (slots 4 and 5).
#include "OC3Ent/Face/FxNamedObject.h"
#include "OC3Ent/Face/FxName.h"
#include "OC3Ent/Face/FxArray.h"

namespace OC3Ent
{
namespace Face
{
class FxActor;
class FxAnim;
struct FxChannelNodeState;

// The playback constructor and destructor initialize and destroy the pair of
// names.
struct FxActorInstancePlaybackState
{
    FxActorInstancePlaybackState();  // 0x00A0B820
    ~FxActorInstancePlaybackState(); // 0x00A0B930
    FxName group;
    FxName animation;
    FxAnim *anim;
    double startTime;
    float position;
    float startOffset;
    bool started;
    bool ignoreNegativeTime;
    int state;
};

class FxActorInstance : public FxNamedObject
{
  public:
    FxActorInstance(void *actor); // 0x00A0C6C0
    virtual FxClass *vf00();      // 0x00A0C060
    virtual void vf04();          // 0x00A0C080
    virtual ~FxActorInstance();   // body 0x00A0BFC0, deleting 0x00A0C5C0
    virtual void Serialize(FxArchive &)
    {
    } // folded 0x00455850, slot 3
    virtual void vf10();
    virtual void vf14();
    void SetActor(void *actor); // 0x00A0C5E0
    bool PlayAnim(const FxName &animation, const FxName &group,
                  bool flag); // 0x00A0C0A0
    void PlayAnimAt(const FxName &group, const FxName &animation,
                    float time); // 0x00A0C370
    void SetChannelTiming(int mode, float toValue, float duration, int nextMode, float nextValue,
                          float nextDuration); // 0x00A0B9E0
    void StopAnim();                           // 0x00A0B990
    int Tick(double time, float position);     // 0x00A0BAF0

    __forceinline FxActor *GetActor() const
    {
        return actor;
    }

    FxActor *actor;                        // +0x08
    bool hasCurrentTimeNodes;              // +0x0C
    bool forceTick;                        // +0x0D
    FxActorInstancePlaybackState playback; // +0x10

    // Preserve direct reads in the facial animation player while the state is
    // grouped.
    __forceinline const int &GetPlaybackState() const
    {
        return playback.state;
    }
    __forceinline FxAnim *GetPlaybackAnimation() const
    {
        return playback.anim;
    }
    __declspec(property(get = GetPlaybackState)) int state;
    __declspec(property(get = GetPlaybackAnimation)) FxAnim *anim;
    FxArray<FxChannelNodeState> channels; // +0x38
    bool isNoWorkFrame;                   // +0x44 constructor 0x00A0C6C0 stores byte 0 at 0x00A0C720;
                                          // passed by address to Update in Tick 0x00A0BAF0
    char pad_0045[3];                     // the allocation pushes 0x48 (trace of the constructor's
                                          // callers)
};
} // namespace Face
} // namespace OC3Ent

typedef char FxActorInstancePlaybackState_size[sizeof(OC3Ent::Face::FxActorInstancePlaybackState) == 0x28 ? 1 : -1];

typedef char FxActorInstance_size[sizeof(OC3Ent::Face::FxActorInstance) == 0x48 ? 1 : -1];

// Free functions defined in FxActorInstance.cpp, declared here once for all users.
namespace OC3Ent
{
namespace Face
{
class FxClass;
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
FxClass * FUN_00A0B8A0();
} // namespace Face
} // namespace OC3Ent
