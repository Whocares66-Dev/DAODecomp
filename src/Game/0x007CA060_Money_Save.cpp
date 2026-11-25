#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"
namespace Gff4 {
}



class Money {
public:
    void Save(void* blockRef);
};

// FUNCTION: 0x007CA060
void Money::Save(void* blockRef)
{
    if (*(int*)blockRef != 0) {
        Gff4::BlockRef* obj = (Gff4::BlockRef*)blockRef;
        blockRef = (void*)((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)this + 0x90))->Get();
        obj->SetInt32(0x3f54, &blockRef);
    }
}
