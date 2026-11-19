// Candidate for 0x007A16F0 SEffectsHolder::RemoveAllEffectsAndDropQuiet. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class EffectsManager {
public:
    static EffectsManager* Get();
    void RemoveAllEffectsAndDrop(void* holder);
};

class SEffectsHolder {
public:
    char pad0[4];
    unsigned char notify;
    void RemoveAllEffectsAndDropQuiet();
};

// FUNCTION: 0x007A16F0
void SEffectsHolder::RemoveAllEffectsAndDropQuiet()
{
    EffectsManager* mgr = EffectsManager::Get();
    if (mgr != 0) {
        notify = 0;
        mgr->RemoveAllEffectsAndDrop(this);
        notify = 1;
    }
}
