namespace Multithreading {
class Mutex {
public:
    ~Mutex();
};

class SynchSafePointerListBase {
public:
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced();
    int strongCount;
};

template <class T>
class SynchSafePointerList {
public:
    ~SynchSafePointerList();
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class Texture : public Multithreading::SynchSafePointerList<Texture>, public IMemoryFootprint, public virtual Multithreading::SynchSafePointerListBase {
public:
    virtual ~Texture();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void CollectResourceFootprint();
    void ReleaseNative();
    bool ownsNative;
    bool pad9[3];
    void* nativeTexture;
    int padC;
    Multithreading::Mutex mutex14;
};
}

// FUNCTION: 0x0053C290
Graphics::Texture::~Texture()
{
    ReleaseNative();
}
