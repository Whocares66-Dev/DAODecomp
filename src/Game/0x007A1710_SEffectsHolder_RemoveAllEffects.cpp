// Candidate for 0x007A1710 SEffectsHolder::RemoveAllEffects.

class EffectsManager {
public:
    static EffectsManager* Get();
    void RemoveAllEffectsKeep(void* holder);
};

class EffectsHolder {
public:
    virtual ~EffectsHolder();
};

class SEffectsHolder : public EffectsHolder {
public:
    unsigned char notify;
    unsigned char immediate;
    void RemoveAllEffects();
};

// FUNCTION: 0x007A1710
void SEffectsHolder::RemoveAllEffects()
{
    EffectsManager* mgr = EffectsManager::Get();
    if (mgr != 0) {
        immediate = 1;
        notify = 0;
        mgr->RemoveAllEffectsKeep(this);
        notify = 1;
        immediate = 0;
    }
}
