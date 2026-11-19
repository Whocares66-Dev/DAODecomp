// Candidate for 0x00759FA0 AbilityInstance::ResetAttributes

namespace SmartData {
class Attribute {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual void SetValue(int value);  // slot 21 (+0x54)
    int data[3];
};
}

class AbilityInstance {
public:
    void ResetAttributes();
private:
    char pad0[0x68];
    SmartData::Attribute status;          // +0x68
    char pad1[0xb8 - 0x68 - 0x10];
    SmartData::Attribute sourceItem;      // +0xB8
    char pad2[0x168 - 0xb8 - 0x10];
    SmartData::Attribute pendingActivation; // +0x168
};

// FUNCTION: 0x00759FA0
void AbilityInstance::ResetAttributes()
{
    sourceItem.SetValue(-1);
    status.SetValue(0);
    pendingActivation.SetValue(0);
}
