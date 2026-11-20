namespace std {
template<class T> class vector {
public:
    ~vector() { _Tidy(); }
    void _Tidy() throw();
    T* first;
    T* last;
    T* end;
    int pad;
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
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    std::vector<void*> observed;
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void* message);
    virtual ~MessageObserver();
};
}

namespace ECBase { template<class K> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace Messages { class Observable { public: virtual ~Observable(); }; }
namespace SmartData {
class IAttribute { public: virtual void* FindMember(unsigned int); virtual ~IAttribute(); };
class NamedMemberLookup {};
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template<class T, class L, class S, class N> class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int);
    virtual ~Attribute();
    int pad[2];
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
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeController();
    char pad0[0x5c - 0x2c];
    CameraRig* cameraRig;
    CameraControllerExplore* cameraController;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> currentModeAttribute;
    char pad1[0x9c - 0x74];
    std::vector<void*> requestQueue;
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
