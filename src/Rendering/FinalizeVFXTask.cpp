#include "../../include/FinalizeVFXTask.h"
#include "TwoDimArrayCache.h"  // verified class header (tools/adopt.py)

class VisualEffectCache : public TwoDimArrayCache {
public:
    class VisualEffectEntry : public TwoDimArrayCache::Entry {
    public:
        VisualEffectEntry();
        char pad0C[0xb8];
    };
    virtual VisualEffectEntry* CreateEntry();
};

extern VisualEffectCache g_visualEffectCache;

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

// From src/Rendering/0x0079ED50_FinalizeVFXTask_Execute.cpp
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

FinalizeVFXTask* CreateFinalizeVFXTaskForVtable() { return new FinalizeVFXTask; }

