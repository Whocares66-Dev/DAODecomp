#pragma once

// Animation::AnimationManager, the engine's animation singleton
// (AnimationManager::Get 0x008107F0): 0x100 bytes, vftable 0x00B26584 (26
// slots), a function-local static. Layout from the constructor 0x00810210 and
// the members that touch each field (dev/2026-11-24-cluster-AT.md lists every
// structs.csv row):
//   +0x04 animations  WStringMap<SynchSafePointer<ModelAnimation>> (0x30;
//   constructed at 0x00810258 with a null
//                     SynchSafePointer, a by-value default)
//   +0x34 trees       WStringMap<SynchSafePointer<AnimationTree>> (0x30;
//   0x00810275) +0x68 lastTime    double (Update 0x0080E280 reads and stores
//   it) +0x70 pauseIndependentTime, +0x78 gameTime (the two clocks GetTime 0x00810320 returns),
//   +0x80/+0x88 their frame deltas +0x90 unk90       owned object, deleted
//   through its vftable slot 0 with 1 (0x00810360) +0x94 paused byte, +0x98
//   timeScale double (1.0) +0xA0/+0xB0 the two event queues
//   (Core::ListQueue<void*>, fallback 0), +0xC0 the cache mutex, +0xE0 the
//   event mutex
// Base IMemoryFootprint carries the vftable (the constructor's unwind funclet
// calls 0x00815870 on it).

#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/Mutex.h"
#include "Multithreading/SynchSafePointer.h"
#include "Core/ListQueue.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "WStringMap.h"

// The exe calls std::list<void*>::push_back out of line (AddEvent 0x0080EFF0).
template <> void std::list<void *>::push_back(void *const &);

class AnimationEvent;

namespace Animation
{
class AnimationTree;
class ModelAnimation;

// How RegisterAnimation/RegisterTree 0x00810B50/0x00810C40 receive the handle:
// one pointer, passed by value in an aggregate the compiler keeps on the stack
// (the exe re-reads it at the assignment; a plain reference parameter is
// hoisted into a callee-saved register and the function grows by a push/pop
// pair).
template <class T> struct HandleArgument
{
    const Multithreading::SynchSafePointer<T> *handle;
    __forceinline void AssignTo(Multithreading::SynchSafePointer<T> &destination) const
    {
        destination = *handle;
    }
};

// RTTI: IAnimationManager contains IMemoryFootprint, both at +0, and
// AnimationManager's one base chain is this
class IAnimationManager : public Graphics::IMemoryFootprint
{
  public:
};

class AnimationManager : public IAnimationManager
{
  public:
    WStringMap<Multithreading::SynchSafePointer<ModelAnimation> > animations; // +0x04
    WStringMap<Multithreading::SynchSafePointer<AnimationTree> > trees;       // +0x34
    double lastTime;                                                          // +0x68 (structs.csv unk68)
    double pauseIndependentTime;
    double gameTime;
    double pauseIndependentFrameDelta;
    double gameFrameDelta;
    Graphics::IMemoryFootprint *unk90;
    unsigned char paused; // +0x94
    unsigned char unk95;
    unsigned char unk96;
    unsigned char unk97;
    double timeScale;               // +0x98
    Core::ListQueue<void *> listA0; // +0xA0: events for bit 0 of ClearEvents/PopEvent/TakeEventsFor's
                                    // selector
    Core::ListQueue<void *> listB0; // +0xB0: bit 1
    Multithreading::Mutex mutexC0;
    Multithreading::Mutex mutexE0;

    AnimationManager();                                                                                   // 0x00810210
    virtual ~AnimationManager();                                                                          // 0x00810360
    virtual void GetMemoryFootprint(int *a, int *b);                                                      // 0x0080E6E0
    virtual void Update(double now);                                                                      // 0x0080E280
    virtual double GetTime(bool game);                                                                    // 0x00810320
    virtual double GetFrameDelta(bool game);                                                              // 0x00810340
    virtual void SetPaused(unsigned char paused);                                                         // 0x00810300
    virtual void SetTimeScale(double scale);                                                              // 0x00810310
    virtual Multithreading::SynchSafePointer<AnimationTree> GetTree(const ECBase::ECString &name);        // 0x0080F980
    virtual Multithreading::SynchSafePointer<ModelAnimation> GetAnimation(const ECBase::ECString &name);  // 0x0080F8B0
    virtual Multithreading::SynchSafePointer<ModelAnimation> FindAnimation(const ECBase::ECString &name); // 0x0080F780
    virtual Multithreading::SynchSafePointer<AnimationTree> FindTree(const ECBase::ECString &name);       // 0x0080F650
    virtual Multithreading::SynchSafePointer<AnimationTree> CreateTreeFromXml(void *xml,
                                                                              unsigned int size); // 0x0080FC50
    virtual bool ListTreeClips(const ECBase::ECString &treeName, void *nodeNames,
                               void *clipNames);               // 0x0080ECF0
    virtual void *PopEvent(unsigned char which);               // 0x0080E8C0
    virtual void AddEvent(void *event, unsigned char targets); // 0x0080EFF0
    virtual void TakeEventsFor(int owner, ECBase::ECDynArray<AnimationEvent *> &out,
                               void *which);                            // 0x0080F380; which: bit 0 selects listA0 (the
                                                                        // exe reuses the slot for the event cursor)
    virtual void ClearEvents(unsigned char which);                      // 0x0080E3A0
    virtual float GetAnimationLength(const ECBase::ECString &name);     // 0x0080FDF0
    virtual unsigned char IsAdditive(const ECBase::ECString &clipName); // 0x0080FEC0
    virtual unsigned char IsOverride(const ECBase::ECString &clipName); // 0x0080FFA0
    virtual double GetEventTime(const ECBase::ECString &clipName,
                                int eventId); // 0x0080E3F0
    virtual void FlushCache();                // 0x0080E2E0
    virtual void PurgeReleased();             // 0x0080F160
    virtual void RegisterAnimation(HandleArgument<ModelAnimation> clip,
                                   const ECBase::ECString &name); // 0x00810B50
    virtual void RegisterTree(HandleArgument<AnimationTree> tree,
                              const ECBase::ECString &name);                                              // 0x00810C40
    virtual Multithreading::SynchSafePointer<ModelAnimation> LoadAnimation(const ECBase::ECString &name); // 0x0080F4A0

    static AnimationManager *Get(); // 0x008107F0
};
} // namespace Animation

// sizeof proven by the static instance's 0x00C396E0 guard layout and the
// constructor's last member (mutexE0 at +0xE0, 0x20).
typedef char AnimationManager_size_is_0x100[sizeof(Animation::AnimationManager) == 0x100 ? 1 : -1];
