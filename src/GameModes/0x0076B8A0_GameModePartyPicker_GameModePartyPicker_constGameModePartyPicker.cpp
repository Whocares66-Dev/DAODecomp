namespace std {
template<class T> class vector {
public:
    int pad[4];
    vector(const vector& other);
    void _Tidy();
    ~vector() { _Tidy(); }
};
}

class StageEntry;

namespace SmartData {
template<class A, int N> class Attribute {
public:
    int pad[N / 4];
    Attribute(const Attribute& other);
    ~Attribute();
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad;
};
class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

class AttrHashBase {
public:
    virtual void GetOwner();
    virtual ~AttrHashBase();
};

class AttrThird {
public:
    virtual ~AttrThird();
};

class GameMode : public Messages::MessageObserver, public AttrHashBase, public AttrThird {
public:
    char pad[0x84 - 0x24];
    GameMode(const GameMode& other);
    virtual ~GameMode();
};

class GameModePartyPicker : public GameMode {
public:
    GameModePartyPicker(const GameModePartyPicker& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    void* stageScene;
    std::vector<StageEntry> v88;
    bool finished;
    char pad9c[0x9c - 0x99];
    StageEntry* hoveredEntry;
    bool showing;
    bool leaving;
    short chosenCount;
    char padA4[0xb0 - 0xa4];
    float savedCameraPosX;
    float savedCameraPosY;
    float savedCameraPosZ;
    float savedCameraPosW;
    float savedCameraOrientationX;
    float savedCameraOrientationY;
    float savedCameraOrientationZ;
    float savedCameraOrientationW;
    float savedCameraFov;
    float phaseTimer;
    double lastSoundTime;
    void* scratchWaypoint;
    std::vector<unsigned int> v0e4;
    std::vector<unsigned int> v0f4;
    std::vector<unsigned int> v104;
    std::vector<unsigned int> v114;
    SmartData::Attribute<int, 0x1c> selectedPartyMember;
    SmartData::Attribute<int, 0x28> mouseOverName;
    SmartData::Attribute<int, 0x28> mouseOverDescription;
    SmartData::Attribute<char, 0x1c> lockedPartyMembers;
    virtual ~GameModePartyPicker();
};

// FUNCTION: 0x0076B8A0
GameModePartyPicker::GameModePartyPicker(const GameModePartyPicker& other)
    : GameMode(other),
      stageScene(other.stageScene),
      v88(other.v88),
      finished(other.finished),
      hoveredEntry(other.hoveredEntry),
      showing(other.showing),
      leaving(other.leaving),
      chosenCount(other.chosenCount),
      savedCameraPosX(other.savedCameraPosX),
      savedCameraPosY(other.savedCameraPosY),
      savedCameraPosZ(other.savedCameraPosZ),
      savedCameraOrientationX(other.savedCameraOrientationX),
      savedCameraOrientationY(other.savedCameraOrientationY),
      savedCameraOrientationZ(other.savedCameraOrientationZ),
      savedCameraOrientationW(other.savedCameraOrientationW),
      savedCameraFov(other.savedCameraFov),
      phaseTimer(other.phaseTimer),
      lastSoundTime(other.lastSoundTime),
      scratchWaypoint(other.scratchWaypoint),
      v0e4(other.v0e4),
      v0f4(other.v0f4),
      v104(other.v104),
      v114(other.v114),
      selectedPartyMember(other.selectedPartyMember),
      mouseOverName(other.mouseOverName),
      mouseOverDescription(other.mouseOverDescription),
      lockedPartyMembers(other.lockedPartyMembers)
{
}
