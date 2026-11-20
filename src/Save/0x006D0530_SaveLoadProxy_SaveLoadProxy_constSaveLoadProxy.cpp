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

struct HeroInfo;
struct SaveFileInfo;

namespace ECBase {
template<class K, class V, class P> struct ECHashMap { int pad[4]; };
template<class K> struct ECHashParams { };
struct ECString { int pad[2]; };
template<class T> struct ECDynArray { int pad[3]; };
}

namespace SmartData {
struct NamedMemberLookup { };
struct NoMemberLookup { };
struct IndexedPointerMemberLookup { };
struct InternalStorage { };
struct ObserverNotification { };

class AttrSub {
public:
    virtual ~AttrSub();
};



template<class A, class B, class C, class D>
class Attribute {
public:
    int pad[4];
    Attribute(const void* other) throw();
    ~Attribute();
};

class IAttribute;
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual IAttribute* FindMember();
    virtual ~Attribute();
};
template<class B, class C, class D>
class Attribute<ECBase::ECString, B, C, D> {
public:
    int pad[4];
    Attribute(const void* other);
    ~Attribute();
};

template<class T, class B, class C, class D>
class Attribute<ECBase::ECDynArray<T>, B, C, D> {
public:
    int pad[4];
    Attribute(const void* other);
    ~Attribute();
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrSub {
public:
    SmartObject(const void* other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    char pad[0x58 - 0x24];
};
}

class SaveLoadProxy : public SmartData::SmartObject {
public:
    SaveLoadProxy(const SaveLoadProxy& other);
    virtual ~SaveLoadProxy();
    void ClearSaves();
    void ClearHeroList();
    unsigned char savingAllowed;
    char pad58[3];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> savingEnabled;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> nextManualSlot;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> nextAutoSlot;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> nextQuickSlot;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> nextPostCampaignSlot;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> mode;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> strBC;
    char padBC[0x18];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> strE4;
    char padE4[0x18];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> str10C;
    char pad10C[0x18];
    SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> list134;
    char pad134[0xc];
    SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> list150;
    char pad150[0xc];
    float keyFrameSeconds;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> flag170;
    unsigned char field180;
    unsigned char field181;
};

// FUNCTION: 0x006D0530
SaveLoadProxy::SaveLoadProxy(const SaveLoadProxy& other)
    : SmartData::SmartObject(&other),
      savingAllowed(other.savingAllowed),
      savingEnabled(&other.savingEnabled),
      nextManualSlot(&other.nextManualSlot),
      nextAutoSlot(&other.nextAutoSlot),
      nextQuickSlot(&other.nextQuickSlot),
      nextPostCampaignSlot(&other.nextPostCampaignSlot),
      mode(&other.mode),
      strBC(&other.strBC),
      strE4(&other.strE4),
      str10C(&other.str10C),
      list134(&other.list134),
      list150(&other.list150),
      keyFrameSeconds(other.keyFrameSeconds),
      flag170(&other.flag170),
      field180(other.field180),
      field181(other.field181)
{
}



