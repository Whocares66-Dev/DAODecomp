// Candidate for 0x0073F710 Inventory::FindLocationFor.

struct ItemLocationKey {
    int index;
    int group;
    int slot;
    int set;
    int field4;
    int field5;
};

class Item {
public:
    char pad0[0x2c4];
    char flag2c4;
    char pad1[0x464 - 0x2c5];
    short type464;
};

class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void* FindLocationFor(void* outLocation, void* item);
    ItemLocationKey FindLocationForOrInvalid(void* item);
    static ItemLocationKey s_invalidLocation;
    int ownerId;
};

class PlotItems;

namespace SmartData {
template<class T> class Attribute {
public:
    int pad0[4];
    ItemLocation* Get();
};
}

class Inventory : public ItemLocation {
public:
    SmartData::Attribute<ItemLocation*> ItemLocation_data;  // +0x8
    SmartData::Attribute<PlotItems*> plotItems;             // +0x18
    ItemLocationKey FindLocationFor(void* item);
};

// FUNCTION: 0x0073F710
ItemLocationKey Inventory::FindLocationFor(void* item)
{
    if (((Item*)item)->flag2c4 != 0) {
        return plotItems.Get()->FindLocationForOrInvalid(item);
    }
    if (((Item*)item)->type464 == 0x11) {
        return ItemLocation::s_invalidLocation;
    }
    return ItemLocation_data.Get()->FindLocationForOrInvalid(item);
}
