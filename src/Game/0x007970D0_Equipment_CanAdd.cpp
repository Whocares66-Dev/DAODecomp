// Candidate for 0x007970D0 Equipment::CanAdd.

class CCCreature {
public:
    bool CanEquipItemInSlot(void* item, int slot, unsigned char* reason);
};

class Equipment {
public:
    int pad0[8];          // 0x00..0x1F
    CCCreature* owner;    // +0x20
    bool CanAdd(void* item, void* locationRecord);
};

// FUNCTION: 0x007970D0
bool Equipment::CanAdd(void* item, void* locationRecord)
{
    if (owner != 0) {
        int slot = *(int*)((char*)locationRecord + 8);
        return owner->CanEquipItemInSlot(item, slot, 0);
    }
    return false;
}
