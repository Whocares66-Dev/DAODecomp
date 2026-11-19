class CCVisualEffect {
public:
    int AdvancePhase();
};

class VfxManager {
public:
    void* Find(unsigned int id);
    void DestroyEffect(void* effect);
    bool DestroyEffectIfFinished(void* message);
};

// FUNCTION: 0x0079E3A0
bool VfxManager::DestroyEffectIfFinished(void* message)
{
    unsigned int id = ((unsigned int*)message)[5];
    CCVisualEffect* effect = (CCVisualEffect*)Find(id);
    if (effect != 0) {
        if (effect->AdvancePhase() == 5) {
            DestroyEffect(effect);
        }
    }
    return true;
}
