#include "FinalizeVFXTask.h"
#include "VfxManager.h"
#include "TwoDimArrayCache.h"  // verified class header (tools/adopt.py)
#include "VisualEffectCache.h" // verified class header (tools/adopt.py)

extern VisualEffectCache g_visualEffectCache;

// From src/Rendering/0x0079ED50_FinalizeVFXTask_Execute.cpp
// FUNCTION: 0x0079ED50
int FinalizeVFXTask::Execute(float unused)
{
    void *local = (void *)this->holder->attr.Get();
    VfxManager::Get()->pendingLoads.RemoveValue((unsigned int)local);
    reinterpret_cast<TwoDimArrayCache *>(&g_visualEffectCache)->ReleaseReference(this->holder->cacheKey);
    VfxManager::Get()->FinishPlacement((void **)&this->holder, this->ownerId, this->loaded, (void *)0);
    delete this;
    return 3;
}

FinalizeVFXTask *CreateFinalizeVFXTaskForVtable()
{
    return new FinalizeVFXTask;
}
