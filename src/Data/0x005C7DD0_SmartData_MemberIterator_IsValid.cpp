namespace SmartData {
class MemberIteratorTarget {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Slot2();
};

class MemberIterator {
public:
    bool IsValid();
private:
    int unk0;
    int unk4;
    MemberIteratorTarget* target;
};
}

// FUNCTION: 0x005C7DD0
bool SmartData::MemberIterator::IsValid()
{
    if (target != 0)
        return target->Slot2();
    return false;
}
