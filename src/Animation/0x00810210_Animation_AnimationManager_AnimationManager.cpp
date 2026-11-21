namespace Stub {
class Stub {
public:
    void Destroy_Map_WString_0xC_Handle_0x28();
};
}

namespace Multithreading {
class SynchSafePointer {
public:
    int a;
    int b;
    SynchSafePointer(void* object);
    SynchSafePointer(const SynchSafePointer& o) : a(o.a), b(o.b) {}
};

class Mutex {
public:
    int pad0[8];
    Mutex(bool recursive, int unused);
    ~Mutex();
};
}

namespace Core {
template<class T> class ListQueue {
public:
    int pad0[4];
    ListQueue(int unused);
    ~ListQueue() throw();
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
class Obj90 {
public:
    virtual void vf00(int flag);
};

class MapB {
public:
    int pad0[0x30 / 4];
    MapB(Multithreading::SynchSafePointer p);
    ~MapB() { ((Stub::Stub*)this)->Destroy_Map_WString_0xC_Handle_0x28(); }
};

class MapA {
public:
    int pad0[0x34 / 4];
    MapA(Multithreading::SynchSafePointer p);
    ~MapA() { ((Stub::Stub*)this)->Destroy_Map_WString_0xC_Handle_0x28(); }
};

class IAnimationManager {
public:
};

class AnimationManager : public IAnimationManager, public Graphics::IMemoryFootprint {
public:
    MapB mapB4;
    MapA mapA34;
    double unk68;
    double time70;
    double time78;
    double frameDelta80;
    double frameDelta88;
    Obj90* unk90;
    unsigned char unk94;
    unsigned char unk95;
    unsigned char unk96;
    unsigned char unk97;
    double unk98;
    Core::ListQueue<void*> listA0;
    Core::ListQueue<void*> listB0;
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
    virtual void* GetTree(void* out, void* name);
    virtual void* GetAnimation(void* out, void* name);
    virtual void* FindAnimation(void* out, void* name);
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
    virtual void* LoadAnimation(void* out, void* name);
};
}

// FUNCTION: 0x00810210
Animation::AnimationManager::AnimationManager()
    : mapB4(Multithreading::SynchSafePointer(0)),
      mapA34(Multithreading::SynchSafePointer(0)),
      unk90(0),
      listA0(0),
      listB0(0),
      mutexC0(true, 6),
      mutexE0(true, 6)
{
    time70 = 0.0;
    unk94 = 0;
    time78 = 0.0;
    unk68 = 0.0;
    unk98 = 1.0;
}

