#include "GameModePartyPicker.h"
#include "CCVisualEffect.h"
#include "VfxManager.h"

// FUNCTION: 0x00765400
void GameModePartyPicker::StageEntry::EndEffect(char immediate)
{
    unsigned int handle = vfxHandle;
    if (handle != 0xffffffff)
    {
        if (state != 1 && state != 7)
        {
            VfxManager::Get()->Remove(handle, false);
            vfxHandle = -1;
            return;
        }
        VfxManager::Get()->StartHeldEffect(handle);
        if (immediate != 0)
        {
            CCVisualEffect *fx = VfxManager::Get()->Find(vfxHandle);
            if (fx != 0)
            {
                fx->AdvancePhase();
            }
        }
    }
}

// FUNCTION: 0x007657C0
bool __stdcall operator<(GameModePartyPicker::StageEntry a, GameModePartyPicker::StageEntry b)
{
    bool r = a.sortKey < b.sortKey;
    return r;
}
