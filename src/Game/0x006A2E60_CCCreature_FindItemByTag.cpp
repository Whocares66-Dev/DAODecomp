class ItemLocation {
public:
    void* FindByTag(void* tag);
};

namespace SmartData {
class Attribute {
public:
    int pad0[4];
    ::ItemLocation* Get();
};
}

class CCCreature {
public:
    int pad0[0x7A0 / 4];
    SmartData::Attribute equipment;   // 0x7A0
    SmartData::Attribute inventory;   // 0x7B0
    void* FindItemByTag(void* tag);
};

// FUNCTION: 0x006A2E60
void* CCCreature::FindItemByTag(void* tag)
{
    void* result = inventory.Get()->FindByTag(tag);
    if (result == 0)
    {
        result = equipment.Get()->FindByTag(tag);
    }
    return result;
}
