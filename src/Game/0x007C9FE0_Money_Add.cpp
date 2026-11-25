#include "SmartData/Attribute.h"
class Money {
public:
    virtual ~Money();
    int pad0[0x15];
    void* dirtyFlaggableVptr;
    unsigned char dirty;
    int pad1[12];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> total;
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
