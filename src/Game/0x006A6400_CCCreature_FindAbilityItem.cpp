// Candidate for 0x006A6400 CCCreature::FindAbilityItem.

namespace ECBase {
class ECString {
public:
    int pad0[5];
    int length;  // 0x14
    bool EqualsNoCase(ECString* other);
};
}

namespace SmartData {
template<class T> class Attribute {
public:
    T Get();
};
}

class Item {
public:
    char pad0[0xB8];
    ECBase::ECString name;                    // 0xB8
    char pad1[0x660 - 0xB8 - sizeof(ECBase::ECString)];
    SmartData::Attribute<int> ability;        // 0x660
};

class ItemLocation {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual Item* GetItemByIndex(int index);  // slot 9 (+0x24)
    int GetItemCount();
};

class Inventory {
public:
    char pad0[8];
    SmartData::Attribute<ItemLocation*> itemLocation;  // +8
};

class CCCreature {
public:
    char pad0[0xBF0];
    SmartData::Attribute<Inventory*> inventory;  // 0xBF0
    void* FindAbilityItem(int abilityId, ECBase::ECString* tag, bool allowAny);
};

// FUNCTION: 0x006A6400
void* CCCreature::FindAbilityItem(int abilityId, ECBase::ECString* tag, bool allowAny)
{
    void* fallback = 0;
    ItemLocation* loc = inventory.Get()->itemLocation.Get();
    unsigned int count = loc->GetItemCount();
    for (unsigned int i = 0; i < count; ++i)
    {
        Item* item = loc->GetItemByIndex(i);
        if (item != 0 && item->ability.Get() == abilityId)
        {
            if (tag->length == 0)
                return item;
            if (item->name.EqualsNoCase(tag))
                return item;
            if (fallback == 0)
                fallback = item;
        }
    }
    if (!allowAny && fallback != 0)
        return fallback;
    return 0;
}
