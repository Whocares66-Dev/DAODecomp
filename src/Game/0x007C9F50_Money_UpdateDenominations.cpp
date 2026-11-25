#include "SmartData/Attribute.h"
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
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> gold;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> silver;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> copper;
public:
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> total;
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
