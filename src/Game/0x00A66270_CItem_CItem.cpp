namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

class ItemLocation {
public:
    int index;
    int group;
    int slot;
    int set;
    int field4;
    int field5;
    static ItemLocation s_invalidLocation;
};

class CItem {
public:
    CItem();
    virtual ~CItem();
    virtual void SetBaseItem(unsigned short baseItemId);
    unsigned char flag4;
    char pad5[3];
    unsigned int ownerId;
    ItemLocation location;
    unsigned short baseItemRow;
    unsigned char variation;
    unsigned char pad1;
    unsigned int tintOverride;
    unsigned char heraldry;
    unsigned char pad2;
    unsigned char pad3;
    unsigned char pad4;
    std::wstring modelName;
    std::wstring iconName;
};

// FUNCTION: 0x00A66270
CItem::CItem() : flag4(0), ownerId(0xffffffff), location(ItemLocation::s_invalidLocation),
    baseItemRow(0), variation(0), tintOverride(0), heraldry(0)
{
}
