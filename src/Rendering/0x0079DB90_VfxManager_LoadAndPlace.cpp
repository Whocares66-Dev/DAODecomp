#include "VfxManager.h"
#include "FinalizeVFXTask.h"
#include "VisualEffectCache.h"
#include "CCObject.h"
#include "AnimBase.h"
#include "Multithreading/ThreadManager.h"
#include "ECBase/ECString.h"

extern VisualEffectCache g_visualEffectCache;
extern const wchar_t DAT_00adee0c[];

// FUNCTION: 0x0079DB90
void VfxManager::LoadAndPlace(void** effectHolder, VisualEffectParams* descriptor, void* crustTarget, float size)
{
    void* crust = crustTarget;
    bool loaded = false;
    VfxManager* self = this;
    if (*effectHolder != 0) {
        loaded = static_cast<CCVisualEffect*>(*effectHolder)->LoadFromRow(descriptor, crust, size);
        if (loaded) {
            CCVisualEffect* fx = static_cast<CCVisualEffect*>(*effectHolder);
            VisualEffectCache::VisualEffectEntry* entry = static_cast<VisualEffectCache::VisualEffectEntry*>(
                g_visualEffectCache.GetEntry(fx->row));
            ECBase::ECString name(entry->blendTreeName);
            name = name.Trim(DAT_00adee0c);
            if (name.size() != 0) {
                reinterpret_cast<CCObject*>(*effectHolder)->GetAnimation()->AddTree(name + L".anb", 0xf);
            }
        }
    }
    if (Multithreading::GetCurrentThreadId() != g_graphicsThreadId) {
        FinalizeVFXTask* task = new FinalizeVFXTask(
            static_cast<EffectObj*>(*effectHolder), descriptor->owner, loaded);
        Multithreading::ThreadManager::Get()->QueueTask(task, 0);
    } else {
        self->FinishPlacement(effectHolder, descriptor->owner, loaded, crust);
    }
}
