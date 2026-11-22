#include "../../include/FinalizeVFXTask.h"
#include "TwoDimArrayCache.h"  // verified class header (tools/adopt.py)
// The cache header carries an older base with the same object layout.
#define TwoDimArrayCache VisualEffectCacheBase
#include "VisualEffectCache.h"  // verified class header (tools/adopt.py)
#undef TwoDimArrayCache

// Keep the entry header's namespace-based declarations separate from the
// class-based cache declarations and the standard library already included.
namespace VisualEffectEntryDeclarations {
#include "VisualEffectCache/VisualEffectEntry.h"  // verified class header (tools/adopt.py)
}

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
    reinterpret_cast<TwoDimArrayCache*>(&g_visualEffectCache)->ReleaseReference(this->holder->cacheKey);
    VfxManager::Get()->FinishPlacement((void**)&this->holder, this->ownerId, this->loaded, 0);
    delete this;
    return 3;
}

FinalizeVFXTask* CreateFinalizeVFXTaskForVtable() { return new FinalizeVFXTask; }

