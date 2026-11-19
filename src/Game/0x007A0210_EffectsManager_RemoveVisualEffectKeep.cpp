// Candidate for 0x007A0210 EffectsManager::RemoveVisualEffectKeep. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class EffectsManager {
public:
    int RemoveVisualEffect(void* holder, void* effect);
    int RemoveVisualEffectKeep(void* holder, void* effect);
};

// FUNCTION: 0x007A0210
int EffectsManager::RemoveVisualEffectKeep(void* holder, void* effect)
{
    RemoveVisualEffect(holder, effect);
    return 3;
}
