
// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
// Candidate for 0x00692250 GameModeCutscene::~GameModeCutscene.

namespace Messages {
class MessageReceiver {
public:
    virtual void GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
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
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};

class Observable {
public:
    virtual void G0();
    virtual void AddObserver(void* o);
    virtual void RemoveObserver(void* o);
    virtual void NotifyObservers(void* m);
    virtual ~Observable();
};
}

namespace ECBase { template<class K> class ECHashParams; template<class K, class V, class P> class ECHashMap; class ECString; }
namespace SmartData {
class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class V, class L, class S, class N> class Attribute;
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
    virtual void HasMember();
};

template<class V, class L, class S, class N> class Attribute : public IAttribute {
public:
    virtual void FindMember();
    virtual void AddMember();
    ~Attribute();
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class GameMode : public SmartData::SmartObject {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameMode();
    virtual bool AcceptData(void* data);
};

namespace ECBase {
class ECString;
}
namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;

}

class GameModeCutscene : public GameMode {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeCutscene();
    virtual bool AcceptData(void* data);
    int pad0[32];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> subtitleText;
};

// FUNCTION: 0x00692250
GameModeCutscene::~GameModeCutscene()
{
}

