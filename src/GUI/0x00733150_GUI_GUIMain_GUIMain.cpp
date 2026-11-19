namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template <class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
    int unk[0];
};
class PolyA {
public:
    virtual void GetOwner();
    virtual ~PolyA();
};
}

namespace Messages {
class Observable {
public:
    virtual void GetOwner2();
    virtual void AddObserver(void* observer);
    virtual void RemoveObserver(void* observer);
    virtual void NotifyObservers(void* message);
    virtual ~Observable();
};
class MessageReceiver {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};
class Observer {
public:
    virtual void OnNotified(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
};
}

namespace GUI {
class GUIScene : public Messages::MessageObserver, public SmartData::PolyA, public Messages::Observable {
public:
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void OnNotified(void* message);
    virtual ~GUIScene();
    int pad[(0xC0 - 0x1C - 8) / 4];
};

class GUIMain : public GUIScene {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIMain();
    virtual void OnShow();
    virtual void Close();
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> GUIMain_data;
};
}

// FUNCTION: 0x00733150
GUI::GUIMain::~GUIMain()
{
}
