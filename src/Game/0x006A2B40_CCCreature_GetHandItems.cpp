// Candidate for 0x006A2B40 CCCreature::GetHandItems. Check: python tools/daocheck.py <this file>

class SlotItemLocation {
public:
    unsigned int GetItemIdAt(int slot);
};

class Equipment {
public:
    int pad0[0x24 / 4];
    SlotItemLocation slots;   // 0x24
};

namespace SmartData {
template <class T>
class Attribute {
public:
    T Get();
    int pad0[4];
};
}

class CCCreature {
public:
    int pad0[0xBE0 / 4];
    SmartData::Attribute<Equipment*> equipment;   // 0xBE0
    void GetHandItems(void** mainHand, void** offHand);
};

// FUNCTION: 0x006A2B40
void CCCreature::GetHandItems(void** mainHand, void** offHand)
{
    Equipment* e = equipment.Get();
    *mainHand = (void*)e->slots.GetItemIdAt(0);
    e = equipment.Get();
    *offHand = (void*)e->slots.GetItemIdAt(1);
}
