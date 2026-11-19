namespace ECBase { class ECString; }

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual ~MessageReceiver();
    int pad4;
};

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};
}

namespace GUI {
class GUIScene : public Messages::MessageReceiver, public Messages::Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~GUIScene();
};

class BaseAt1C {
public:
    virtual void Tick();
};

class BaseAt20 {
public:
    virtual void Tock();
};

class GUICustomLoading : public GUIScene, public BaseAt1C, public BaseAt20 {
public:
    virtual ~GUICustomLoading();
    int pad24[39];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> GUICustomLoading_data;
};

// FUNCTION: 0x00728710
GUICustomLoading::~GUICustomLoading() {}
}
