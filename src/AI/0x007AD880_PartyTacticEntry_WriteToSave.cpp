namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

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

namespace ECBase {
template<class K, class V, class P> struct ECHashMap { int pad[4]; };
template<class K> struct ECHashParams { };
class ECString {
public:
    void Assign(const wchar_t* s);
    int pad[10];
};
}

namespace SmartData {
struct NamedMemberLookup { };
struct NoMemberLookup { };
struct InternalStorage { };
struct ObserverNotification { };

class AttrSub {
public:
    virtual ~AttrSub();
};

class AttrBase {
public:
    virtual ~AttrBase();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
};

template<class A, class B, class C, class D>
class Attribute : public AttrBase, public AttrSub {
public:
    ~Attribute();
    virtual void SetValue(A v);
    A Get();
    int pad[2];
};

template<>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> : public AttrBase, public AttrSub {
public:
    ~Attribute();
    virtual void SetValue(const std::wstring& v);
    int pad[8];
};

typedef Attribute<ECBase::ECHashMap<unsigned int, int*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> SmartAttribute;

class SmartObject : public Messages::MessageObserver, public SmartAttribute {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    int pad[11];
};
}

namespace Gff4 {
class BlockRef {
public:
    void SetUInt8(unsigned int fieldId, void* value);
    void SetInt32(unsigned int fieldId, void* value);
    void SetUInt32(unsigned int fieldId, void* value);
    void SetUInt16(unsigned int label, unsigned short* value);
    void SetStringById(unsigned int id, void* value);
    bool HasField(unsigned int id);
};
}

class Stub {
public:
    unsigned char GetByte_0xC();
};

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
