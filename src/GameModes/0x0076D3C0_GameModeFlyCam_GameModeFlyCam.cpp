namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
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
    void* observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}
namespace Messages {
class Observable { public: virtual ~Observable(); };
}
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class A, class B, class C>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
class SmartObject : public Messages::MessageObserver, public ObjectAttribute {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class GameMode : public SmartData::SmartObject {
public:
    GameMode(int a, void* b);
    virtual bool AcceptData(void* data);
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual void vf24();
    virtual void vf28();
    virtual ~GameMode();
    int pad[(0x5c - 0x24) / 4];
    int modeNumber;
    int pad2[(0x84 - 0x60) / 4];
};

class GameModeFlyCam : public GameMode {
public:
    GameModeFlyCam(int a, void* b);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeFlyCam();
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual void vf28();
};

// FUNCTION: 0x0076D3C0
GameModeFlyCam::GameModeFlyCam(int a, void* b)
    : GameMode(a, b)
{
    modeNumber = 6;
}
