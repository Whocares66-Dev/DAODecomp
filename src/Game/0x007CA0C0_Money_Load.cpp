#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"


namespace Gff4 {
}

class Money {
public:
    void Load(void* blockRef);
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

// FUNCTION: 0x007CA0C0
void Money::Load(void* blockRef)
{
    if (*(int*)blockRef != 0) {
        int v = total.Get();
        void** vt = *(void***)&total;
        unsigned int r = ((Gff4::BlockRef*)blockRef)->GetRawDword(0x3f54, (unsigned int*)&v);
        ((AttrSetFn)vt[21])(&total, (int)r);
        UpdateDenominations();
    }
}
