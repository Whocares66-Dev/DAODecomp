// Candidate for 0x006A0ED0 CCCreature::ForEachHandSlotItem.

class SlotItemLocation {
public:
    void* ItemIn(unsigned int slot);
};

class Equipment {
public:
    int pad0[0x24 / 4];
    SlotItemLocation slots;  // 0x24
};

namespace SmartData {
template <class T>
class Attribute {
public:
    T Get();
};
}

class CCCreature {
public:
    int pad0[0xBE0 / 4];
    SmartData::Attribute<Equipment*> equipment;  // 0xBE0

    void ForEachHandSlotItem(void* callback);
};

// FUNCTION: 0x006A0ED0
void CCCreature::ForEachHandSlotItem(void* callback)
{
    static const unsigned int s_handSlots[3] = { 0, 1, 2 };
    for (unsigned int i = 0; i < 3; ++i)
    {
        unsigned int slot = s_handSlots[i];
        Equipment* eq = equipment.Get();
        void* item = eq->slots.ItemIn(slot);
        if (item != 0)
        {
            ((void (__cdecl*)(void*))callback)(item);
        }
    }
}
