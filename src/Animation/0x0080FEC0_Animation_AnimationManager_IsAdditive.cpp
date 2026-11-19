namespace Multithreading {
class SynchSafePointer {
public:
    void* target;
    int unk4;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

class ResourceHandle : public Multithreading::SynchSafePointer {
public:
    void operator=(Multithreading::SynchSafePointer& other);
    void* GetDword_0x0();
};

namespace Animation {
class ModelAnimation {
public:
    void Load();
    int pad0[11];
    unsigned char unk2c;
    unsigned char unk2d;
};

class IAnimationManager {
public:
};

class AnimationManager : public IAnimationManager {
public:
    virtual ~AnimationManager();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void Update(double now);
    virtual double GetTime(bool game);
    virtual double GetFrameDelta(bool game);
    virtual void SetPaused(unsigned char paused);
    virtual void SetTimeScale(double scale);
    virtual void* GetTree(void* out, void* name);
    virtual void* GetAnimation(void* out, void* name);
    virtual ResourceHandle FindAnimation(void* name);
    virtual void* FindTree(void* out, void* name);
    virtual void* CreateTreeFromXml(void* out, void* xml, unsigned int size);
    virtual void ListTreeClips(void* treeName, void* nodeNames, void* clipNames);
    virtual void* PopEvent(unsigned char which);
    virtual void AddEvent(void* event, unsigned char targets);
    virtual void TakeEventsFor(int owner, void* out, unsigned char which);
    virtual void ClearEvents(unsigned char which);
    virtual float GetAnimationLength(void* name);
    virtual unsigned char IsAdditive(void* clipName);
    virtual unsigned char IsOverride(void* clipName);
    virtual double GetEventTime(void* clipName, int eventId);
    virtual void FlushCache();
    virtual void PurgeReleased();
    virtual void RegisterAnimation(void* clipHandle, void* name);
    virtual void RegisterTree(void* handle, void* name);
    virtual Multithreading::SynchSafePointer LoadAnimation(void* name);
};
}

// FUNCTION: 0x0080FEC0
unsigned char Animation::AnimationManager::IsAdditive(void* clipName)
{
    ResourceHandle local = this->FindAnimation(clipName);
    if (local.target == 0) {
        local = this->LoadAnimation(clipName);
    }
    if (local.target != 0) {
        Animation::ModelAnimation* m = (Animation::ModelAnimation*)local.GetDword_0x0();
        m->Load();
        return m->unk2d;
    }
    return 0;
}
