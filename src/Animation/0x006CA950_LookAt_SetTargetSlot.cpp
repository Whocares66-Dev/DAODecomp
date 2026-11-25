#include "SmartData/Attribute.h"
// Candidate for 0x006CA950 LookAt::SetTargetSlot.



struct LookAtOwner {
    int unk0;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};

struct LookAt {
    LookAtOwner* owner;
    char pad0[0x14C - 4];
    int targetSlots[4];

    void SetTargetSlot(int objectId, int slot);
};

// FUNCTION: 0x006CA950
void LookAt::SetTargetSlot(int objectId, int slot)
{
    int iVar1 = owner->attr.Get();
    if (objectId == iVar1) {
        targetSlots[slot] = -1;
        return;
    }
    targetSlots[slot] = objectId;
}
