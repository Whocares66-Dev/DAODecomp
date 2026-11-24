#pragma once

// Animation::AnimationManager, the engine's animation singleton (AnimationManager::Get 0x008107F0): 0x100 bytes,
// vftable 0x00B26584 (26 slots), a function-local static. Layout from the constructor 0x00810210 and the members that
// touch each field (dev/2026-11-24-cluster-AT.md lists every structs.csv row):
//   +0x04 animations  WStringMap<SynchSafePointer<ModelAnimation>> (0x30; constructed at 0x00810258 with a null
//                     SynchSafePointer, a by-value default)
//   +0x34 trees       WStringMap<SynchSafePointer<AnimationTree>> (0x30; 0x00810275)
//   +0x68 lastTime    double (Update 0x0080E280 reads and stores it)
//   +0x70 time70, +0x78 time78 (the two clocks GetTime 0x00810320 returns), +0x80/+0x88 their frame deltas
//   +0x90 unk90       owned object, deleted through its vftable slot 0 with 1 (0x00810360)
//   +0x94 paused byte, +0x98 timeScale double (1.0)
//   +0xA0/+0xB0 the two event queues (Core::ListQueue<void*>, fallback 0), +0xC0 the cache mutex, +0xE0 the event mutex
// Base IMemoryFootprint carries the vftable (the constructor's unwind funclet calls 0x00815870 on it).

#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/Mutex.h"
#include "Multithreading/SynchSafePointer.h"
#include "Core/ListQueue.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "WStringMap.h"

// The exe calls std::list<void*>::push_back out of line (AddEvent 0x0080EFF0).
template<> void std::list<void*>::push_back(void* const&);

namespace Animation {
class AnimationTree;
class ModelAnimation;

// How RegisterAnimation/RegisterTree 0x00810B50/0x00810C40 receive the handle: one pointer, passed by value in an
// aggregate the compiler keeps on the stack (the exe re-reads it at the assignment; a plain reference parameter is
// hoisted into a callee-saved register and the function grows by a push/pop pair).
template<class T> struct HandleArgument {
    const Multithreading::SynchSafePointer<T>* handle;
    __forceinline void AssignTo(Multithreading::SynchSafePointer<T>& destination) const { destination = *handle; }
};

class IAnimationManager {
public:
};

// The object at +0x90; only its deleting destructor is known (slot 0).
class Obj90 {
public:
    virtual void vf00(int flag);
};

class AnimationManager : public IAnimationManager, public Graphics::IMemoryFootprint {
public:
    WStringMap<Multithreading::SynchSafePointer<ModelAnimation> > animations;  // +0x04
    WStringMap<Multithreading::SynchSafePointer<AnimationTree> > trees;        // +0x34
    double lastTime;       // +0x68 (structs.csv unk68)
    double time70;
    double time78;
    double frameDelta80;
    double frameDelta88;
    Obj90* unk90;
    unsigned char paused;  // +0x94
    unsigned char unk95;
    unsigned char unk96;
    unsigned char unk97;
    double timeScale;      // +0x98
    Core::ListQueue<void*> listA0;  // +0xA0: events for bit 0 of ClearEvents/PopEvent/TakeEventsFor's selector
    Core::ListQueue<void*> listB0;  // +0xB0: bit 1
    Multithreading::Mutex mutexC0;
    Multithreading::Mutex mutexE0;

    AnimationManager();
    virtual ~AnimationManager();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void Update(double now);
    virtual double GetTime(bool game);
    virtual double GetFrameDelta(bool game);
    virtual void SetPaused(unsigned char paused);
    virtual void SetTimeScale(double scale);
    virtual Multithreading::SynchSafePointer<AnimationTree> GetTree(const ECBase::ECString& name);
    virtual Multithreading::SynchSafePointer<ModelAnimation> GetAnimation(const ECBase::ECString& name);
    virtual Multithreading::SynchSafePointer<ModelAnimation> FindAnimation(const ECBase::ECString& name);
    virtual Multithreading::SynchSafePointer<AnimationTree> FindTree(const ECBase::ECString& name);
    virtual Multithreading::SynchSafePointer<AnimationTree> CreateTreeFromXml(void* xml, unsigned int size);
    virtual bool ListTreeClips(const ECBase::ECString& treeName, void* nodeNames, void* clipNames);
    virtual void* PopEvent(unsigned char which);
    virtual void AddEvent(void* event, unsigned char targets);
    virtual void TakeEventsFor(int owner, ECBase::ECDynArray<void*>& out, void* which);  // which: bit 0 selects listA0 (the exe reuses the slot for the event cursor)
    virtual void ClearEvents(unsigned char which);
    virtual float GetAnimationLength(const ECBase::ECString& name);
    virtual unsigned char IsAdditive(const ECBase::ECString& clipName);
    virtual unsigned char IsOverride(const ECBase::ECString& clipName);
    virtual double GetEventTime(const ECBase::ECString& clipName, int eventId);
    virtual void FlushCache();
    virtual void PurgeReleased();
    virtual void RegisterAnimation(HandleArgument<ModelAnimation> clip, const ECBase::ECString& name);
    virtual void RegisterTree(HandleArgument<AnimationTree> tree, const ECBase::ECString& name);
    virtual Multithreading::SynchSafePointer<ModelAnimation> LoadAnimation(const ECBase::ECString& name);

    // 0x0080E2F0 (the address library's name): its ecx is one of the two queues, not the manager (ClearEvents 0x0080E3A0
    // passes this+0xA0 or this+0xB0): frees every event with operator delete, then clears the list.
    void DeleteEventList() throw();

    static AnimationManager* Get();  // 0x008107F0
};
}

// sizeof proven by the static instance's 0x00C396E0 guard layout and the constructor's last member (mutexE0 at +0xE0, 0x20).
typedef char AnimationManager_size_is_0x100[sizeof(Animation::AnimationManager) == 0x100 ? 1 : -1];
