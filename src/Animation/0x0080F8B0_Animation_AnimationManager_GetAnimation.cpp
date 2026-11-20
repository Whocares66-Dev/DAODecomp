namespace Multithreading {
class SynchSafePointer {
public:
    SynchSafePointer() {}
    SynchSafePointer(const SynchSafePointer& other);
    ~SynchSafePointer();
    void* target;
    int unk4;
};
}
namespace Animation {
class AnimationManager {
public:
    virtual ~AnimationManager();
    virtual void GetMemoryFootprint(int*, int*);
    virtual void Update(double);
    virtual double GetTime(bool);
    virtual double GetFrameDelta(bool);
    virtual void SetPaused(unsigned char);
    virtual void SetTimeScale(double);
    virtual void* GetTree(void*, void*);
    virtual Multithreading::SynchSafePointer GetAnimation(void* name);
    virtual Multithreading::SynchSafePointer FindAnimation(void* name);
    virtual void* FindTree(void*, void*);
    virtual void* CreateTreeFromXml(void*, void*, unsigned int);
    virtual void ListTreeClips(void*, void*, void*);
    virtual void* PopEvent(unsigned char);
    virtual void AddEvent(void*, unsigned char);
    virtual void TakeEventsFor(int, void*, void*);
    virtual void ClearEvents(unsigned char);
    virtual float GetAnimationLength(void*);
    virtual unsigned char IsAdditive(void*);
    virtual unsigned char IsOverride(void*);
    virtual double GetEventTime(void*, int);
    virtual int FlushCache();
    virtual void PurgeReleased();
    virtual void RegisterAnimation(void*, void*);
    virtual void RegisterTree(void*, void*);
    virtual Multithreading::SynchSafePointer LoadAnimation(void* name);
};
}
// FUNCTION: 0x0080F8B0
Multithreading::SynchSafePointer Animation::AnimationManager::GetAnimation(void* name)
{
    Multithreading::SynchSafePointer local = this->FindAnimation(name);
    if (local.target != 0) {
        return local;
    }
    return this->LoadAnimation(name);
}
