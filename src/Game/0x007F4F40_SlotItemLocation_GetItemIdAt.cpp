// Candidate for 0x007F4F40 SlotItemLocation::GetItemIdAt. Check: python tools/daocheck.py <this file>

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

struct ItemRecord {
    int pad0;
    SmartData::Attribute attr;
};

class SlotItemLocation {
public:
    ItemRecord* ItemIn(int slot);
    unsigned int GetItemIdAt(int slot);
};

// FUNCTION: 0x007F4F40
unsigned int SlotItemLocation::GetItemIdAt(int slot)
{
    ItemRecord* item = ItemIn(slot);
    if (item != 0) {
        return item->attr.Get();
    }
    return 0xffffffff;
}
