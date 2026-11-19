namespace SmartData {
class Attribute {
public:
    void* Get();
    int unk0;
};
}

class ItemLocation {
public:
    int GetItemCount();
};

class CCPlaceable {
public:
    int pad0[0x678 / 4];
    SmartData::Attribute inventory;
    bool IsInventoryEmpty();
};

// FUNCTION: 0x006A4500
bool CCPlaceable::IsInventoryEmpty()
{
    ItemLocation* loc = (ItemLocation*)inventory.Get();
    return loc->GetItemCount() == 0;
}
