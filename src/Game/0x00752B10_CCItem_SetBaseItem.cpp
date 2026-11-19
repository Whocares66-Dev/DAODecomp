class CGameObject {
public:
    virtual ~CGameObject();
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
    virtual void vf64();
};

class CCObject : public CGameObject {
public:
    int pad0[(0x440 - 4) / 4];
};

class CCItem;

class CItem {
public:
    virtual ~CItem();
    virtual void SetBaseItem(int baseItem);
    int pad0[(0x68 - 4) / 4];
};

class CCItem : public CCObject, public CItem {
public:
    virtual void SetBaseItem(int baseItem);
};

// FUNCTION: 0x00752B10
void CCItem::SetBaseItem(int baseItem)
{
    CItem::SetBaseItem(baseItem);
    this->vf64();
}
