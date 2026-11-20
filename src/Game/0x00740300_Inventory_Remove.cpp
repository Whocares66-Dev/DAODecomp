// Candidate for 0x00740300 Inventory::Remove.

class ItemMove {
public:
    ItemMove();
    ~ItemMove();
    ItemMove& operator=(const ItemMove& other);
    unsigned char success;
    int key[6];
    void* item;
    int displaced[4];
    unsigned char itemChanged;
    int count;
    char message[0x28];
};

class Money {
public:
    void Subtract(int amount);
};

class Item;

class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual void Add();
    virtual ItemMove Remove(Item* item, int count);
};

namespace SmartData {
template<class T>
class Attribute {
public:
    __declspec(noinline) const T& Get() const { return *(T*)((char*)this + 0xc); }
    int pad[4];
};
}

class Item {
public:
    char pad0[0x2c4];
    unsigned char isPlot;
    char pad2c5[0x19f];
    unsigned short type;
    inline unsigned short GetType() const { return type; }
};

class Inventory {
public:
    int pad0[2];
    SmartData::Attribute<ItemLocation*> backpack;
    SmartData::Attribute<ItemLocation*> plotItems;
    SmartData::Attribute<Money*> money;
    ItemMove Remove(Item* item, int count);
};

// FUNCTION: 0x00740300
ItemMove Inventory::Remove(Item* item, int count)
{
    ItemMove result;
    if (item != 0) {
        if (item->isPlot != 0) {
            result = plotItems.Get()->Remove(item, count);
        }
        else if (item->GetType() == 0x11) {
            money.Get()->Subtract(count);
            result.item = item;
            result.success = 1;
            result.itemChanged = 1;
        }
        else {
            result = backpack.Get()->Remove(item, count);
        }
    }
    return result;
}
