#include <windows.h>

namespace Multithreading {
class SynchSafePointer {
public:
    int a;
    int b;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

class ResourceHandle {
public:
    void* target;
    int unk4;
    void operator=(const Multithreading::SynchSafePointer& p);
    void operator=(const ResourceHandle& p);
    ~ResourceHandle() { ((Multithreading::SynchSafePointer*)this)->Release(); }
};

namespace Stub {
class Folded {
public:
    int GetDword_0x0();
};
}

namespace Animation {
class ModelAnimation {
public:
    void Load();
    int pad0[2];
    float duration;
};

class IAnimationManager {
public:
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b);
};
}

namespace Animation {
class AnimationManager : public IAnimationManager, public Graphics::IMemoryFootprint {
public:
    AnimationManager();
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

// FUNCTION: 0x0080FDF0
float Animation::AnimationManager::GetAnimationLength(void* name)
{
    float result = -1.0f;
    ResourceHandle h = FindAnimation(name);
    if (h.target == 0) {
        h = LoadAnimation(name);
    }
    if (h.target != 0) {
        Animation::ModelAnimation* m = (Animation::ModelAnimation*)((Stub::Folded*)&h)->GetDword_0x0();
        m->Load();
        result = m->duration;
    }
    return result;
}
