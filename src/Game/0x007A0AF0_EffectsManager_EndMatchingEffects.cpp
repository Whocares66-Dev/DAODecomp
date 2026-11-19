// Candidate for 0x007A0AF0 EffectsManager::EndMatchingEffects. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class EffectsManager {
public:
    int EndMatchingEffects(void* holder, void* effect);
    int ForEachMatchingEffect(void* holder, void* filter, void* callback);
    static void EndEffect(void* effect);
};

// FUNCTION: 0x007A0AF0
int EffectsManager::EndMatchingEffects(void* holder, void* effect)
{
    return ForEachMatchingEffect(holder, effect, EndEffect);
}
