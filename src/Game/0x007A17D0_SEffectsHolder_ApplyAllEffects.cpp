// Candidate for 0x007A17D0 SEffectsHolder::ApplyAllEffects.

class EffectsManager {
public:
    static void* Get();
    void ApplyAllEffects(void* holder);
};

class SEffectsHolder {
public:
    char pad0[4];
    unsigned char notify;
    unsigned char immediate;
    void ApplyAllEffects(unsigned char param_1);
};

// FUNCTION: 0x007A17D0
void SEffectsHolder::ApplyAllEffects(unsigned char param_1)
{
    EffectsManager* mgr = (EffectsManager*)EffectsManager::Get();
    if (mgr != 0) {
        notify = param_1;
        mgr->ApplyAllEffects(this);
        notify = 1;
    }
}
