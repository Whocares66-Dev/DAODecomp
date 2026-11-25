#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Gff4/BlockRef.h"
#include "ECBase/ECString.h"
#include "Messages/MessageReceiver.h"

#include "Messages/MessageObserver.h"




namespace Gff4 {
}

#include "Stub.h"

class PartyTacticEntry : public SmartData::SmartObject {
public:
    virtual ~PartyTacticEntry();
    void WriteToSave(void* saveStruct);
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> enabled;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> target;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> targetId;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> condition;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> conditionId;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> command;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> commandParam;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> commandItem;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> itemName;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> itemIcon;
    std::wstring itemTag;
    std::wstring itemResRef;
};

// FUNCTION: 0x007AD880
void PartyTacticEntry::WriteToSave(void* saveStruct)
{
    Gff4::BlockRef* blk = (Gff4::BlockRef*)saveStruct;
    if (*(int*)saveStruct == 0)
        return;
    *(unsigned char*)&saveStruct = ((Stub*)&enabled)->GetByte_0xC();
    blk->SetUInt8(0x41b9, &saveStruct);
    *(unsigned char*)&saveStruct = (unsigned char)target.Get();
    blk->SetUInt8(0x41ba, &saveStruct);
    saveStruct = (void*)(unsigned short)condition.Get();
    blk->SetUInt16(0x41bb, (unsigned short*)&saveStruct);
    saveStruct = (void*)command.Get();
    blk->SetInt32(0x41bc, &saveStruct);
    saveStruct = (void*)commandParam.Get();
    blk->SetInt32(0x41bd, &saveStruct);
    if (blk->HasField(0x41c5)) {
        blk->SetStringById(0x41c5, &itemTag);
        blk->SetStringById(0x41c6, &itemResRef);
    }
    saveStruct = (void*)targetId.Get();
    blk->SetUInt32(0x41b2, &saveStruct);
    saveStruct = (void*)conditionId.Get();
    blk->SetUInt32(0x41b3, &saveStruct);
}
