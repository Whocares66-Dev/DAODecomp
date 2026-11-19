namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};
}

class CItem {
public:
    virtual ~CItem();
    virtual void SetBaseItem(unsigned short baseItemId);
    int pad0[8];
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

// FUNCTION: 0x00A663E0
CItem::~CItem()
{
}
