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
    virtual void OnNotify(void*);
    virtual void OnNotifierDestroyed(void*);
    virtual ~Observer();
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual ~MessageObserver();
    virtual void OnNotify(void*);
};
class Observable {
public:
    virtual ~Observable();
    int observers;
};
}
namespace ECBase {
struct ECString { int pad[7]; };
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap { int pad[4]; };
}
namespace SmartData {
class IAttribute {
public:
    virtual void* FindMember();
    virtual ~IAttribute();
};
class NoMemberLookup {};
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    ~Attribute();
    int pad[sizeof(T) == 4 ? 4 : 10];
};
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember();
    virtual ~Attribute();
    int pad[11];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}
class SaveFileInfo : public SmartData::SmartObject {
public:
    virtual ~SaveFileInfo();
    int unk54[3];
    SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a60, a70;
    SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a80;
    SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> aA8;
    SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> aB8, aE0, a108, a130, a158;
};
// FUNCTION: 0x006CBB00
SaveFileInfo::~SaveFileInfo() {}

