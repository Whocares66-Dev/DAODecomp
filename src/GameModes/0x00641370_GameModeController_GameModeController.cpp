// Candidate for 0x00641370 GameModeController::GameModeController.

class GameMode;
class CameraRig;
class CameraControllerExplore;

void* operator_new(unsigned int size);

namespace Messages {
class MessageReceiver {
public:
    virtual ~MessageReceiver() {}
    int unk4;
};
class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute) {}
    virtual ~Observer() {}
    char observed[0x10];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void* message);
};
}

namespace ECBase {
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}
namespace SmartData {
class IAttribute;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T, class L, class S, class N> class Attribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
};
class AttributeBaseB {
public:
    virtual ~AttributeBaseB() {}
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttributeBaseB {
public:
    SmartObject();
    char pad[0x58 - 0x24];
};
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T, class L, class S, class N>
class Attribute {
public:
    Attribute() {}
    Attribute(const T& v);
    ~Attribute();
    char pad[0x10];
};
}

namespace std {
template<class T>
class vector {
public:
    vector() {}
    vector(unsigned int count);
    ~vector();
    char pad[0x10];
};
}

struct GameModeRequest {
    int mode;
    int filedInMode;
    int force;
    void* data;
    GameModeRequest() {}
    GameModeRequest(int m, int f, int fo, void* d) : mode(m), filedInMode(f), force(fo), data(d) {}
};

namespace Math {
struct SineFade {
    float start;
    float target;
    float duration;
    float current;
    float saved;
    float elapsed;
    float fraction;
    bool active;
    void Zero() {
        fraction = 0.0f;
        elapsed = 0.0f;
        duration = 0.0f;
        saved = 0.0f;
    }
    void SetOne() {
        start = 1.0f;
        target = 1.0f;
        current = 1.0f;
        duration = 0.0f;
        elapsed = 0.0f;
    }
};
}

class GameModeController : public SmartData::SmartObject {
public:
    GameModeController();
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
    int unkAC;
    Math::SineFade roofFade;
    float roofFadeValueCopy;
    bool roofFadeFlag;
};

// FUNCTION: 0x00641370
GameModeController::GameModeController()
    : SmartData::SmartObject(), modes(0), cameraRig(0), cameraController(0),
      currentModeAttribute(-1), currentModeObject(0), currentMode(-1), requestedFromMode(-1),
      requestForce(0), clearedAtSwitch(0), previousMode(-1), baseRequest(-1, -1, 0, 0), requestQueue(0)
{
    unkAC = (int)operator_new(1);
    roofFade.Zero();
    roofFadeValueCopy = 0.0f;
    roofFadeFlag = false;
    roofFade.active = false;
    roofFade.SetOne();
}

