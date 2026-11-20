namespace std {
template<class T>
class vector {
public:
    vector(const vector& other);
    ~vector();
    int pad[4];
};
}

class ArmyInfo;

namespace ECBase {
template<class T>
class ECDynArray {
public:
    int pad[4];
};
}

namespace ECBase { template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }

namespace SmartData {
class IAttribute;
struct NamedMemberLookup {};
struct NoMemberLookup {};
struct IndexedPointerMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const void* other);
    int pad[4];
};

template<class T>
class Attribute<ECBase::ECDynArray<T>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const void* other);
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
    char pad0[4];
};

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void* message);
};

class ObservableBase {
public:
    virtual ~ObservableBase();
};
}

namespace SmartData {
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void* FindMember();
    virtual ~Attribute();
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::ObservableBase {
public:
    SmartObject(const SmartObject& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    char pad0[0x58 - 0x24];
};
}

class ArmyControl : public SmartData::SmartObject {
public:
    ArmyControl(const ArmyControl& other);
    virtual void * GetClassInfo();
    virtual void * Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~ArmyControl();
    std::vector<unsigned int> armyInfos;
    SmartData::Attribute<ECBase::ECDynArray<ArmyInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> armies;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> actionSet;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> enabled;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> newActionSet;
    ArmyInfo* defaultArmyInfo;
};

// FUNCTION: 0x006FD960
ArmyControl::ArmyControl(const ArmyControl& other)
    : SmartData::SmartObject(other),
      armyInfos(other.armyInfos),
      armies(&other.armies),
      actionSet(&other.actionSet),
      enabled(&other.enabled),
      newActionSet(&other.newActionSet)
{
    defaultArmyInfo = other.defaultArmyInfo;
}
