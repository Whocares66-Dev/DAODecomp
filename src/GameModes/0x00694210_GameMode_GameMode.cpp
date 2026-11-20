// Candidate for 0x00694210 GameMode::GameMode(int, void*).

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
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
    virtual void HasMember();
};
class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class M, class L, class S, class N> class Attribute : public IAttribute {
public:
    virtual void FindMember();
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable {
public:
    SmartObject();
    SmartObject(const SmartObject& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

struct Axis {
    int lastAxisX;
    int lastAxisY;
    Axis() { lastAxisX = 0; lastAxisY = 0; }
};

struct GameMode_data {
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
    Axis axis;
    char field_0x80;
    GameMode_data(void* camera) : axis()
    {
        cameraRig = camera;
        field_0x6C = 0.75f;
        field_0x60 = 0;
        positionBlendFlag = 0;
        idleTime = 0.0f;
        disablesSaving = 0;
        enablesSaving = 0;
        field_0x80 = 0;
        enterTime = 0;
        modeNumber = -1;
    }
};

class GameMode : public SmartData::SmartObject {
public:
    GameMode(int arg1, void* camera);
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
    Axis axis;
    char field_0x80;
};

// FUNCTION: 0x00694210
GameMode::GameMode(int arg1, void* camera)
{
    cameraRig = camera;
    field_0x6C = 0.75f;
    field_0x60 = 0;
    positionBlendFlag = 0;
    idleTime = 0.0f;
    disablesSaving = 0;
    enablesSaving = 0;
    field_0x80 = 0;
    enterTime = 0;
    modeNumber = -1;
}



