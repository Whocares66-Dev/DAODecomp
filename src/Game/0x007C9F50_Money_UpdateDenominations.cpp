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
    int unk04[3];
};
}

class Money {
public:
    void UpdateDenominations();
private:
    int pad0[0x58 / 4];
    void* dirtyFlaggableVptr;
    unsigned char dirty;
    unsigned char pad1;
    unsigned char pad2;
    unsigned char pad3;
    SmartData::Attribute gold;
    SmartData::Attribute silver;
    SmartData::Attribute copper;
public:
    SmartData::Attribute total;
};

typedef void (__thiscall *AttrSetFn)(void* self, int value);

// FUNCTION: 0x007C9F50
void Money::UpdateDenominations()
{
    void** vg = *(void***)&gold;
    int t = total.Get();
    ((AttrSetFn)vg[21])(&gold, t / 10000);
    void** vs = *(void***)&silver;
    ((AttrSetFn)vs[21])(&silver, (total.Get() % 10000) / 100);
    void** vc = *(void***)&copper;
    ((AttrSetFn)vc[21])(&copper, total.Get() % 100);
}
