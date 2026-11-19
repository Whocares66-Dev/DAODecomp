namespace Gff4 {
class BlockRef {
public:
    void SetUInt16(unsigned int label, unsigned short* value);
    void SetInt32(unsigned int fieldId, void* value);
    bool HasField(unsigned int id);
    void SetInt8(unsigned int fieldId, char* value);
};
}

namespace SmartData {
struct NoMemberLookup { };
struct InternalStorage { };
struct ObserverNotification { };

template<class A, class B, class C, class D>
class Attribute {
public:
    int pad[4];
    int Get();
};
}

class Stub {
public:
    unsigned char GetByte_0xC();
};

class ArmyInfo {
public:
    int pad0[0x5c / 4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> armyId;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> state;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> health;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> updated;

    void WriteToSave(void* saveStruct);
};

// FUNCTION: 0x006FC680
void ArmyInfo::WriteToSave(void* saveStruct)
{
    Gff4::BlockRef* blk = reinterpret_cast<Gff4::BlockRef*>(saveStruct);
    if (*(int*)saveStruct != 0) {
        saveStruct = (void*)(unsigned int)(unsigned short)armyId.Get();
        blk->SetUInt16(0x41cc, (unsigned short*)&saveStruct);
        saveStruct = (void*)(unsigned int)(unsigned short)state.Get();
        blk->SetUInt16(0x41cd, (unsigned short*)&saveStruct);
        saveStruct = (void*)health.Get();
        blk->SetInt32(0x41ce, &saveStruct);
        if (blk->HasField(0x41cf)) {
            *(unsigned char*)&saveStruct = reinterpret_cast<Stub*>(&updated)->GetByte_0xC();
            blk->SetInt8(0x41cf, (char*)&saveStruct);
        }
    }
}
