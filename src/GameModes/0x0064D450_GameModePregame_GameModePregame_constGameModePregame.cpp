// Candidate for 0x0064D450 GameModePregame::GameModePregame(const GameModePregame&). Check: python tools/daocheck.py <this file>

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

class Observable {
public:
    virtual void G0();
    virtual void AddObserver(void* o);
    virtual void RemoveObserver(void* o);
    virtual void NotifyObservers(void* m);
    virtual ~Observable();
};
}

namespace ECBase { template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }
namespace SmartData {
struct NamedMemberLookup; struct InternalStorage; struct ObserverNotification;
template<class T, class L, class S, class N> class Attribute;
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
    virtual void HasMember();
};

template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void FindMember();
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable {
public:
    SmartObject(const SmartObject& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class GameMode : public SmartData::SmartObject {
public:
    GameMode(const GameMode& other);
    virtual bool AcceptData(void* data);
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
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
    int pad0[(0x58 - 0x24) / 4];
    void* cameraRig;
    int modeNumber;
    unsigned char field_0x60;
    char pad1[3];
    int positionBlendFlag;
    char disablesSaving;
    unsigned char enablesSaving;
    float field_0x6C;
    unsigned int enterTime;
    float idleTime;
    int lastAxisX;
    int lastAxisY;
    char field_0x80;
};

namespace SmartData {
struct NoMemberLookup {};
struct IndexedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const Attribute& other);
    ~Attribute();
    int pad[sizeof(T) == 1 ? 4 : 7];
};
}

namespace ECBase {
class ECString {
public:
    int pad[2];
};

template <class T>
class ECDynArray {
public:
    ECDynArray(const ECDynArray& other);
    ~ECDynArray();
    int pad[4];
};
}

class GameModePregame : public GameMode {
public:
    GameModePregame(const GameModePregame& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual ~GameModePregame();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual bool AcceptData(void* data);
    virtual void Enter();
    virtual void Leave(int nextMode);
    virtual void Update(float dt);
    virtual void vf24();
    virtual unsigned char IsInterruptible();
    int field84;
    int field88;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> member8C;
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> member9C;
    ECBase::ECDynArray<ECBase::ECString> memberB8;
};

// FUNCTION: 0x0064D450
GameModePregame::GameModePregame(const GameModePregame& other)
    : GameMode(other), field84(other.field84), field88(other.field88),
      member8C(other.member8C), member9C(other.member9C), memberB8(other.memberB8)
{
}
