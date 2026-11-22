// Candidate for 0x00641370 GameModeController::GameModeController.

#include "GameModeRequest.h"
// These independently verified legacy declarations overlap the consolidated
// MessageObserver header. Keep their incompatible declaration sets isolated.
namespace ReceiverDeclarations {
#include "Messages/MessageReceiver.h"
}
namespace ObserverDeclarations {
#include "Messages/Observer.h"
}
#include "Messages/MessageObserver.h"

namespace std {
template<> vector<GameModeRequest>::vector(unsigned int count);
template<> vector<GameModeRequest>::~vector();
}

class GameMode;
class CameraRig;
class CameraControllerExplore;

void* operator_new(unsigned int size);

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

// The verified request exposes its first three words as opaque storage.
class InitializedGameModeRequest : public GameModeRequest {
public:
    InitializedGameModeRequest(int mode, int filedInMode, int force, GameModeData* value) {
        ((int*)unk0)[0] = mode;
        ((int*)unk0)[1] = filedInMode;
        ((int*)unk0)[2] = force;
        data = value;
    }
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
    InitializedGameModeRequest baseRequest;
    std::vector<GameModeRequest> requestQueue;
    int unkAC;
    Math::SineFade roofFade;
    float roofFadeValueCopy;
    bool roofFadeFlag;
};

typedef char SmartObjectSizeCheck[sizeof(SmartData::SmartObject) == 0x58 ? 1 : -1];
typedef char QueueSizeCheck[sizeof(std::vector<GameModeRequest>) == 0x10 ? 1 : -1];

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
