namespace std {
template<class T> struct vector {
    int pad[4];
    vector(unsigned int count);
    void _Tidy();
    ~vector() { _Tidy(); }
};
}

class Alert;

namespace Messages {
class Observable {
public:
    virtual ~Observable();
    virtual void AddObserver();
    virtual void RemoveObserver();
};
class MessageReceiver {
public:
    int unk4;
    virtual void GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
};
class Observer {
public:
    std::vector<void*> observed;
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace ECBase { template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }
namespace SmartData {
class IAttribute; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class K, class V, class L, class S> class Attribute;
class AttrLookup {
public:
    virtual void* FindMember();
    virtual ~AttrLookup();
};
class AttrStorage : public Messages::Observable {
public:
    virtual ~AttrStorage();
};
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public AttrLookup, public AttrStorage {
public:
    int pad0[(0x3c - 8) / 4];
    virtual ~Attribute();
    virtual void* FindMember();
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> {
public:
    SmartObject();
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
template<class K, class V, class L, class S> class Attribute {
public:
    int pad0[0x1c / 4];
    Attribute(const std::vector<void*>& init);
    ~Attribute();
};
}

class AlertPool {
public:
    AlertPool(unsigned int initialCount);
};

class Notifications : public SmartData::SmartObject {
public:
    Notifications();
    virtual ~Notifications();
    std::vector<Alert*> vec58;
    SmartData::Attribute<int, int, int, int> alerts;
    SmartData::Attribute<int, int, int, int> uberAlerts;
    AlertPool pool;
};

// FUNCTION: 0x00629520
Notifications::Notifications()
    : SmartData::SmartObject(), vec58(0), alerts(std::vector<void*>(0)), uberAlerts(std::vector<void*>(0)), pool(0xd)
{
}
