// Candidate for 0x00753250 CCItem::SetDamaged. Check: python tools/daocheck.py <this file>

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
    virtual void vf24();
    virtual void OnItemDamaged(void* item);  // slot 10 (+0x28)
};

class SmartIntAttribute {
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
    virtual void SetValue(int value);  // slot 21 (+0x54)
};

class CCItem {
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
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();  // slot 25 (+0x64)

    int pad0[(0x4A8 - 4) / 4];
    unsigned int wearerId;  // +0x4A8
    int pad1[(0x4E8 - 0x4AC) / 4];
    ItemLocation* location;  // +0x4E8
    int pad2[(0x5E0 - 0x4EC) / 4];
    SmartIntAttribute damaged;  // +0x5E0

    void SetDamaged(int value);
};

// FUNCTION: 0x00753250
void CCItem::SetDamaged(int value)
{
    if (wearerId == 0xffffffff) {
        damaged.SetValue(value);
        if (location != 0) {
            location->OnItemDamaged(this);
        }
        vf64();
    }
}
