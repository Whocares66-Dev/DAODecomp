// Candidate for 0x00845020 TexManager::TextureManager::Shutdown.

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
void* GetSubmitDriver();
}

namespace TexManager {
class PendingLoads {
public:
    ~PendingLoads();
};

class TexturePool {
public:
    ~TexturePool();
};

class TextureManager : public Graphics::IMemoryFootprint {
public:
    virtual ~TextureManager();
    virtual void GetMemoryFootprint(int* a, int* b);
    int pad0[0x98 / 4];
    void* submitResource;
    TexturePool* texturePool;
    PendingLoads* pendingLoads;
    void Shutdown();
};
}

// FUNCTION: 0x00845020
void TexManager::TextureManager::Shutdown()
{
    PendingLoads* pl = pendingLoads;
    if (pl != 0) {
        delete pl;
    }
    TexturePool* tp = texturePool;
    pendingLoads = 0;
    if (tp != 0) {
        delete tp;
    }
    texturePool = 0;
    void* drv = Graphics::GetSubmitDriver();
    typedef void (__thiscall *Fn)(void*, void*);
    ((Fn)(*(void***)drv)[49])(drv, submitResource);
    submitResource = 0;
}
