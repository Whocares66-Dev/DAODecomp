// Candidate for 0x006C5E40 GameModeLoading::ResetWorldForLoad. Check: python tools/daocheck.py <this file>

#include "CCArea.h"
#include "CAmbientDialogManager.h"
#include "CClientExoApp.h"
#include "GameModeLoading.h"
#include "CCModule.h"
#include "IGUISystem.h"
#include "LoadVFXTask.h"
#include "Stub.h"

class CProjectileManager;
extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x006C5E40
void GameModeLoading::ResetWorldForLoad()
{
    CCModule* module = g_clientExoApp->GetModule();
    if (module != 0) {
        CCArea* area = module->CurrentArea();
        if (area != 0) {
            area->SetSoundsAndMusicActive(false);
            area->RemoveAllEffects();
        }
    }
    VfxManager::Get()->DestroyAllEffects();
    // 0x00442940: a shared stub calling slot 1 (CProjectileManager::RemoveAllProjectiles) of its this
    reinterpret_cast<Stub*>(g_clientExoApp->projectileManager)->TailCallVirtual_0x4();
    CAmbientDialogManager::Get()->Clear(0xffffffff, true, 1);
    g_clientExoApp->guiSystem->vf12C();
}
