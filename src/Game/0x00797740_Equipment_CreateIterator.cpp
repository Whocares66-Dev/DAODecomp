// Candidate for 0x00797740 Equipment::CreateIterator.

void* operator_new(unsigned int size);

class Equipment;

class EquipmentItemIteratorImpl {
public:
    int pad0[4];
    EquipmentItemIteratorImpl(Equipment* eq);
};

class Equipment {
public:
    int pad0[0x24 / 4];
    EquipmentItemIteratorImpl* CreateIterator();
};

// FUNCTION: 0x00797740
EquipmentItemIteratorImpl* Equipment::CreateIterator()
{
    return new EquipmentItemIteratorImpl(this);
}
