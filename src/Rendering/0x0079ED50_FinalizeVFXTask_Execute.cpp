namespace Multithreading {
class Task {
public:
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
};
}

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class TwoDimArrayCache {
public:
    void ReleaseReference(unsigned int key);
};
extern TwoDimArrayCache g_visualEffectCache;

namespace Core {
class VectorHolder {
public:
    template <class T> void VectorRemoveValue(const T& value);
};
}

class VfxManager {
public:
    static VfxManager* Get();
    void FinishPlacement(void** holder, unsigned int ownerId, bool loaded, unsigned int crustTarget);
    char pad0[0x54];
    Core::VectorHolder list54;
};

class EffectObj {
public:
    char pad0[4];
    SmartData::Attribute attr;
    char pad1[0x44c - 8];
    unsigned int cacheKey;
};

class FinalizeVFXTask : public Multithreading::Task {
public:
    virtual int Execute(float unused);
    char pad0[0x14];
    EffectObj* holder;
    unsigned int ownerId;
    bool loaded;
};

// FUNCTION: 0x0079ED50
int FinalizeVFXTask::Execute(float unused)
{
    void* local = this->holder->attr.Get();
    VfxManager::Get()->list54.VectorRemoveValue<void*>(local);
    g_visualEffectCache.ReleaseReference(this->holder->cacheKey);
    VfxManager::Get()->FinishPlacement((void**)&this->holder, this->ownerId, this->loaded, 0);
    delete this;
    return 3;
}
