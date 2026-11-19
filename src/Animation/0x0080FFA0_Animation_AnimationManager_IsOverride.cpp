namespace Multithreading {
class SynchSafePointer {
public:
    int unk0;
    int unk4;
    void Release();
    ~SynchSafePointer() {
        this->Release();
    }
};
}

class ResourceHandle {
public:
    void* target;
    int pad4;
    void operator=(const Multithreading::SynchSafePointer& p);
    ~ResourceHandle() {
        ((Multithreading::SynchSafePointer*)this)->Release();
    }
};

class Stub {
public:
    void* GetDword_0x0();
};

namespace Animation {
class ModelAnimation {
public:
    void Load();
    int pad0[0x2c / 4];
    unsigned char unk2C;
};

class IAnimationManager {
public:
};

class AnimationManager : public IAnimationManager {
public:
    int pad0[0x68 / 4];
    double unk68;
    double time70;
    double time78;
    double frameDelta80;
    double frameDelta88;
    int pad1[1];
    unsigned char unk94;
    unsigned char unk95;
    unsigned char unk96;
    unsigned char unk97;
    double unk98;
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

// FUNCTION: 0x0080FFA0
unsigned char Animation::AnimationManager::IsOverride(void* clipName)
{
    ResourceHandle h = this->FindAnimation(clipName);
    if (h.target == 0) {
        h = this->LoadAnimation(clipName);
    }
    if (h.target != 0) {
        Animation::ModelAnimation* m = (Animation::ModelAnimation*)((Stub*)&h)->GetDword_0x0();
        m->Load();
        return m->unk2C;
    }
    return 0;
}
