// Candidate for 0x007A05F0 EffectsManager::RemoveParalyze. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "EffectsManager.h"

// FUNCTION: 0x007A05F0
int EffectsManager::RemoveParalyze(SEffectsHolder* holder, CGameEffect* effect)
{
    RemoveVisualEffect(holder, effect);
    return 1;
}
