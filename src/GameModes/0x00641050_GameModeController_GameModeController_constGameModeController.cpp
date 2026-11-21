// Candidate for 0x00641050 GameModeController::GameModeController(const GameModeController&). Check: python tools/daocheck.py <this file>

namespace std {
template<class T> class vector {
public:
    vector(const vector& other);
    void _Tidy() throw();
    ~vector();
    int pad[4];
};
}

namespace SmartData {
template<class T, class A, class B, class C> class Attribute {
public:
    Attribute(void* other);
    ~Attribute();
    int pad[4];
};
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
}

struct GameModeRequest {
    int mode;
    int filedInMode;
    int force;
    void* data;
};

namespace Math {
struct SineFade {
    float start;
    float target;
    float a;
    float b;
    float c;
    float d;
    float e;
    float f;
};
}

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

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}
namespace SmartData {
class IAttribute;
class NamedMemberLookup {};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute() {}
};
class AttrSub2 {
public:
    virtual ~AttrSub2() {}
};
class AttrBase : public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrSub2 {
public:
    char pad[0x3c - 8];
};
class SmartObject : public Messages::MessageObserver, public AttrBase {
public:
    SmartObject(const SmartObject& other);
};
}

class GameMode;
class CameraRig;
class CameraControllerExplore;

class GameModeController : public SmartData::SmartObject {
public:
    GameModeController(const GameModeController& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeController();
    GameMode** modes;
    CameraRig* cameraRig;
    CameraControllerExplore* cameraController;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> currentModeAttribute;
    GameMode* currentModeObject;
    int currentMode;
    int requestedFromMode;
    int requestForce;
    int clearedAtSwitch;
    int previousMode;
    GameModeRequest baseRequest;
    std::vector<GameModeRequest> requestQueue;
    int field_0xAC;
    Math::SineFade roofFade;
    int roofFadeValueCopy;
    int roofFadeFlags;
};

// FUNCTION: 0x00641050
GameModeController::GameModeController(const GameModeController& other)
    : SmartData::SmartObject(other),
      modes(other.modes),
      cameraRig(other.cameraRig),
      cameraController(other.cameraController),
      currentModeAttribute((void*)&other.currentModeAttribute),
      currentModeObject(other.currentModeObject),
      currentMode(other.currentMode),
      requestedFromMode(other.requestedFromMode),
      requestForce(other.requestForce),
      clearedAtSwitch(other.clearedAtSwitch),
      previousMode(other.previousMode),
      baseRequest(other.baseRequest),
      requestQueue(other.requestQueue),
      field_0xAC(other.field_0xAC),
      roofFade(other.roofFade),
      roofFadeValueCopy(other.roofFadeValueCopy),
      roofFadeFlags(other.roofFadeFlags)
{
}

