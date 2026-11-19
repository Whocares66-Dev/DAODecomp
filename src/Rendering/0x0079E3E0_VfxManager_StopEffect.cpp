class CCVisualEffect {
public:
    char pad0[0x444];
    int phase;
    int GetStopMode();
    void StopPhaseAnimation(unsigned short animationId);
    void FadeOutPhaseAnimation(unsigned short animationId);
    bool SetPhase(int phase);
};

class VfxManager {
public:
    void DestroyEffect(void* effect);
    bool StopEffect(void* effect, bool immediate);
};

// FUNCTION: 0x0079E3E0
bool VfxManager::StopEffect(void* effect, bool immediate)
{
    CCVisualEffect* e = (CCVisualEffect*)effect;
    if (e != 0) {
        if (e->phase != 5 && !immediate && e->phase != 0) {
            if (e->GetStopMode() == 1) {
                return true;
            }
            if (e->phase == 4) {
                return true;
            }
            e->StopPhaseAnimation(500);
            e->StopPhaseAnimation(0x1f6);
            e->FadeOutPhaseAnimation(0x1f5);
            if (e->SetPhase(4)) {
                return true;
            }
        }
        DestroyEffect(effect);
        return true;
    }
    return false;
}
