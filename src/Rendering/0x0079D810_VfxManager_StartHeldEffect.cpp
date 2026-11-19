class CCVisualEffect {
public:
    char pad0[0x444];
    int phase;
    int placement;
    void AdvancePhase();
};

class VfxManager {
public:
    void* Find(unsigned int id);
    void StartHeldEffect(unsigned int handle);
};

// FUNCTION: 0x0079D810
void VfxManager::StartHeldEffect(unsigned int handle)
{
    CCVisualEffect* effect = (CCVisualEffect*)Find(handle);
    if (effect != 0) {
        if (effect->placement == 3) {
            if (effect->phase == 0) {
                effect->AdvancePhase();
                return;
            }
        }
        else {
            effect->placement = 2;
        }
    }
}
