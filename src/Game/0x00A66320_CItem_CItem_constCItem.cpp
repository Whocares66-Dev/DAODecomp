namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    wstring(const wstring& other);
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
};

class CItem {
public:
    CItem();
    CItem(const CItem& other);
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

// FUNCTION: 0x00A66320
CItem::CItem(const CItem& other) : flag4(other.flag4), ownerId(other.ownerId), location(other.location),
    baseItemRow(other.baseItemRow), variation(other.variation), tintOverride(other.tintOverride),
    heraldry(other.heraldry), modelName(other.modelName), iconName(other.iconName)
{
}
