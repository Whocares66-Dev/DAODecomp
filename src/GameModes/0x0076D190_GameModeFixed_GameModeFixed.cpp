
// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
// Candidate for 0x0076D190 GameModeFixed::GameModeFixed.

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
    int observed[4];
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

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); virtual void HasMember(); }; class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
class AttributeBase2 {
public:
    virtual void vfB0();
};

template<class T, class A, class B, class C> class Attribute : public IAttribute, public AttributeBase2 {
public:
    virtual void FindMember();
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
    virtual void Update();
    virtual void vf24();
    virtual void vf28();
    virtual unsigned char IsFinished();
    virtual unsigned char IsInterruptible();
    virtual void GetLoadKind();
    virtual bool SetLoadKind(unsigned short kind);
    virtual void OnPausedChanged(bool paused);
    virtual bool ShouldShowSelectionRings();
    virtual bool ShouldUpdateLod();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void UpdateCamera(float dt);
    virtual void GetCameraPose(void* outPosition, void* outOrientation);
    virtual void RetargetCamera();
    virtual void* IsInTargetingMode();
    virtual void SetLodBandEdges();
    virtual void vf6C();
    virtual void UpdateCursorShape(float dt);
    virtual void UpdateInputContext();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameMode();
    int pad0[(0x5c - 0x24) / 4];
    int modeNumber;
    int pad1[(0x84 - 0x60) / 4];
};

class GameModeFixed : public GameMode {
public:
    GameModeFixed(int a, int b);
    virtual ~GameModeFixed();
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void vf28();
    virtual void vf48();
    virtual void GetCameraPose(void* outPosition, void* outOrientation);
};

// FUNCTION: 0x0076D190
GameModeFixed::GameModeFixed(int a, int b) : GameMode(a, (void*)b)
{
    this->modeNumber = 7;
}


