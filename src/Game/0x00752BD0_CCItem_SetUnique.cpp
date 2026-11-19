// Candidate for 0x00752BD0 CCItem::SetUnique.

class SmartAttributeInt {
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
    virtual void GetOwner();
    virtual void Set(int value);
};

class CCItem {
public:
    int pad0[0x610 / 4];
    SmartAttributeInt unique;
    void SetUnique(int unique);
};

// FUNCTION: 0x00752BD0
void CCItem::SetUnique(int unique)
{
    this->unique.Set(unique);
}
