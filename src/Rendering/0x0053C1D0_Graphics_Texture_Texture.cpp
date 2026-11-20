namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    int pad[8];
};

class SynchSafePointerListBase {
public:
    SynchSafePointerListBase();
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced();
    int strongCount;
    int pad[2];
};

template <class T>
class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    ~SynchSafePointerList();
};
}

namespace Graphics {
class NativeTexture;
// Memory footprint interface.
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int*, int*) = 0;
};

class Texture : public Multithreading::SynchSafePointerList<Texture>, public IMemoryFootprint, public virtual Multithreading::SynchSafePointerListBase {
public:
    Texture();
    virtual ~Texture();
    virtual void GetMemoryFootprint(int* first, int* second);
    virtual void CollectResourceFootprint(int arg);

    bool ownsNative;
    Graphics::NativeTexture* nativeTexture;
    void* overrideTexture;
    Multithreading::Mutex mutex14;
};
}

// FUNCTION: 0x0053C1D0
Graphics::Texture::Texture()
    : Multithreading::SynchSafePointerList<Graphics::Texture>(), mutex14(true, 0)
{
    nativeTexture = 0;
    overrideTexture = 0;
    ownsNative = true;
}


