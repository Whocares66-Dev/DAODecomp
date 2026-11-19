// Candidate for 0x0060E9C0 GUI::HighlightInfo::~HighlightInfo.

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    virtual ~Attribute();
};

class Extra {
public:
    virtual ~Extra();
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

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification>, public Extra {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

namespace GUI {
class HighlightInfo : public SmartData::SmartObject {
public:
    virtual ~HighlightInfo();
    char pad0[0x58 - sizeof(SmartData::SmartObject)];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrBool58;
    char pad1[0x68 - 0x58 - sizeof(SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>)];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrInt68;
};
}

// FUNCTION: 0x0060E9C0
GUI::HighlightInfo::~HighlightInfo() {
}
