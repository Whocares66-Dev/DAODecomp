// Candidate for 0x00738360 GUI::AppearanceSliderGroup::~AppearanceSliderGroup.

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
    char observed[0x10];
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

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
struct TlkString {};

template <class T, class L, class S, class N>
class Attribute {
public:
    virtual ~Attribute();
};

class Extra {
public:
    virtual ~Extra();
};

class SmartObject : public Messages::MessageObserver, public Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification>, public Extra {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
    char pad0[0x58 - 0x24];
};
}

namespace GUI {
class AppearanceSliderGroup : public SmartData::SmartObject {
public:
    virtual ~AppearanceSliderGroup();
    SmartData::Attribute<SmartData::TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    char pad1[0x30];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr8c;
};
}

// FUNCTION: 0x00738360
GUI::AppearanceSliderGroup::~AppearanceSliderGroup()
{
}
