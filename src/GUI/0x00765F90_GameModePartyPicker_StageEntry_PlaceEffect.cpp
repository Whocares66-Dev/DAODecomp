#include "SmartData/Attribute.h"
// Candidate for 0x00765F90 GameModePartyPicker::StageEntry::PlaceEffect.



class VfxManager {
public:
    static VfxManager* Get();
    int Place(void* a, int id, int b, int c, int d, int e);
};

#include "Stub.h"

class CCCreature {
public:
    int pad0;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x4;
};

class PlaceArgs {
public:
    int vfx;
    int value;
    float scale;
    int extra;
    PlaceArgs() : value(-1), scale(1.0f), extra(0) {}
    ~PlaceArgs() { reinterpret_cast<Stub*>(this)->FreeBuffer_0xC(); }
};

namespace GameModePartyPicker {
class StageEntry {
public:
    unsigned int creature;
    CCCreature* clone;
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

    void PlaceEffect();
};
}

using GameModePartyPicker::StageEntry;

// FUNCTION: 0x00765F90
void StageEntry::PlaceEffect()
{
    if (vfxHandle == -1) {
        if (vfx != 0) {
            PlaceArgs a;
            a.vfx = vfx;
            a.value = clone->field_0x4.Get();
            vfxHandle = VfxManager::Get()->Place(&a, -1, 1, 0, 0, 0);
        }
    }
}
