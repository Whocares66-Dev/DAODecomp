// Candidate for 0x00752BF0 CCItem::SetIrremovable. Check: python tools/daocheck.py <this file>

class SmartBoolAttribute {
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
    virtual void SetValue(bool value);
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
    virtual void vf24();
    virtual void ReAddItem(class CCItem* item);
};

class CCItem {
public:
    int pad0[0x4E8 / 4];
    ItemLocation* location;
    int pad1[(0x630 - 0x4EC) / 4];
    SmartBoolAttribute irremovable;
    void SetIrremovable(bool value);
};

// FUNCTION: 0x00752BF0
void CCItem::SetIrremovable(bool value)
{
    irremovable.SetValue(value);
    if (location != 0) {
        location->ReAddItem(this);
    }
}
