#include "SmartData/Attribute.h"
class Money {
public:
    void Subtract(int amount);
    void UpdateDenominations();
private:
    int pad0[0x58 / 4];
    void* dirtyFlaggableVptr;
    unsigned char dirty;
    unsigned char pad1;
    unsigned char pad2;
    unsigned char pad3;
    int pad4[(0x90 - 0x60) / 4];
public:
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> total;
};

typedef void (__thiscall *AttrSetFn)(void* self, int value);

// FUNCTION: 0x007CA020
void Money::Subtract(int amount)
{
    void** vt = *(void***)&total;
    int g = total.Get();
    ((AttrSetFn)vt[21])(&total, g - amount);
    UpdateDenominations();
    dirty = 1;
}
