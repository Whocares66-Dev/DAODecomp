// Candidate for 0x007A05F0 EffectsManager::RemoveParalyze. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class EffectsManager {
public:
    int RemoveVisualEffect(void* holder, void* effect);
    int RemoveParalyze(void* holder, void* effect);
};

// FUNCTION: 0x007A05F0
int EffectsManager::RemoveParalyze(void* holder, void* effect)
{
    RemoveVisualEffect(holder, effect);
    return 1;
}
