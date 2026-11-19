class ItemLocation {
public:
    int pad0[2];
    bool ContainsItemOrFalse(void* item);
};

class Backpack : public ItemLocation {};
class PlotItems : public ItemLocation {};

namespace SmartData {
template<class T> class Attribute {
public:
    int pad0[4];
    T Get();
};
}

class Inventory : public ItemLocation {
public:
    SmartData::Attribute<Backpack*> backpack;   // +0x8
    SmartData::Attribute<PlotItems*> plotItems; // +0x18
    unsigned char ContainsItem(void* item);
};

// FUNCTION: 0x0073F680
unsigned char Inventory::ContainsItem(void* item)
{
    if (((char*)item)[0x2c4] != 0)
        return plotItems.Get()->ContainsItemOrFalse(item);
    if (*(short*)((char*)item + 0x464) == 0x11)
        return 0;
    return backpack.Get()->ContainsItemOrFalse(item);
}
