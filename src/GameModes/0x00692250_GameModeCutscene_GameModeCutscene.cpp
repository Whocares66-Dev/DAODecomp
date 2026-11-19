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

namespace SmartData {
class IAttribute {
public:
    virtual void F0();
    virtual ~IAttribute();
    virtual void HasMember();
};

class SmartObject : public Messages::MessageObserver, public IAttribute, public Messages::Observable {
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
template <class V, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
};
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
