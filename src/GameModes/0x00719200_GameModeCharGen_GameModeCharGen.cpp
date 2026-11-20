// Candidate for 0x00719200 GameModeCharGen::GameModeCharGen.

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad4;
};

class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};
}

class MessageObserver : public Messages::Observer {
public:
    virtual void OnNotify(void* message);
};

namespace ECBase {
template<class K, class V, class P> class ECHashMap;
template<class K> class ECHashParams;
}
namespace SmartData {
class IAttribute;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T0, class T1, class T2, class T3> class Attribute {
public:
    virtual void FindMember();
};
}

class AttrBase2 {
public:
    virtual void* GetOwner2();
};

class GameMode : public Messages::MessageReceiver, public MessageObserver,
    public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int>>, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public AttrBase2 {
public:
    GameMode(int arg1, void* camera);
    virtual bool AcceptData(void* data);
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual void vf48();
    int pad0[(0x5c - 0x24) / 4];
    int modeNumber;
    int pad1[(0x84 - 0x60) / 4];
};

class GameModeCharGen : public GameMode {
public:
    GameModeCharGen(int a, int b);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeCharGen();
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual unsigned char IsFinished();
    virtual int IsInterruptible();

    bool levelUp;
    bool wasPaused;
    bool finished;
};

// FUNCTION: 0x00719200
GameModeCharGen::GameModeCharGen(int a, int b)
    : GameMode(a, (void*)b)
{
    levelUp = false;
    wasPaused = false;
    finished = false;
    modeNumber = 0xb;
}
