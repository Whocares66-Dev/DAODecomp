class CCVisualEffect {
public:
    void AdvancePhase();
};

class VfxManager {
public:
    static VfxManager* Get();
    void Remove(unsigned int id, bool flag);
    void StartHeldEffect(unsigned int handle);
    CCVisualEffect* Find(unsigned int id);
};

namespace GameModePartyPicker {
class StageEntry {
public:
    unsigned int creature;
    void* clone;
    int state;
    int sortKey;
    bool isLeader;
    int addAnimation;
    int removeAnimation;
    int addSound;
    int removeSound;
    int slot;
    int stature;
    int vfx;
    int vfxHandle;

    void EndEffect(char immediate);
};
}

using GameModePartyPicker::StageEntry;

// FUNCTION: 0x00765400
void StageEntry::EndEffect(char immediate)
{
    unsigned int handle = vfxHandle;
    if (handle != 0xffffffff) {
        if (state != 1 && state != 7) {
            VfxManager::Get()->Remove(handle, false);
            vfxHandle = -1;
            return;
        }
        VfxManager::Get()->StartHeldEffect(handle);
        if (immediate != 0) {
            CCVisualEffect* fx = VfxManager::Get()->Find(vfxHandle);
            if (fx != 0) {
                fx->AdvancePhase();
            }
        }
    }
}
