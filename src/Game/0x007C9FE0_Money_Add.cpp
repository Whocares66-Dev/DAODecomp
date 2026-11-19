namespace SmartData {
class Attribute {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void Set(int value);
    int Get();
};
}

class Money {
public:
    virtual ~Money();
    int pad0[0x15];
    void* dirtyFlaggableVptr;
    unsigned char dirty;
    int pad1[12];
    SmartData::Attribute total;
    void UpdateDenominations();
    void Add(int amount);
};

// FUNCTION: 0x007C9FE0
void Money::Add(int amount)
{
    total.Set(total.Get() + amount);
    UpdateDenominations();
    dirty = 1;
}
