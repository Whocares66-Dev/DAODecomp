#pragma once
namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    ~Mutex();
    bool Lock(int timeout);
    void Unlock();
    int pad[8];
};
class SynchSafePointerListBase {
public:
    SynchSafePointerListBase();
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced();
    int strongCount;
    int pad[12];
};
template <class T> class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    ~SynchSafePointerList();
};
}
namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int*, int*);
};
class NativeTexture;
class Texture : public Multithreading::SynchSafePointerList<Texture>, public IMemoryFootprint {
public:
    Texture();
    virtual ~Texture();
    virtual void GetMemoryFootprint(int* first, int* second);
    virtual void CollectResourceFootprint(int arg);
    int GetType();
    void BindToStage(int stage, void* driver);
    void LockMutex();
    bool Lock(void* a, void* b, void* c, void* d);
    bool Unlock();
    void UnlockMutex();
    void ReleaseNative();
    bool ownsNative;
    NativeTexture* nativeTexture;
    void* overrideTexture;
    Multithreading::Mutex mutex14;
};
}

