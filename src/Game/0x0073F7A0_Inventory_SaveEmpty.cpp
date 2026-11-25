#include "SmartData/Attribute.h"
class ItemLocation {
public:
    virtual ~ItemLocation();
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
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Save(void* structure);
    virtual void SaveEmpty(void* structure);
    int ownerId;  // +0x4
};

class Backpack {
public:
    virtual ~Backpack();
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
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Save(void* structure);
    virtual void SaveEmpty(void* structure);
};

class Money {
public:
    virtual ~Money();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void SaveEmpty(void* structure);
};

class Inventory : public ItemLocation {
public:
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> backpack;      // +0x8
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> plotItems;     // +0x18
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> money;         // +0x28
    virtual void SaveEmpty(void* structure);
};

// FUNCTION: 0x0073F7A0
void Inventory::SaveEmpty(void* structure)
{
    ((Backpack*)backpack.Get())->SaveEmpty(structure);
    ((Backpack*)plotItems.Get())->SaveEmpty(structure);
    ((Money*)money.Get())->SaveEmpty(structure);
}
