// MessageObserver supplies its own definitions of both bases. Keep the
// standalone receiver/observer views separate in this translation unit.
namespace ReceiverView {
#include "Messages/MessageReceiver.h"
}
namespace ObserverView {
#include "Messages/Observer.h"
}
#include "Messages/MessageObserver.h"

// The map attribute inherits these two implementations from IAttribute.
// Preserve the header's signatures and slots, but attach the = 0 markers
// to static constants instead: these slots aren't pure in this binary.
#define HasMember(id) HasMember(id); static const int hasMemberMarker
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdMarker
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#define std ObservableContainers
#define Observer ObservableObserverView
#include "Messages/Observable.h"
#undef Observer
#undef std

namespace ECBase { template<class K> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class NamedMemberLookup {};
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template<class T, class L, class S, class N> class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int);
    virtual ~Attribute();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
    virtual void* GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    virtual void* CreateMemberIterator();
    int value;
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual ~SmartObject();
};
}

class CameraRig {
public:
    ~CameraRig();
};

class CameraControllerExplore {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual ~CameraControllerExplore();
};

class Orders;
class GameModeController : public SmartData::SmartObject {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeController();
    char pad0[0x5c - 0x2c];
    CameraRig* cameraRig;
    CameraControllerExplore* cameraController;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> currentModeAttribute;
    char pad1[0x9c - 0x74];
    ObservableContainers::vector<void*> requestQueue;
    Orders* orders;
    char pad2[0xd8 - 0xb0];
};

// FUNCTION: 0x00640B50
GameModeController::~GameModeController() {
    if (orders != 0) {
        ::operator delete(orders);
        orders = 0;
    }
    CameraRig* rig = cameraRig;
    if (rig != 0) {
        rig->~CameraRig();
        ::operator delete(rig);
        cameraRig = 0;
    }
    if (cameraController != 0) {
        delete cameraController;
        cameraController = 0;
    }
}
