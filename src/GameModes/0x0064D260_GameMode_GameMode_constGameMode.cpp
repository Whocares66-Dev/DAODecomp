// Candidate for 0x0064D260 GameMode::GameMode(const GameMode&).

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

namespace SmartData {
class IAttribute {
public:
    virtual void F0();
    virtual ~IAttribute();
    virtual void HasMember();
};

class SmartObject : public Messages::MessageObserver, public IAttribute, public Messages::Observable {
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

// FUNCTION: 0x0064D260
GameMode::GameMode(const GameMode& other)
    : SmartData::SmartObject(other)
{
    cameraRig = other.cameraRig;
    modeNumber = other.modeNumber;
    field_0x60 = other.field_0x60;
    positionBlendFlag = other.positionBlendFlag;
    disablesSaving = other.disablesSaving;
    enablesSaving = other.enablesSaving;
    field_0x6C = other.field_0x6C;
    enterTime = other.enterTime;
    idleTime = other.idleTime;
    lastAxisX = other.lastAxisX;
    lastAxisY = other.lastAxisY;
    field_0x80 = other.field_0x80;
}
