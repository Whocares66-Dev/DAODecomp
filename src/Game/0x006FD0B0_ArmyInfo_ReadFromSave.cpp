// Candidate for 0x006FD0B0 ArmyInfo::ReadFromSave.

namespace Gff4 {
class BlockRef {
public:
    unsigned short GetUInt16(int fieldId, short* defaultValue);
    unsigned int GetRawDword(unsigned int fieldId, unsigned int* value);
    bool HasField(unsigned int id);
    unsigned char GetUInt8(unsigned int fieldId, unsigned char* defaultValue);
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};

class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void* message);
    virtual ~MessageObserver();
};
}

namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};
}

namespace ECBase {
template<class K, class V, class P> struct ECHashMap { int pad[4]; };
template<class K> struct ECHashParams { };
}

namespace SmartData {
struct NoMemberLookup { };
struct NamedMemberLookup { };
struct InternalStorage { };
struct ObserverNotification { };

class AttrSub {
public:
    virtual ~AttrSub();
};

class AttrBase {
public:
    virtual ~AttrBase();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void SetValue(bool);
};

template<class A, class B, class C, class D>
class Attribute : public AttrBase, public AttrSub {
public:
    int pad[2];
    ~Attribute();
};

typedef Attribute<ECBase::ECHashMap<unsigned int, int*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> SmartAttribute;

class SmartObject : public Messages::MessageObserver, public SmartAttribute {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class ArmyInfo : public SmartData::SmartObject {
public:
    int pad0[(0x5c - sizeof(SmartData::SmartObject)) / 4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> armyId;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> state;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> health;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> updated;
    float cooldownTotal;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> cooldownTime;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> cooldownPercent;
    int eventType;
    unsigned int eventSource;
    unsigned int eventTarget;
    std::wstring eventString;

    virtual ~ArmyInfo();
    void ReadFromSave(void* saveStruct);
};

// FUNCTION: 0x006FD0B0
void ArmyInfo::ReadFromSave(void* saveStruct)
{
    Gff4::BlockRef* block = (Gff4::BlockRef*)saveStruct;
    register int zero = 0;
    if (*(int*)saveStruct != zero) {
        saveStruct = (void*)zero;
        unsigned int stateValue = block->GetUInt16(0x41cd, (short*)&saveStruct);
        unsigned int* __restrict statePtr = (unsigned int*)reinterpret_cast<Stub*>(&state)->GetAddress_0xC();
        *statePtr = stateValue;
        saveStruct = (void*)zero;
        unsigned int healthValue = block->GetRawDword(0x41ce, (unsigned int*)&saveStruct);
        *(unsigned int*)reinterpret_cast<Stub*>(&health)->GetAddress_0xC() = healthValue;
        if (block->HasField(0x41cf)) {

            *(unsigned char*)&saveStruct = zero;

            updated.SetValue(block->GetUInt8(0x41cf, (unsigned char*)&saveStruct) != 0);
        }
    }
}



