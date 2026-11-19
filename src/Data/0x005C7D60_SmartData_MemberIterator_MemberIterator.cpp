namespace SmartData {

class SmartObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void* Slot17();
};

class MemberIterator {
public:
    void* owner;
    void* unk8;
    MemberIterator(void* owner);
    virtual ~MemberIterator();
};

}

// FUNCTION: 0x005C7D60
SmartData::MemberIterator::MemberIterator(void* owner)
{
    this->owner = owner;
    unk8 = owner ? ((SmartData::SmartObject*)owner)->Slot17() : 0;
}
