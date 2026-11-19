namespace SmartData {
class Attribute {
public:
    virtual ~Attribute();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SetMaxValue(int value);
};
}

class ListItemLocation {
public:
    int pad0[10];                    // +0x00..+0x27
    SmartData::Attribute maxItems;   // +0x28
    void SetMaxInventorySize(int maxSize);
};

// FUNCTION: 0x007CA4F0
void ListItemLocation::SetMaxInventorySize(int maxSize)
{
    maxItems.SetMaxValue(maxSize);
}
